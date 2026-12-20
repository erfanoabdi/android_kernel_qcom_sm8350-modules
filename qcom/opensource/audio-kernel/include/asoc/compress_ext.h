/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * The QTI compress offload extensions (timestamp metadata, render and
 * latency modes, codec ids) are carried by the kernel's include/uapi/sound
 * headers, as they were on msm-5.4. Only the two hwdep interface ids
 * below are still missing from the 5.10 GKI asound.h.
 */
#ifndef _AUDIO_COMPRESS_EXT_H
#define _AUDIO_COMPRESS_EXT_H

#include <linux/types.h>
#include <sound/asound.h>
#include <sound/compress_params.h>
#include <sound/compress_offload.h>

/* asound.h: appended after SNDRV_HWDEP_IFACE_FW_FIREFACE like on 5.4 */
#define SNDRV_HWDEP_IFACE_AUDIO_BE	(SNDRV_HWDEP_IFACE_FW_FIREFACE + 1)
#define SNDRV_HWDEP_IFACE_AUDIO_CODEC	(SNDRV_HWDEP_IFACE_FW_FIREFACE + 2)

#endif /* _AUDIO_COMPRESS_EXT_H */
