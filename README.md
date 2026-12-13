# AERA Recovery Device Tree for OnePlus Pad 2 Pro (`erhai` / `OPD2413` / `OP615EL1`)

AERA Recovery (`aera-16.0`) device tree for **OnePlus Pad 2 Pro** (CN: `OPD2413`, Global OnePlus Pad 3: `OPD2415`, internal codename: `OP615EL1` / `erhai` / `ossi`).

## Hardware Specifications

| Component | Value |
| --- | --- |
| SoC | Qualcomm Snapdragon 8 Elite (SM8750 / `sun`, Adreno 830) |
| Kernel | GKI 6.6 (`android15-8`, dedicated `recovery_a`/`recovery_b` ramdisk-only v4 image) |
| Display | 13.2" 3392x2400 native landscape DRM panel @ 120 Hz, `panel0-backlight` (max `2047`) |
| Touch | Novatek NT36536 (`oplus_bsp_tp_nt36536_noflash.ko`), portrait `2400x3392` rotated 270° via `aera-touch-rotator` (`/dev/uinput`) |
| GPU | Zero-Copy Adreno 830 OpenGL ES (`msm_kgsl.ko` + Gen8 firmware) |
| Wi-Fi | Qualcomm Peach PCIe (`cnss2.ko` + `qca_cld3_peach_v2.ko`, `b0000000.qcom,cnss-peach`) |
| Partitions | A/B, `recovery_a`/`recovery_b` (100 MiB), `super` (`13304619008` bytes), `nonmodemst1/2` |
| Encryption | FBE v2 (`aes-256-xts:aes-256-cts:v2+inlinecrypt_optimized+wrappedkey_v0`), QTI TEE (`qseecomd`, `ssgtzd`, `keymint-service-qti`, `gatekeeper-service-qti`) |
| Biometrics / Haptics | None (no fingerprint sensor, no vibrator motor) |

## Verified Status (ColorOS 17 / Android 17)

- [x] Native 3392x2400 landscape UI @ 120 FPS (Adreno 830 zero-copy GPU)
- [x] Touchscreen (`touchpanel_landscape` via `aera-touch-rotator`)
- [x] FBE User 0 Decryption (PIN/password unlock + `/data/media/0` mount)
- [x] Wi-Fi (`wlan0` + `wpa_supplicant`)
- [x] Dynamic partitions (`system`, `system_ext`, `product`, `vendor`, `odm`, `vendor_dlkm`, `system_dlkm`, `my_*`)
- [x] ADB / MTP / Fastbootd / Battery Health / Backlight / RTC Time Fixup

## Build from Source (Linux / GitHub Actions)

```bash
mkdir -p ~/android/AERA_16.0 && cd ~/android/AERA_16.0
repo init -u https://github.com/AERA-Recovery/android_manifest.git -b aera-16.0
repo sync -c --force-sync --no-clone-bundle --no-tags -j$(nproc)

git clone -b aera-16.0 \
  https://github.com/mzqs233/android_device_oneplus_erhai-AERA.git \
  device/oneplus/erhai

source build/envsetup.sh
lunch twrp_erhai-bp2a-eng
mka adbd recoveryimage
```

Output: `out/target/product/erhai/recovery.img`

You can also trigger the bundled [GitHub Actions workflow](.github/workflows/build.yml) directly from the **Actions** tab.

## Credits

- Based on [AERA-Recovery/android_device_oneplus_dodge-AERA](https://github.com/AERA-Recovery/android_device_oneplus_dodge-AERA) by the AERA Recovery Project contributors (Jonas Salo & Daniel Springer)
- Android Open Source Project, TWRP, and OrangeFox Recovery Project
