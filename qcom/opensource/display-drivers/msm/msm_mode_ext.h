/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Module-local replacement for the msm-5.4 DRM core additions that an unmodified
 * android12-5.10 GKI lacks (drm_display_mode.{private_flags,private,vrefresh},
 * DRM_MODE_FLAG_{SEAMLESS,...}, QCOM format modifiers). Force-included (-include)
 * into every techpack/display object.
 *
 * Storage: drm_display_mode is copied by value by the DRM core, so per-mode state
 * lives in a field that survives the copy and the userspace MODE_ID blob round trip:
 * @hskew (u16; always 0 on DSI panels here):
 *   bits 7:0  vrefresh in Hz (0 = derive with drm_mode_vrefresh())
 *   bits 13:8 MSM_MODE_FLAG_* private flags (adjusted modes only)
 *   bit  14   panel operates in video mode, bit 15 in command mode
 */
#ifndef _MSM_MODE_EXT_H_
#define _MSM_MODE_EXT_H_

#include <drm/drm_modes.h>
#include <drm/drm_fourcc.h>

/* uapi bits 27-31 of drm_display_mode.flags. NOTE: GKI drm_mode_convert_umode()
 * rejects them in a userspace mode blob (not in DRM_MODE_FLAG_ALL). */
#ifndef DRM_MODE_FLAG_SEAMLESS
#define DRM_MODE_FLAG_SUPPORTS_RGB	(1<<27)
#define DRM_MODE_FLAG_SUPPORTS_YUV	(1<<28)
#define DRM_MODE_FLAG_SEAMLESS		(1U<<31)
#endif

#ifndef DRM_FORMAT_MOD_QCOM_DX
#define DRM_FORMAT_MOD_QCOM_DX		fourcc_mod_code(QCOM, 0x2)
#define DRM_FORMAT_MOD_QCOM_TIGHT	fourcc_mod_code(QCOM, 0x4)
#define DRM_FORMAT_MOD_QCOM_TILE	fourcc_mod_code(QCOM, 0x8)
#endif

#ifndef DRM_MODE_FB_SECURE
#define DRM_MODE_FB_SECURE		(1<<2)
#endif

#define MSM_MODE_VREFRESH_MASK		0xff
#define MSM_MODE_PFLAGS_SHIFT		8
#define MSM_MODE_PFLAGS_MASK		0x3f

static inline int msm_mode_vrefresh(const struct drm_display_mode *m)
{
	return (m->hskew & MSM_MODE_VREFRESH_MASK) ?: drm_mode_vrefresh(m);
}

static inline void msm_mode_set_vrefresh(struct drm_display_mode *m, int fps)
{
	m->hskew = (m->hskew & ~MSM_MODE_VREFRESH_MASK) | (fps & MSM_MODE_VREFRESH_MASK);
}

static inline int msm_mode_private_flags(const struct drm_display_mode *m)
{
	return (m->hskew >> MSM_MODE_PFLAGS_SHIFT) & MSM_MODE_PFLAGS_MASK;
}

static inline void msm_mode_set_private_flags(struct drm_display_mode *m, int f)
{
	m->hskew = (m->hskew & ~(MSM_MODE_PFLAGS_MASK << MSM_MODE_PFLAGS_SHIFT)) |
		   ((f & MSM_MODE_PFLAGS_MASK) << MSM_MODE_PFLAGS_SHIFT);
}

#define MSM_MODE_PANEL_VID		(1 << 14)
#define MSM_MODE_PANEL_CMD		(1 << 15)

/* The panel mode must not use the uapi flag bits: GKI rejects unknown bits in a mode */
static inline bool msm_mode_panel_vid(const struct drm_display_mode *m)
{
	return m->hskew & MSM_MODE_PANEL_VID;
}

static inline bool msm_mode_panel_cmd(const struct drm_display_mode *m)
{
	return m->hskew & MSM_MODE_PANEL_CMD;
}

static inline void msm_mode_add_private_flags(struct drm_display_mode *m, int f)
{
	msm_mode_set_private_flags(m, msm_mode_private_flags(m) | f);
}

#endif
