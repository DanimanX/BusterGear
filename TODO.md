# BusterGear — TODO & Goals

## Active Goals (Next Milestone — v0.0.6)
- Expand verified Hitachi SHC 5.0r32 `MATCHING` decompilation overrides in `recomp/src/machine/decomp_bridge.c` and annotate `GAME.BIN` stage/boss handlers in `config/game_symbols.txt`.
- Add boss HP bar telemetry address for Stages 1–8 to display real-time boss HP inside the `TACTICAL RDR` cockpit gadget.
- Benchmark full 8-stage playthrough (Stages 1–8 bosses in both Saturn Mode and Arcade Mode) on Anbernic RG34XX (H700) and Nintendo Switch (`Turbo Switch Vulkan`).

## Completed in v0.0.5
- [x] **Android `arm64-v8a` APK, Toggleable Sega Saturn Touch Controls & Native Disc Folder Picker** ([recomp/src/host/touch_pad.cpp](recomp/src/host/touch_pad.cpp), [recomp/packaging/android/](recomp/packaging/android/), [.github/workflows/packages.yml](.github/workflows/packages.yml)):
  - Added multi-touch Sega Saturn Model 2 virtual controller overlay (8-way rolling circular D-pad, arched 6-button `A/B/C/X/Y/Z`, `L`/`R` shoulder triggers, `START`, and `MENU`) with configurable opacity and runtime toggle (`Menu -> INPUT -> Saturn Touch Pad`, plus 2-finger tap or Android Back button to reopen the menu when hidden).
  - Added full touch navigation inside the in-game configuration menu (`MenuUI::handle_tap`).
  - Built native Android `arm64-v8a` SDL3 Gradle project (`org.danimanx.bustergear`) with immersive landscape fullscreen, full 44.1 kHz SCSP audio, and a native Android Storage Access Framework (`ACTION_OPEN_DOCUMENT_TREE`) disc folder picker that copies `.cue`/`.bin` files into app storage with a live progress dialog on first launch.
  - Added automated `android` APK build and signing job to GitHub Actions release workflow (`.github/workflows/packages.yml`).

## Completed in v0.0.4
- [x] **SCSP `KYONEX`/`KYONB` Edge-Triggered Key-On Fix** ([recomp/src/machine/scsp.c](recomp/src/machine/scsp.c), [recomp/src/machine/saturn.h](recomp/src/machine/saturn.h), [recomp/src/machine/savestate.c](recomp/src/machine/savestate.c)):
  - Added per-slot `keyed` latch matching real Yamaha YMF292-F hardware so finished one-shot PCM slots (`LPCTL = 0` with `KYONB = 1` held by `SDDRVS.TSK`, such as the powerup SFX) are never spuriously re-triggered when other slots pulse `KYONEX`.
  - Fixed 32-bit `pos` wrap overflow for `LEA = 0xFFFF` streaming slots (opening Cinepak audio), added `SDIR` direct-output bypass, masked low-byte `TIMA..TIMC` counter reloads, and preserved backwards compatibility with existing `.bgs` save states.
- [x] **Zero-Bleed CD-DA Transitions & Tighter Ring Buffering** ([recomp/src/machine/cdblock.c](recomp/src/machine/cdblock.c), [recomp/src/disc/disc.c](recomp/src/disc/disc.c), [recomp/src/host/main.cpp](recomp/src/host/main.cpp)):
  - Flushed stale `cdda_ring` samples on explicit `Play` seek (`0x10`), `Seek/Pause` (`0x11`), `Init` (`0x04`), `Open` (`0x05`), `Read File` (`0x74`), and `Abort` (`0x75`), eliminating ~186 ms of previous-track bleed-over across track switches and stops.
  - Tightened CD-DA ring pre-buffering from 14 sectors (~186 ms) to 2 sectors (~26 ms) for accurate `CDC_GetPeriStat` FAD reporting, stopped `play_type` on `0x04` init, closed leaked `cur_fh` handles in multi-bin `.cue` parsing, and resynced machine settings after loading save states.
  - Verified **229,721,024 native blocks** (`fhrun --verify`, **0 divergent / 0 stale**).

