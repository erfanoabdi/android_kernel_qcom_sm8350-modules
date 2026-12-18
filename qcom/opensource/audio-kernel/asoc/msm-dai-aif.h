/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _MSM_DAI_AIF_H_
#define _MSM_DAI_AIF_H_
#include <linux/string.h>
#include <linux/kernel.h>

/* dai_name may be NULL (driver without .name): then only stream_name+dir match */
struct msm_aif_map { const char *dai_name; const char *stream_name; const char *dir; const char *aif_name; };

static inline const char *msm_aif_lookup(const struct msm_aif_map *t, size_t n,
					 const char *dai_name, const char *stream_name,
					 const char *dir)
{
	size_t i;

	if (!stream_name)
		return NULL;
	for (i = 0; i < n; i++)
		if ((!t[i].dai_name || (dai_name && !strcmp(t[i].dai_name, dai_name))) &&
		    !strcmp(t[i].stream_name, stream_name) && !strcmp(t[i].dir, dir))
			return t[i].aif_name;
	return NULL;
}
#endif
