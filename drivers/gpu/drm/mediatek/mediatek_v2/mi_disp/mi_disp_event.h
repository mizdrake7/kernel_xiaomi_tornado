/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef _MI_DISP_EVENT_H_
#define _MI_DISP_EVENT_H_

#include <linux/types.h>
#include <uapi/drm/mi_disp.h>
#include <miev/mievent.h>

enum mi_disp_event_id {
	MI_EVENT_BACKLIGHT_ZERO = 905000001,
	MI_EVENT_CMD_RECEIVE_FAILED,
	MI_EVENT_CMD_SEND_FAILED,
	MI_EVENT_DMA_BUF_ALLOCATE_FAILED,
	MI_EVENT_DSI_ERROR,
	MI_EVENT_PANEL_HW_RESOURCE_GET_FAILED,
	MI_EVENT_PANEL_RECOGNIZE_ERR,
	MI_EVENT_PANEL_UNDERRUN,
	MI_EVENT_PRI_PANEL_REG_ESD,
};

struct mi_event_info {
	int event_type;
};

#ifndef ESD_TYPE
#define ESD_TYPE 0
#endif

static inline void mi_disp_mievent_int(int disp_id, struct mi_event_info *info)
{
	struct misight_mievent *event;

	if (!info)
		return;

	event = cdev_tevent_alloc(info->event_type);
	if (event) {
		cdev_tevent_add_int(event, "disp_id", disp_id);
		cdev_tevent_write(event);
		cdev_tevent_destroy(event);
	}
}

static inline void mi_disp_mievent_str(int event_type)
{
	struct misight_mievent *event = cdev_tevent_alloc(event_type);

	if (event) {
		cdev_tevent_write(event);
		cdev_tevent_destroy(event);
	}
}

static inline void mi_disp_mievent_recovery(int esd_type)
{
	struct misight_mievent *event = cdev_tevent_alloc(MI_EVENT_PRI_PANEL_REG_ESD);

	if (event) {
		cdev_tevent_add_int(event, "esd_type", esd_type);
		cdev_tevent_write(event);
		cdev_tevent_destroy(event);
	}
}

#endif /* _MI_DISP_EVENT_H_ */
