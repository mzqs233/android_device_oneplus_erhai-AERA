#
# Copyright (C) 2025-2026 The Android Open Source Project
# Copyright (C) 2026 AERA Recovery Project contributors
#
# SPDX-License-Identifier: Apache-2.0
#

LOCAL_PATH := $(call my-dir)

ifeq ($(TARGET_DEVICE),erhai)
include $(call all-subdir-makefiles,$(LOCAL_PATH))
endif
