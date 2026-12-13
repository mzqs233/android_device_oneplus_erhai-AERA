#
# Copyright (C) 2025-2026 The Android Open Source Project
# Copyright (C) 2025 SebaUbuntu's TWRP device tree generator
# Copyright (C) 2024 The OrangeFox Recovery Project
# Copyright (C) 2026 AERA Recovery Project contributors
#
# Adapted from AERA-Recovery/android_device_oneplus_dodge-AERA
# SPDX-License-Identifier: Apache-2.0
#

# Configure base.mk
$(call inherit-product, $(SRC_TARGET_DIR)/product/base.mk)

# Configure core_64_bit_only.mk
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit_only.mk)

# Configure virtual_ab compression.mk
$(call inherit-product, $(SRC_TARGET_DIR)/product/virtual_ab_ota/compression.mk)

# Configure emulated_storage.mk
$(call inherit-product, $(SRC_TARGET_DIR)/product/emulated_storage.mk)

# Configure twrp common.mk
$(call inherit-product, vendor/twrp/config/common.mk)

# Inherit from erhai device
$(call inherit-product, device/oneplus/erhai/device.mk)

PRODUCT_DEVICE := erhai
PRODUCT_NAME := twrp_erhai
PRODUCT_BRAND := OnePlus
PRODUCT_MODEL := OnePlus Pad 2 Pro
PRODUCT_MANUFACTURER := OnePlus

PRODUCT_GMS_CLIENTID_BASE := android-oplus

PRODUCT_BUILD_PROP_OVERRIDES += \
    PRIVATE_BUILD_DESC="sun-user 15 AP3A.240617.008 1780405780444 release-keys"

BUILD_FINGERPRINT := OnePlus/OPD2413/OP615EL1:17/AP3A.240617.008/V.2381dc3_350911_34b493:user/release-keys

# Theme
AERA_STATUS_ICONS_ALIGN := center
