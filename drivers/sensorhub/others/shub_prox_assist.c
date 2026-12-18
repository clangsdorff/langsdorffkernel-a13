// SPDX-License-Identifier: GPL-2.0
/*
 * The touch ear detect has no far state while the panel sleeps. It arms the
 * tilt detector once the ic reports no touch and gets the event back to
 * release the screen when the phone leaves the ear.
 */
#include <linux/atomic.h>
#include <linux/jiffies.h>
#include <linux/sec_prox_assist.h>
#include <linux/workqueue.h>

#include "../sensor/accelerometer.h"
#include "../sensorhub/shub_device.h"
#include "../sensormanager/shub_sensor.h"
#include "../sensormanager/shub_sensor_manager.h"
#include "../sensormanager/shub_sensor_type.h"
#include "../utility/shub_utility.h"
#include "shub_prox_assist.h"

static struct work_struct work_tilt;
static atomic_t tilt_want = ATOMIC_INIT(0);
static bool tilt_armed;

/*
 * The hub averages the tilt over about 2 s and fires up to 1 s late, so
 * compare the raw gravity vector with the pose at the ear as well.
 */
#define POSE_PERIOD_MS		50
#define POSE_SETTLE_SAMPLES	6
#define POSE_TRIGGER_SAMPLES	2
#define POSE_BASE_SHIFT		4
/* cos(35 deg)^2 in percent, the android tilt detector angle */
#define POSE_COS2_PCT		67
/* the hub reports the raise to the ear this late */
#define TILT_IGNORE_MS		1000

static s32 pose_base[3];
static int pose_samples;
static int pose_hits;
static bool pose_armed;
static unsigned long tilt_ignore_until;

static bool shub_pose_changed(const s16 *acc)
{
	s64 dot = 0, na = 0, nb = 0;
	int i;

	for (i = 0; i < 3; i++) {
		s64 a = acc[i] >> 2;
		s64 b = pose_base[i] >> (POSE_BASE_SHIFT + 2);

		dot += a * b;
		na += a * a;
		nb += b * b;
	}

	/* no usable gravity in free fall */
	if (!na || !nb)
		return false;

	return dot <= 0 || dot * dot * 100 < na * nb * POSE_COS2_PCT;
}

static bool shub_pose_update(const s16 *acc)
{
	int i;

	if (pose_samples < POSE_SETTLE_SAMPLES) {
		pose_samples++;
		for (i = 0; i < 3; i++)
			pose_base[i] = acc[i] * (1 << POSE_BASE_SHIFT);
		return false;
	}

	if (shub_pose_changed(acc))
		return ++pose_hits == POSE_TRIGGER_SAMPLES;

	pose_hits = 0;
	for (i = 0; i < 3; i++)
		pose_base[i] += acc[i] - (pose_base[i] >> POSE_BASE_SHIFT);

	return false;
}

static void shub_pose_arm(void)
{
	int type = SENSOR_TYPE_ACCELEROMETER_UNCALIBRATED;

	if (!get_sensor_probe_state(type))
		return;

	pose_samples = 0;
	pose_hits = 0;
	tilt_ignore_until = jiffies + msecs_to_jiffies(TILT_IGNORE_MS);
	/* keep the rate of a client that already uses the sensor */
	if (!get_sensor_enabled(type))
		batch_sensor(type, POSE_PERIOD_MS, 0);
	/* the first client gets the positive ipc write length back */
	pose_armed = enable_sensor(type, NULL, 0) >= 0;
}

static void shub_pose_disarm(void)
{
	if (!pose_armed)
		return;

	pose_armed = false;
	disable_sensor(SENSOR_TYPE_ACCELEROMETER_UNCALIBRATED, NULL, 0);
}

static void shub_tilt_work(struct work_struct *work)
{
	bool want = atomic_read(&tilt_want);
	int ret;

	if (want == tilt_armed)
		return;

	if (want) {
		ret = enable_sensor(SENSOR_TYPE_TILT_DETECTOR, NULL, 0);
		if (ret >= 0) {
			tilt_armed = true;
			shub_pose_arm();
		}
	} else {
		shub_pose_disarm();
		disable_sensor(SENSOR_TYPE_TILT_DETECTOR, NULL, 0);
		tilt_armed = false;
	}

	/* the touch driver may have changed its mind while the hub command ran */
	if (atomic_read(&tilt_want) != want)
		shub_queue_work(&work_tilt);
}

static int shub_tilt_request(struct notifier_block *nb, unsigned long arm, void *data)
{
	atomic_set(&tilt_want, arm ? 1 : 0);
	shub_queue_work(&work_tilt);

	return NOTIFY_OK;
}

static struct notifier_block tilt_provider_nb = {
	.notifier_call = shub_tilt_request,
};

void shub_prox_assist_event(int type)
{
	struct sensor_event *event;

	if (!atomic_read(&tilt_want))
		return;

	if (type == SENSOR_TYPE_ACCELEROMETER_UNCALIBRATED) {
		event = get_sensor_event(type);
		if (!pose_armed || !shub_pose_update((s16 *)event->value))
			return;
		shub_infof("pose changed");
	} else if (type != SENSOR_TYPE_TILT_DETECTOR) {
		return;
	} else if (pose_armed && time_before(jiffies, tilt_ignore_until)) {
		shub_infof("ignore early tilt");
		return;
	}

	sec_prox_tilt_event();
}

void init_shub_prox_assist(void)
{
	INIT_WORK(&work_tilt, shub_tilt_work);
	sec_prox_tilt_register_provider(&tilt_provider_nb);
}

void remove_shub_prox_assist(void)
{
	sec_prox_tilt_unregister_provider(&tilt_provider_nb);
	cancel_work_sync(&work_tilt);
	atomic_set(&tilt_want, 0);
	shub_pose_disarm();
	if (tilt_armed) {
		disable_sensor(SENSOR_TYPE_TILT_DETECTOR, NULL, 0);
		tilt_armed = false;
	}
}
