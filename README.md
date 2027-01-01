# DualSeedDS for Android (libretro)

A Nintendo DS libretro core for **Android arm64**, forked from [DualSeedDS-libretro](https://github.com/IrisHormoviti/DualSeedDS-libretro) and built on [SeedlessDS-Core](https://github.com/SapphireRhodonite/SeedlessDS-Core), a DraStic reconstruction.

## What this fork changes

All changes live in `.github/workflows/android.yml` and are applied to the sources at build time:

- **Android build** with the NDK (`arm64-v8a`, API 30, Release)
- **GPU 3D renderer on Android**, using a private surfaceless EGL context that leaves RetroArch's display intact
- **New Super Mario Bros. save fix** (8 KiB backup memory for `A2D?` game codes not matched in the game database)
- **Freeze fix**: the whole ARM9 JIT cache is flushed on invalidation
- **Crash fix**: out-of-bounds write in rotated 2D backgrounds

> A local `cmake` build from a clean checkout does **not** include these patches. Use the workflow.

## Requirements

- Android 11 or newer, 64-bit ARM
- An ARMv8.2-A CPU is expected (the build targets Cortex-A55)
- RetroArch (AArch64)
- OpenGL ES 3.1 for the optional GPU renderer

## Install

1. Download `dualseedds_libretro_android.so` and `dualseedds_libretro.info`.
2. In RetroArch: **Load Core → Install or Restore a Core**, then select the `.so`.
3. Optionally, place BIOS / firmware in the RetroArch **System** directory:
   `nds_bios_arm9.bin`, `nds_bios_arm7.bin` (or `*_replacement.bin`), `nds_firmware.bin` / `nds_firmware_modified.bin`.
4. Load a `.nds`, `.dsi`, `.ids` or `.srl` ROM.

## GPU renderer

The default is software. To switch: **Quick Menu → Core Options → Video → 3D Renderer → GLES compute**, then restart the content. It applies to supported native-resolution scenes.

## Features

- Dual screens stacked vertically (256×384), 44100 Hz stereo
- Touch on the lower screen; right stick moves a virtual stylus, R3 presses
- Left stick acts as the D-pad
- Fast-forward toggle on `L2 + R2` (configurable)
- Local wireless multiplayer and Download Play (**Local Wireless Multiplayer** option)
- Internet access point for WFC games (**Internet Access Point** option)

## Benchmarks

Measured with DS Bench, a minimal libretro harness, on an Android device with model code `2606FRN72L` (1 January 2027). Each cell is **average FPS / 1% low FPS**.

| Game | Runs | Default | Multi-threaded 3D | Auto frameskip (1) | GLES compute |
|---|---|---|---|---|---|
| New Super Mario Bros. (Europe) | 3 | 60.0 / 52.1 | 60.0 / 48.7 | 60.0 / 52.1 | 60.0 / 52.2 |
| C.O.P.: The Recruit (Europe) | 3 | 60.0 / 47.2 | 60.0 / 46.7 | 60.0 / 47.1 | 57.7 / 37.1 |
| Metroid Prime Hunters (Europe, Rev 1) | 3 | 60.0 / 48.9 | 60.0 / 46.0 | 60.0 / 49.6 | 60.0 / 48.8 |
| EaglercraftDS 1.7.3 1.0 (JohanGCX) | 1 | 60.0 / 55.2 | 60.0 / 57.3 | 60.0 / 57.2 | 60.0 / 47.8 |

- No option gave a consistent gain over the defaults across these games.
- GLES compute was clearly slower in C.O.P.: The Recruit.
- Android reported no thermal throttling in any run.

**Limitations:** each run warms up for 300 frames and then times 3000. Input is a fixed A / Start pattern, so results mostly reflect intros and menus rather than gameplay. There is no real video or audio output, and average FPS appears to be capped at 60.

## Building

Run **Actions → Build Android arm64 → Run workflow**. `flush_mode`:

- `full` (default): flushes the whole JIT cache
- `partial-experimental`: stricter partial invalidation, for testing

The output is the `dualseedds-android` artifact.

## Credits

- [Iris Hormoviti](https://github.com/IrisHormoviti): upstream DualSeedDS-libretro
- [lualiliu](https://github.com/lualiliu): libretro adaptation of SeedlessDS-Core
- DraStic belongs to its original authors, including Exophase. This is not official DraStic.

## License

There is no single open license for this project.

- **Original work added by this fork** (the Android build workflow, including its patch code, and this fork's documentation) is MIT licensed: anyone may use, edit and republish it. See [LICENSE](LICENSE).
- **Everything else** belongs to its respective authors and is **not** relicensed. SeedlessDS-Core states that no project-wide license has been selected, and the upstream core is labeled non-commercial. Dependencies keep their own licenses (`core/third_party/LICENSES.md`).

No game ROMs, original BIOS / firmware or DraStic binaries are included.

## Screen options

Under **Quick Menu → Core Options → Video**: Screen Layout (top / bottom, side by side, single, hybrid), Screen Order, Screen Gap, Screen Rotation, Stylus Speed and Stylus Cursor. **L3** swaps the screens during play (can be disabled).

## Licenses

The build artifact includes `LICENSES.txt` with the license notices. Ship it with the compiled core.
