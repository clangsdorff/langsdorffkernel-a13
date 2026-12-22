# langsdorffkernel A14 Vendor Port for Samsung Galaxy A13 4G (A135F)
**Features**
- Runs the Galaxy A14 4G (A145F) Android 15 vendor on the A13, replacing the stock 32-bit vendor and the 4.19 kernel.
- Fixed touchscreen compatibility on GSI builds.
- CPU overclocked to 2210 MHz and GPU overclocked to 1196 MHz.
- Boots into the `energy_aware` governor instead of `schedutil`.
- Reworked GPU DVFS: fixed the dead highspeed jump, retuned thresholds, lowered the CPU floors.
- Every GPU clock step reachable and holdable. 1105 MHz opens at 65% utilization, 1196 MHz at 70%.
- Floor under the GPU clock ceiling, default 1001 MHz.
- Runtime tunables for the GPU ceiling floor and the governor redirect.
- Samsung input booster, short CPU and memory speed-up on taps, scrolling and key presses.
- Backported upstream menu idle governor, better sleep state choices and faster wake-up.
- Backported lazy RCU from Linux 6.2 with callback offloading on all CPUs, fewer wake-ups while idle.
- Backported batched TLB flushing from Linux 6.5, less stutter while switching apps and swapping.
- Backported PSI optimizations from Linux 6.1, faster memory pressure tracking for lmkd.
- Backported f2fs block age extent cache from Linux 6.2, less garbage collection on the eMMC.
- zram recompression with zstd 1.5.7 and 8-page zsmalloc chains, more apps stay in memory.
- Multi-gen LRU page cache fix, frequently read app files stay cached.
- Backported BPF features from Linux 5.15, required by the Android 17 QPR2 network stack.
- Backported BPF atomics from Linux 5.12 and 5.18 arm64 JIT support, for the kernel wakelock duration BPF program.
- Official KernelSU v3.3.2 with SUSFS v2.4.0.
- Removed firmware checks from check_connection in novatek touchscreen driver to fix 2 seconds delay for RestlessOS treble patchset based GSI's
- Built-in hook for the `${fps_position}` bug in flagship FOD ports.
- A13 fingerprint (Egis ET528), NFC (NXP PN557) and cameras (S5KJN1, GC08A3, GC5035, GC02M1) on the A14 vendor.
- /data encrypted with the stock A14 FBE flags.
- AVB and some security checks disabled.
- Merged with android13-5.10-lts, based on Linux 5.10.276.

**No Overclock & Root Version Features**
- Everything in main version, **except**;
- CPU & GPU overclock.
- Floor under the GPU clock ceiling.
- KernelSU & SUSFS

**Recommendation**
- On One UI ROMs, disabling RAM Plus is recommended for better performance.

**Known Issues**
- Nothing.

# Installation
**Installation — Odin3**
> The `.tar` contains only the kernel. It does not boot without the A14 vendor and odm, flash "_vendor.zip" and "_odm.img" from TWRP first (see below).

1. Download the latest ".tar" from the release.
2. Power off the device.
3. Boot into Download Mode (connect to PC while holding Volume UP + Volume DOWN).
4. Open Odin3 and place the `.tar` into the `AP` slot.
5. Flash and wait for the device to reboot.

**Installation — TWRP**
1. Download the latest kernel ".zip", "_vendor.zip" and "_odm.img" from the release.
2. Boot into Recovery Mode (TWRP).
3. Select `Install` → choose the kernel `.zip` file.
4. Extract "_vendor.zip", select `Install Image` → choose the `.img` and flash it to `Vendor`.
5. Select `Install Image` → choose "_odm.img" and flash it to `ODM`.
6. Format data (once, when coming from stock or an unencrypted build).
7. Reboot.

**Join / Follow**
- Telegram: https://t.me/a14stuffs

**Credits**
- Base kernel: [Gabriel2392](https://github.com/Gabriel2392)
- CPU & GPU Overclock, `${fps_position}` hook, updated sdfat driver: [Gabriel2392](https://github.com/Gabriel2392)
- KernelSU: [tiann](https://github.com/tiann/)
- Zip installer: [AOSP](https://android.googlesource.com/platform/bootable/deprecated-ota) updater, built from [PixelOS](https://github.com/PixelOS-AOSP/android_bootable_deprecated-ota)
- BPF backports: Yonghong Song, Stanislav Fomichev, Xu Liu and the other Linux BPF developers, checked against the [LineageOS](https://github.com/LineageOS/android_kernel_qcom_sm8450) sm8450 series by ExtremeXT
- uname override for bpfloader and netd: [Juhyung Park](https://github.com/arter97), [Pzqqt](https://github.com/Pzqqt)

# Download
- [GitHub Releases](https://github.com/s5e3830-dev/langsdorffkernel-a13/releases/latest)
- `e` / `p`: Enforcing / Permissive SELinux. `n` builds have no overclock and no root.
- `_vendor.zip` and `_odm.img` are needed on first install, kernel updates do not need a vendor or odm flash.

**Device & Notes**
- Device: A135F (Exynos 850)
- Vendor: A145FXXSGDZK1
