#
# Copyright (C) 2025-2026 The Android Open Source Project
# Copyright (C) 2025 SebaUbuntu's TWRP device tree generator
# Copyright (C) 2024 The OrangeFox Recovery Project
# Copyright (C) 2026 AERA Recovery Project contributors
#
# Adapted from AERA-Recovery/android_device_oneplus_dodge-AERA
# SPDX-License-Identifier: Apache-2.0
#

LOCAL_PATH := device/oneplus/erhai

# Shipping API level
BOARD_SHIPPING_API_LEVEL := 34
PRODUCT_SHIPPING_API_LEVEL := 34
PRODUCT_TARGET_VNDK_VERSION := 34

# Dynamic partitions
PRODUCT_USE_DYNAMIC_PARTITIONS := true

PRODUCT_PACKAGES += \
    aera-touch-rotator \
    lpflash \
    lpmake \
    lpunpack

# Adreno 830 EGL backend
PRODUCT_VENDOR_PROPERTIES += \
    ro.hardware.egl=adreno

# OTA certs
PRODUCT_EXTRA_RECOVERY_KEYS += \
    $(LOCAL_PATH)/security/local_OTA \
    $(LOCAL_PATH)/security/special_OTA

# Soong namespaces
PRODUCT_SOONG_NAMESPACES += $(LOCAL_PATH)

# AERA-specific settings
$(call inherit-product, $(LOCAL_PATH)/aera_erhai.mk)
