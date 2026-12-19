/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * No-op CX iPeak client for kernels without soc/qcom/cx_ipeak.h; the
 * calls match the CONFIG_QCOM_CX_IPEAK=n stubs of the msm-5.4 header.
 */
#ifndef __MSM_VIDC_CX_IPEAK_COMPAT_H__
#define __MSM_VIDC_CX_IPEAK_COMPAT_H__

#include <linux/types.h>

struct device_node;
struct cx_ipeak_client;

static inline struct cx_ipeak_client *cx_ipeak_register(
		struct device_node *dev_node, const char *client_name)
{
	return NULL;
}

static inline void cx_ipeak_unregister(struct cx_ipeak_client *client)
{
}

static inline int cx_ipeak_update(struct cx_ipeak_client *ipeak_client,
		bool vote)
{
	return 0;
}

#endif
