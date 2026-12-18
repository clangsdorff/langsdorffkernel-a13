// SPDX-License-Identifier: GPL-2.0
/*
 * The touch ear detect has no far state while the panel sleeps. It arms the
 * tilt detector once the ic reports no touch and gets the event back to
 * release the screen when the phone leaves the ear.
 */
#include <linux/atomic.h>
#include <linux/sec_prox_assist.h>
#include <linux/workqueue.h>

#include "../sensorhub/shub_device.h"
#include "../sensormanager/shub_sensor_manager.h"
#include "../sensormanager/shub_sensor_type.h"
#include "../utility/shub_utility.h"
#include "shub_prox_assist.h"

static struct work_struct work_tilt;
static atomic_t tilt_want = ATOMIC_INIT(0);
static bool tilt_armed;

static void shub_tilt_work(struct work_struct *work)
{
	bool want = atomic_read(&tilt_want);
	int ret;

	if (want == tilt_armed)
		return;

	if (want) {
		ret = enable_sensor(SENSOR_TYPE_TILT_DETECTOR, NULL, 0);
		if (!ret)
			tilt_armed = true;
	} else {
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
	if (type == SENSOR_TYPE_TILT_DETECTOR && atomic_read(&tilt_want))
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
	if (tilt_armed) {
		disable_sensor(SENSOR_TYPE_TILT_DETECTOR, NULL, 0);
		tilt_armed = false;
	}
}
