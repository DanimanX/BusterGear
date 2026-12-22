<div align="center">
  <img src="assets/banner.png" alt="BusterGear — Hyper Duel Decompilation & Recompilation" width="100%" />

  # BusterGear

  [![Platform](https://img.shields.io/badge/Platform-Sega%20Saturn%20(SH--2)-1E40AF?style=flat-square)](#)
  [![Game](https://img.shields.io/badge/Game-Hyper%20Duel-0369A1?style=flat-square)](#)
  [![Language](https://img.shields.io/badge/Language-C%20%2F%20C%2B%2B%20%2F%20SH--2%20ASM-B91C1C?style=flat-square)](#)
  [![Target](https://img.shields.io/badge/Target-0KERNEL.BIN%20(0x06010000)-15803D?style=flat-square)](#)

  **Decompiling and statically recompiling *Hyper Duel* (ハイパーデュエル) for the Sega Saturn.**

  [![X](https://img.shields.io/badge/X-%40DanimanX-000000?style=flat-square&logo=x&logoColor=white)](https://x.com/DanimanX)
  [![Web](https://img.shields.io/badge/Web-danimanx.org-1E40AF?style=flat-square&logo=firefoxbrowser&logoColor=white)](https://danimanx.org)
  [![GitHub](https://img.shields.io/badge/GitHub-DanimanX-181717?style=flat-square&logo=github&logoColor=white)](https://github.com/DanimanX)
</div>

---

<div align="center">
  <img src="assets/recomp_demo.gif" alt="BusterGear recomp: Hyper Duel Stage 1 combat with live Fighter/Armor transformation and M2 ShotTriggers functional gadget bezel" width="720" />

  <sub>The native recomp (<a href="recomp/"><code>recomp/</code></a>) running Stage 1 ("Space Fleet") in real time with the <strong>bespoke Armored Mecha Cockpit 16:9 gadget bezel</strong>: Sortie &amp; 8-stage ladder, live Buster Gear Fighter/Armor vector blueprints, Pilot/Unit hangar tabs (Keith Spader / Lisa Rowland / Dr. B. Lloyd), Tracer Squad drone link, Hangar Stock &amp; Credits, 9-digit Flight Score + Oscilloscope, Buster Core reactor, animated Tactical Radar / Boss Klaxon, and Control Deck (8-way Flight Stick + Saturn 6-button) react every frame to Saturn Work RAM and controller input.</sub>

  <br/><br/>

  <img src="assets/recomp_menu.gif" alt="BusterGear in-app configuration menu" width="540" />

  <sub>In-app configuration menu (VIDEO, AUDIO, BEZEL, INPUT, SYSTEM) over live Stage 1 combat.</sub>
</div>

Static decompilation and native PC static recompilation workspace for **Hyper Duel**
on the **Sega Saturn** (Dual Hitachi SH-2, big-endian, 1996, Technosoft — includes both
**Saturn Mode** and **Arcade Mode**).

The project follows the same closed-loop methodology and multi-platform runtime as
[ProjectGauntlet](https://github.com/DanimanX/ProjectGauntlet): static analysis in
**Ghidra 12.2** (`SuperH:BE:32:SH-2`) feeding an iterative decompilation and
verification loop, paired with a native PC static SH-2 recompiler and modern
SDL3/Vulkan Saturn host (`recomp/`).

> **Status: 100.0% of `0KERNEL.BIN` decompiled to C · 0 errors in SHC 5.0r32 and GCC · reproducible SH-2 link · `GAME.BIN` analyzed in Ghidra · native PC recomp playable in both Saturn Mode and Arcade Mode.**
> Ghidra recovers **302 functions** (`26 664` code bytes) in the Japan boot kernel
> (`0KERNEL.BIN`, loaded at `0x06010000`) and **768 functions** (`182 035` code bytes)
> in `GAME.BIN` (`0x06020000`, exported to [`config/game_symbols.txt`](config/game_symbols.txt)
> and documented in [`docs/SUBSYSTEMS.md`](docs/SUBSYSTEMS.md)). All **302 / 302**
> `0KERNEL.BIN` functions compile with **0 errors** under both modern `sh-elf-gcc 13`
> (`make verify`) and Hitachi **SHC 5.0r32** (`make verify SHC=1`), and `make build`
> links them reproducibly into `build/1ST_READ.elf` and `build/1ST_READ.BIN`.
>
> **Compiler identification ([`docs/TOOLCHAIN.md`](docs/TOOLCHAIN.md)):** Fingerprinting
> all 302 functions of `0KERNEL.BIN` confirms **Hitachi SHC** linked against
> **Sega Basic Library (SBL / GFS)** (`r3` is the first scratch register in **56.6%** of
> functions, **83.5%** of `rts` delay slots are filled, `r14` frame pointers are 0, and
> `tools/find_tu_bounds.py` recovers **84 translation units** with 1009/1009 pool
> references inside their own TU). Verified `MATCHING` functions from `src/core/` are
> also wired into [`recomp/src/machine/decomp_bridge.c`](recomp/src/machine/decomp_bridge.c)
> and checked block-by-block against the SH-2 interpreter (`fhrun --verify`, **0 divergences**
> across 514M+ verified blocks).
>
> The native PC recompilation (`recomp/`) statically recompiles `0KERNEL.BIN` plus
> all **15 game overlays** (`WARNING.BIN`, `LOGO.BIN`, `OPENING.BIN`, `TITLEA/B.BIN`,
> `SELECTA/B.BIN`, `DEMOA/B.BIN`, `GAME.BIN`, `ENDINGA/B.BIN`, `RANKINGA/B.BIN`,
> `TEST.BIN`) — **60 771 basic blocks / 385 620 SH-2 instructions** — running **99.86%**
> of Master SH-2 instructions and **100.00%** of Slave SH-2 instructions as native C code
> at **636 FPS** (Vulkan GPU) / **277 FPS** (software) in desktop benchmarks (`0.5 ms/f` emu).
>
> No game binary is in the repository: `baserom/` is git-ignored by construction.
> Supply your own legally dumped disc image.

<!-- coverage:start -->
### Decompilation progress — Hyper Duel

**100.0% decompiled to C · 11 functions verified byte-exact**

`########################################`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 302 / 302 | 26664 / 26664 | **100.0%** |
| …of which byte-exact (MATCHING) | 11 | 108 | 0.4% |
| **Remaining** | 0 | 0 | **0.0%** |

Verifier: 11 byte-identical · 135 need review (DIFFERS) · 0 errors.
<!-- coverage:end -->

---

## Disc versions

| `VERSION` | Disc | Boot Executable | Load Address |
|---|---|---|---|
| `japan` | Technosoft, 1996 (`T-1809G`, `V1.001`) | `0KERNEL.BIN` (`crc32 8839e70a`, `6444aba3…`) | `0x06010000` |

## Bespoke Armored Mecha Cockpit 16:9 Bezel

<p align="center">
  <img src="assets/bezel_m2_showcase.png" alt="BusterGear bespoke Armored Mecha Cockpit 16:9 bezel during live Stage 1 combat" width="820" />
</p>

`recomp/assets/bezel/bustergear_16x9.jpg` + `bustergear_16x9.ini` (procedurally generated
at 2× supersampling by [`recomp/tools/gen_m2_bezel.py`](recomp/tools/gen_m2_bezel.py))
frames the pure 4:3 Saturn viewport (`1440×1080` inside `1920×1080`) in a **gunmetal-titanium
mecha cockpit bulkhead** with diagonal hazard chevrons, reactive hydraulic viewport clamps
(cobalt in Fighter Form, gold in Armor Form, crimson during Boss Alert), katakana `ハイパーデュエル`
stencils, and **10 asymmetric cockpit telemetry bays** (`recomp/src/host/bezel.cpp`,
`recomp/src/host/telemetry.h`):

| Wing | Bay | Live RAM / Input Signal | Behavior |
|---|---|---|---|
| **Left** | **01 SORTIE** | `0x060C9474` / `0x060C94B0` / `0x060C929E` | Displays `STG 01..08`, stage codename, `LIVE`/`IDLE` lamp, mission clock `MM:SS`, 8-stage sortie ladder, `SATURN`/`ARCADE`/`BOSS` badge, and progress rail |
| **Left** | **02 BUSTER GEAR** | `0x060C293E` / `0x060C932C` | Interactive `FTR:JET` / `ARM:MECH` transformation bay with live vector **Fighter Jet** &amp; **Bipedal Armor Mecha** blueprints tinted to the active pilot's livery, plus `MAIN CANNON` and `BUSTER WAVE` status cards |
| **Left** | **03 PILOT / UNIT** | `0x060C92AC` (Active Pilot) | Highlights the selected Buster Gear unit: `BG01G KEITH SPADER` (cobalt), `BG02G LISA ROWLAND` (crimson), or `BG03M DR.B LLOYD` (gold) |
| **Left** | **04 TRACER SQUAD** | `0x060C932C` (Support Charge) | Tracks 3 datalinked drone bays (`GNR`, `FTR`, `BST`), glowing emerald during charge and gold at `MAX BUSTER!` |
| **Left** | **05 HANGAR STOCK** | `0x060C9328` / `0x060C92E8` | Reserve unit counter (`xN`), 5 vector Buster Gear silhouettes in recessed stalls, 10-segment `INTEGRITY` bar (`NOMINAL` / `CAUTION` / `CRITICAL!`), and live `CREDITS` |
| **Right** | **06 FLIGHT SCORE** | `0x060C9308` / `0x060C9310` | 9-digit VFD-style live 1P score, WRAM Hi-Score, real-time `SCORE RATE` (`/S`), and 32-bar tactical oscilloscope sparkline |
| **Right** | **07 BUSTER CORE** | `0x060C932C` (Special Gauge) | `STANDBY` / `CHARGING` / `MAX BUSTER!` badge, percentage readout, 16-segment color-graded plasma reactor bar, and `CORE OUTPUT` tier |
| **Right** | **08 TACTICAL RDR** | `0x060C94B0` / Critical State | Live animated tactical radar scope with rotating sweep &amp; hostile contact blips; switches to flashing hazard-striped `BOSS ALERT` / `CRITICAL!` klaxon |
| **Right** | **09 CONTROL DECK** | Live Saturn Pad Word | Cockpit 8-way flight-stick gate (moving ball-top knob + amber thruster LEDs) + angled Sega Saturn 6-button (`X Y Z` / `A B C` + `L`, `R`, `ST`) deck |
| **Right** | **10 SYSTEM BUS** | Live Host State | `RAM FEED` lock status, `4:3 60HZ` video, `44.1K PI` adaptive audio, live `FRAME` counter, and dual-tone activity equalizer |

Automatically hides on 4:3 / 3:2 displays (`aspect < 1.48`) and scales cleanly from 720p handhelds (Nintendo Switch) to 1080p/4K desktop monitors.

## Native Recomp Enhancements (`recomp/`)

All host and machine optimizations from ProjectGauntlet v0.0.7 plus Hyper Duel-specific SH-2 fast paths are included out of the box:

- **Multi-Platform Builds (GitHub Releases)**:
  - **Desktop**: Linux `AppImage`, Windows `x64`, and macOS Universal (`arm64 + x86_64`) with SDL3 + Vulkan/Metal GPU compute shaders.
  - **PortMaster ARM64 Handhelds** (`RG_SDL2`, glibc 2.31+): Cortex-A53 tuned with async VDP2 + 4-thread VDP1 + pre-decoded threaded SCU DSP + SCSP optimizations + Hyper Duel Master & Slave SH-2 spin-wait fast paths (`22.6×` fewer SH-2 blocks/frame, `0.5 ms/f` emu on desktop).
  - **Nintendo Switch (`.nro`)**: powered by [`turbo-switch-vulkan`](https://github.com/kkozhelin/turbo-switch-vulkan) (Mesa 26.2.3 NVK static `libvulkan.a` + `VK_NN_vi_surface` hardware-scaled `vkCmdBlitImage` presenter) with automatic SDL2 fallback.
- **Native SH-2 Static Recompilation** (`sh2recomp.py`): recompiles `0KERNEL.BIN` and all 15 overlays (`WARNING`, `LOGO`, `OPENING`, `TITLEA/B`, `SELECTA/B`, `DEMOA/B`, `GAME`, `ENDINGA/B`, `RANKINGA/B`, `TEST`) to C at build time for both Master and Slave SH-2 CPUs (**0 divergent / 0 stale blocks** across 514M+ verified blocks).
- **Hyper Duel-Specific SH-2 Idle Fast Paths** (`recomp/src/machine/native.c`):
  - Catches Hyper Duel's Slave SH-2 FTCSR idle loop (`0x06020C7C`) and Master SH-2 VBlank/sync wait loops (`0x060228D0`, `0x060228F6`, `0x0602281A`), cutting executed SH-2 blocks per frame by **22.6×** (`136.8M -> 6.06M` across 600 Stage 1 frames) with **100% bit-exact pixel parity** vs the SH-2 interpreter.
- **Full Saturn Hardware Fidelity**:
  - **VDP1 & VDP2**: bit-exact integer DDA/Bresenham rasterizer, accurate VBlank Erase (`VBE`), `704×240`/`704×480` double-density interlace hi-res logos and menus, VDP2 Line Scroll (`LSTA`) + Line Color (`LNCLEN`), and `RBG0` perspective planes — verified **0 pixel differences** between Vulkan GPU compute and CPU software at both **1×** (96 frames) and **4×** (40 frames).
  - **Dual SH-2 HLE Boot**: built-in Slave SH-2 boot (`CMD_SSHON`, Slave VBR `0x06000400`) and `SINIT`/`MINIT` synchronization (no BIOS required; real Saturn BIOS optional).
  - **SCU DSP & SCSP**: pre-decoded computed-goto SCU DSP, Musashi 68000 sound driver, 35 Redbook CD-DA tracks (Arcade + Saturn arranged soundtracks), plus optional `music/trackNN.flac|ogg|wav` replacement.
- **GPU Compute Video (SDL_GPU / Vulkan SPIR-V & optional Metal MSL)**: VDP1/VDP2 redrawn at **1×–8×** internal resolution, optional **xBR** upscaler, **HD texture packs** (`textures/<hash>.png`, `--dump-textures DIR`), **CRT** shader, and **FMV smoothing**; automatic software fallback (`--software-video`).
- **Adaptive PI Audio & Remaster DSP**: smooth deadband PI dynamic rate resampling (`1.000×` exact pitch at `60.0 FPS`, **0 underruns, 0 dropped frames**) + click-free fade-out/fade-in recovery, plus optional SCSP mastering chain.
- **Modern UX**: 4:3 / Integer / Full Screen / 16:9 Widescreen aspect modes, Fast CD Loading toggle, 10 Save State slots (`F2`/`F4`, `F6`/`F7`), full keyboard + 2-gamepad input rebinding, FPS overlay, and in-app configuration menu (`Esc`/`Tab`).

## Architecture

```
baserom/japan/ (user-owned .cue/.bin)
   │  tools/extract_disc.py          system area → IP.BIN
   │                                 ISO root    → 0KERNEL.BIN (1ST_READ.BIN @ 0x06010000)
   ▼
baserom/japan/1ST_READ.BIN
   │  tools/ghidra/bootstrap.sh      Ghidra import + Saturn memory map
   ▼
Ghidra project ──► config/symbols.txt ──► tools/split_binary.py ──► asm/
   │
   ▼
src/ (302 C functions) ──► sh-elf-gcc ──► build/1ST_READ.elf ──► tools/verify_func.py
   │
   └──► recomp/ (CMake + sh2recomp.py) ──► recomp/build/bustergear (Native PC App)
```

## Target hardware

| Component | Detail |
|---|---|
| Main CPUs | 2 × Hitachi **SH7604** (SH-2), 32-bit RISC, big-endian, 16-bit opcodes, delay slots |
| Sound CPU | MC68EC000 + SCSP (512 KB sound RAM) + 35 CD-DA tracks |
| Work RAM | Low 1 MB @ `0x00200000`, High 1 MB @ `0x06000000` |
| CD Block | `0x05800000` |
| VDP1 / VDP2 | `0x05C00000` / `0x05E00000` |
| SCU (+DSP) | `0x05FE0000` |
| Boot image | `IP.BIN` (system area) → `0KERNEL.BIN` loaded at **`0x06010000`** |

## Quick start

```bash
# 1. Extract IP.BIN + 0KERNEL.BIN from your own Hyper Duel (Japan) disc
make extract DISC="baserom/japan/Hyper Duel (Japan).cue" VERSION=japan
make check   VERSION=japan

# 2. Build and verify the SH-2 C decompilation
make build
make verify
make coverage

# 3. Build the native PC recompilation (recomp/)
cmake -S recomp -B recomp/build -G Ninja \
  -DFH_DISC="$(pwd)/baserom/japan/Hyper Duel (Japan).cue"
cmake --build recomp/build -j3

# 4. Run Hyper Duel natively on PC
recomp/build/bustergear "baserom/japan/Hyper Duel (Japan).cue"
```

See [`recomp/README.md`](recomp/README.md) for all runtime options, controls, bezel preview flags, and GPU/Audio configuration.

## Repository language

Everything in this repository is written in **English**: documentation, code comments,
identifiers, UI menus, tool output, and commit messages.

## Legal notice

> [!IMPORTANT]
> This project contains no game code, ROMs, or assets. *Hyper Duel* is
> © Technosoft / Sega. All target binaries must be dumped by the end user from
> their own legally acquired disc, exclusively for preservation, study, and
> research. Do not commit disc images or extracted binaries: `baserom/` is
> git-ignored by construction.
>
> `assets/banner.png` is an original illustration created for this repository, and
> `recomp/assets/bezel/bustergear_16x9.jpg` is procedurally rendered by
> `recomp/tools/gen_m2_bezel.py`; neither is extracted from the game or contains game data.