## Completed in v0.0.3
- [x] **Bespoke Armored Mecha Cockpit 16:9 Bezel & Live Transformation Blueprints** ([recomp/tools/gen_m2_bezel.py](recomp/tools/gen_m2_bezel.py), [recomp/src/host/bezel.cpp](recomp/src/host/bezel.cpp), [recomp/assets/bezel/bustergear_16x9.jpg](recomp/assets/bezel/bustergear_16x9.jpg)):
  - Redesigned the 16:9 bezel from scratch exclusively for *Hyper Duel*: brushed gunmetal-titanium bulkhead, diagonal amber/black hazard chevrons, katakana `ハイパーデュエル` wing header, riveted armor seams, reactive hydraulic viewport clamps (cobalt/gold/crimson), and 10 asymmetric numbered cockpit bays (`01`–`10`).
  - Upgraded the live HUD with an interactive **Fighter Form / Armor Form vector blueprint schematic** tinted to the active pilot's livery (`BG01G` / `BG02G` / `BG03M`), an **8-stage sortie ladder**, datalinked **Tracer Squad** drone nodes, and a live animated **Tactical Radar Scope** with rotating sweep and hostile contact blips.
  - Regenerated README showcase image and live gameplay/menu GIFs (`assets/bezel_cockpit_showcase.png`, `assets/recomp_demo.gif`, `assets/recomp_menu.gif`).

## Completed in v0.0.2
- [x] **True 60 Hz VDP1 Manual Change Timing & Low-Latency Pipeline (~100 ms / ~6 frames less input lag)** ([recomp/src/machine/vdp1.c](recomp/src/machine/vdp1.c), [recomp/src/machine/vdp2.c](recomp/src/machine/vdp2.c), [recomp/src/host/main.cpp](recomp/src/host/main.cpp)):
  - Process VDP1 manual framebuffer change requests (`FBCR = 3`) written inside the VBlank-IN ISR (`0x06022550`) at VBlank-OUT (`vdp1_vblank_out`), restoring Hyper Duel sprites from 30 Hz to true **60 Hz** and eliminating **3 frames (-50 ms)** of emulation latency.
  - Made desktop 3-thread software VDP2 synchronous (-1 frame software lag) and skipped redundant CPU VDP2 composition when the Vulkan/Metal/D3D12 GPU compute renderer is active (`skip_video = 2`).
  - Added `SDL_SetGPUAllowedFramesInFlight(dev, 1)` (-1–2 frames swapchain queue lag), adaptive Just-In-Time frame delay before `SDL_PollEvent` on 60 Hz desktop displays (`pres` reduced from `14.8 ms` to `5.1 ms`), and tighter desktop audio buffering (`48–60 ms`, `0` underruns).
- [x] **VDP2 `CCRTMD` (2nd-Screen Color Calculation Ratio)** ([recomp/src/machine/vdp2.c](recomp/src/machine/vdp2.c), [recomp/src/gpu/shaders/vdp2_compose.comp](recomp/src/gpu/shaders/vdp2_compose.comp)):
  - Implemented `CCCTL` bit 9 (`CCRTMD`) in both software and GPU compute VDP2 renderers with **0 pixel differences** across 1,500 verified frames (`fhgpu --check`).

