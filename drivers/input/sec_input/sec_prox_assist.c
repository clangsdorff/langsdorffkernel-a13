// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/sec_prox_assist.h>

static BLOCKING_NOTIFIER_HEAD(tilt_listeners);
static BLOCKING_NOTIFIER_HEAD(tilt_providers);

int sec_prox_tilt_register_listener(struct notifier_block *nb)
{
	return blocking_notifier_chain_register(&tilt_listeners, nb);
}
EXPORT_SYMBOL_GPL(sec_prox_tilt_register_listener);

void sec_prox_tilt_unregister_listener(struct notifier_block *nb)
{
	blocking_notifier_chain_unregister(&tilt_listeners, nb);
}
EXPORT_SYMBOL_GPL(sec_prox_tilt_unregister_listener);

void sec_prox_tilt_event(void)
{
	blocking_notifier_call_chain(&tilt_listeners, 0, NULL);
}
EXPORT_SYMBOL_GPL(sec_prox_tilt_event);

int sec_prox_tilt_register_provider(struct notifier_block *nb)
{
	return blocking_notifier_chain_register(&tilt_providers, nb);
}
EXPORT_SYMBOL_GPL(sec_prox_tilt_register_provider);

void sec_prox_tilt_unregister_provider(struct notifier_block *nb)
{
	blocking_notifier_chain_unregister(&tilt_providers, nb);
}
EXPORT_SYMBOL_GPL(sec_prox_tilt_unregister_provider);

void sec_prox_tilt_request(bool arm)
{
	blocking_notifier_call_chain(&tilt_providers, arm, NULL);
}
EXPORT_SYMBOL_GPL(sec_prox_tilt_request);

MODULE_DESCRIPTION("tilt bridge between the touch ear detect and the sensorhub");
MODULE_LICENSE("GPL");
