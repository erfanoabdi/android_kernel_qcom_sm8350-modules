ifneq ($(TARGET_PRODUCT),qssi)
DIAG_DLKM_PLATFORMS_LIST := lahaina

ifeq ($(call is-board-platform-in-list, $(DIAG_DLKM_PLATFORMS_LIST)),true)
LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

ifeq ($(BOARD_COMMON_DIR),)
    BOARD_COMMON_DIR := device/qcom/common
endif

LOCAL_CFLAGS := -Wno-macro-redefined -Wno-unused-function -Wall -Werror
LOCAL_CLANG := true

LOCAL_MODULE_PATH := $(KERNEL_MODULES_OUT)
LOCAL_MODULE := diagchar.ko

LOCAL_SRC_FILES := \
	diagchar_core.c \
	diagchar_hdlc.c \
	diagfwd.c \
	diagfwd_peripheral.c \
	diagfwd_socket.c \
	diagfwd_rpmsg.c \
	diag_mux.c \
	diag_memorydevice.c \
	diag_usb.c \
	diagmem.c \
	diagfwd_cntl.c \
	diag_dci.c \
	diag_masks.c \
	diag_debugfs.c

DLKM_DIR := $(TOP)/$(BOARD_COMMON_DIR)/dlkm

include $(DLKM_DIR)/AndroidKernelModule.mk

endif # lahaina
endif # !qssi