## Completed in v0.0.1
- [x] **100.0% `0KERNEL.BIN` Decompilation & Dual-Compiler Verification** ([src/](src/), [config/symbols.txt](config/symbols.txt), [config/game_symbols.txt](config/game_symbols.txt)):
  - Imported `0KERNEL.BIN` (`0x06010000`, 43,964 B, `crc32 8839e70a`) and `GAME.BIN` (`0x06020000`, 542,072 B) in Ghidra 12.2 (`SuperH:BE:32:SH-2`), exporting **302 kernel functions** and **768 `GAME.BIN` functions**.
  - Decompiled **302 / 302 (100.0%)** `0KERNEL.BIN` functions to C with **0 errors** in both `sh-elf-gcc 13` and Hitachi **SHC 5.0r32**, recovering **11 byte-exact `MATCHING` functions** and **84 translation units** (`1,009/1,009` pool references inside own TU).
  - Wired **8 verified SHC `MATCHING` functions** into `recomp/src/machine/decomp_bridge.c` (**0 divergences** under `fhrun --verify`).
- [x] **Full AOT SH-2 Static Recompilation of All 16 Binaries** ([recomp/CMakeLists.txt](recomp/CMakeLists.txt), [recomp/tools/sh2recomp.py](recomp/tools/sh2recomp.py)):
  - Statically recompiled `0KERNEL.BIN` + all 15 overlays (`WARNING`, `LOGO`, `OPENING`, `TITLEA/B`, `SELECTA/B`, `DEMOA/B`, `GAME`, `ENDINGA/B`, `RANKINGA/B`, `TEST`) — **60,771 basic blocks / 385,620 SH-2 instructions**.
  - Verified **514,022,366 native blocks** against the SH-2 interpreter (`fhrun --verify`) with **0 divergent blocks** and **0 stale blocks** across boot, title, pilot select, and Stage 1 gameplay.
- [x] **Hyper Duel SH-2 Spin-Wait Fast Paths & Full ProjectGauntlet v0.0.7 Engine Optimizations** ([recomp/src/machine/native.c](recomp/src/machine/native.c)):
  - Implemented Hyper Duel Slave SH-2 FTCSR idle fast path (`0x06020C7C`) and Master SH-2 VBlank/sync wait fast paths (`0x060228D0`, `0x060228F6`, `0x0602281A`), cutting executed SH-2 blocks by **22.6×** (`136.8M -> 6.06M` across 600 frames) and emu time from `1.7 ms` to `0.5 ms` (**636 FPS** Vulkan GPU / **277 FPS** software, bit-exact pixel parity vs interpreter).
  - Inherited all v0.0.7 Saturn runtime optimizations: pre-decoded threaded SCU DSP, optimized SCSP + deadband PI adaptive audio (`60.0 FPS`, `1.000×` pitch, `0` underruns), 16-strip 4-thread VDP1, L1D-compact async VDP2, `704×480` double-density interlace GPU support, VDP2 `LSTA` + `LNCLEN` accuracy (**0 GPU vs CPU pixel differences at 1× and 4×**).
- [x] **16:9 M2 ShotTriggers Buster Gear Gadget Bezel & Live WRAM Telemetry** ([recomp/tools/gen_m2_bezel.py](recomp/tools/gen_m2_bezel.py), [recomp/src/host/bezel.cpp](recomp/src/host/bezel.cpp), [recomp/src/host/telemetry.h](recomp/src/host/telemetry.h)):
  - Mapped live Hyper Duel High Work RAM (`0x060C929E` Saturn/Arcade mode, `0x060C92AC` Pilot Keith/Lisa/Lloyd, `0x060C293E` Fighter/Armor Form, `0x060C9308` Score, `0x060C9310` Hi-Score, `0x060C9328` Lives, `0x060C92E8` Credits, `0x060C932C` Buster Gauge, `0x060C9474` Stage, `0x060C94B0` Frame Counter).
- [x] **Multi-Platform Release Packaging & CI Workflows** ([.github/workflows/packages.yml](.github/workflows/packages.yml), [recomp/packaging/](recomp/packaging/)):
  - Configured automated builds and GitHub Release publishing for **Linux AppImage**, **Windows x64**, **macOS Universal**, **PortMaster ARM64** (RG34XX / TrimUI Smart Pro), and **Nintendo Switch `.nro`** (devkitA64 + Turbo Switch Vulkan).
