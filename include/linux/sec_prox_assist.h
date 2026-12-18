/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Lets the touch ear detect ask the sensorhub for a tilt event while the
 * panel reports no touch, and hands the event back to the touch driver.
 */
#ifndef __SEC_PROX_ASSIST_H
#define __SEC_PROX_ASSIST_H

#include <linux/notifier.h>
#include <linux/types.h>

/* lp status of the touch ic when nothing touches the panel */
#define SEC_PROX_NO_TOUCH	5

#if IS_ENABLED(CONFIG_SEC_PROX_ASSIST)
/* touch driver side: called in process context, takes no driver lock */
int sec_prox_tilt_register_listener(struct notifier_block *nb);
void sec_prox_tilt_unregister_listener(struct notifier_block *nb);
void sec_prox_tilt_request(bool arm);

/* sensorhub side */
int sec_prox_tilt_register_provider(struct notifier_block *nb);
void sec_prox_tilt_unregister_provider(struct notifier_block *nb);
void sec_prox_tilt_event(void);
#else
static inline int sec_prox_tilt_register_listener(struct notifier_block *nb) { return 0; }
static inline void sec_prox_tilt_unregister_listener(struct notifier_block *nb) {}
static inline void sec_prox_tilt_request(bool arm) {}
static inline int sec_prox_tilt_register_provider(struct notifier_block *nb) { return 0; }
static inline void sec_prox_tilt_unregister_provider(struct notifier_block *nb) {}
static inline void sec_prox_tilt_event(void) {}
#endif

#endif
