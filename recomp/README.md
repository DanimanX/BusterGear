# BusterGear recomp — Hyper Duel (Sega Saturn) for PC

Native PC static recompilation of **Hyper Duel** (Sega Saturn, Japan `T-1809G`,
Saturn Mode & Arcade Mode), built on the BusterGear decompilation in this repository.

> **Bring your own disc.** Nothing from the game is included. You need your own
> original disc dumped to `.cue/.bin` (or `.iso`). Target release: Japan `T-1809G`
> (`0KERNEL.BIN`, crc32 `8839e70a`).

<p align="center"><img src="../assets/recomp_demo.gif?v=0.0.3" alt="Hyper Duel running natively with the bespoke Armored Mecha Cockpit 16:9 bezel" width="720" /></p>

## Features & Enhancements

- **Host & Display**: SDL3 desktop window (SDL2 handheld & Nintendo Switch options via `-DFH_SDL2=ON` + Turbo Switch Vulkan),
  in-game configuration menu (`Esc`/`Tab`), 4:3 Original / Integer / Full Screen / 16:9
  Widescreen aspect modes, FPS overlay, 2-gamepad support, and automatic disc identification.
- **Bespoke Armored Mecha Cockpit 16:9 Bezel (`bustergear_16x9`)**: procedurally generated gunmetal-titanium cockpit bulkhead (`tools/gen_m2_bezel.py`)
  with reactive hydraulic viewport clamps and 10 live RAM & controller telemetry bays (`src/host/bezel.cpp`, `src/host/telemetry.h`):
  - **Left Wing**: `01 SORTIE` (`0x060C9474`/`0x060C94B0`/`0x060C929E`: stage, codename, clock, 8-stage ladder, `SATURN`/`ARCADE` mode, `BOSS`), `02 BUSTER GEAR` (`0x060C293E`: live Fighter Jet & Armor Mecha vector blueprints + Main Cannon & Buster Wave cards), `03 PILOT / UNIT` (`0x060C92AC`: Keith Spader `BG01G`, Lisa Rowland `BG02G`, Dr. B. Lloyd `BG03M`), `04 TRACER SQUAD` (`0x060C932C`: 3 datalinked drone bays), and `05 HANGAR STOCK` (`0x060C9328`/`0x060C92E8`: vector Buster Gear silhouettes, credits, integrity bar).
  - **Right Wing**: `06 FLIGHT SCORE` (`0x060C9308`/`0x060C9310`: 9-digit VFD score, Hi-Score, `/S` rate + 32-bar oscilloscope), `07 BUSTER CORE` (`0x060C932C`: 16-segment plasma reactor + `MAX BUSTER!`), `08 TACTICAL RDR` (animated radar scope + hazard-striped `BOSS ALERT`/`CRITICAL!` klaxon), `09 CONTROL DECK` (live 8-way cockpit flight stick + Saturn 6-button + L/R/ST), and `10 SYSTEM BUS`.
- **Saturn Machine**: dual Hitachi SH-2 (Master + Slave SH-2 with full HLE boot and `MINIT`/`SINIT`
  synchronization), SCU + pre-decoded threaded DSP, SMPC, CD block HLE (with Fast CD Loading toggle), VDP1/VDP2
  software reference renderer (including `704×240`/`704×480` hi-res titles and `320×224` gameplay), SCSP +
  Musashi 68000 sound driver, and 35-track CD-DA playback — no BIOS required (real BIOS optional).
- **Native Recompiled Code**: `tools/sh2recomp.py` statically recompiles `0KERNEL.BIN` plus
  all 15 overlays (`WARNING`, `LOGO`, `OPENING`, `TITLEA/B`, `SELECTA/B`, `DEMOA/B`, `GAME`,
  `ENDINGA/B`, `RANKINGA/B`, `TEST`) to C at build time for both SH-2 CPUs, paired with
  Hyper Duel Master/Slave SH-2 spin-wait fast paths (`22.6×` block reduction, `636 FPS` Vulkan GPU).
- **GPU Compute Video (SDL_GPU / Vulkan SPIR-V & optional Metal MSL)**: VDP1 and VDP2 redrawn at
  **1×–8×** internal resolution on compute shaders, optional **xBR**, **HD texture packs**
  (`textures/<hash>.png`, `--dump-textures DIR`), **CRT** shader, and **FMV smoothing**;
  falls back automatically to software rendering (`--software-video`).
- **Adaptive PI Audio & Remaster DSP**: smooth deadband PI dynamic rate resampling + click-free underrun recovery ramps (`0` underruns, `1.000×` pitch at `60.0 FPS`), optional mastering chain on the SCSP mix, plus `music/trackNN.flac|ogg|wav` CD-DA soundtrack replacement.
- **Save States & Rebinding**: 10 save state slots (`F2`/`F4`, `F6`/`F7`) stored in
  `states/bustergear-{bios|hle}-N.bgs`, and full keyboard + gamepad rebinding in the `INPUT` tab.

## Building

```bash
cmake -S recomp -B recomp/build -G Ninja \
  -DFH_DISC="/path/to/Hyper Duel (Japan).cue"
cmake --build recomp/build -j3
```

`FH_DISC` statically recompiles the boot kernel and all 15 game overlays to C from your disc;
without it the app falls back to the SH-2 interpreter.

## Running

```bash
recomp/build/bustergear "/path/to/Hyper Duel (Japan).cue"
recomp/build/bustergear --check disc.cue
recomp/build/bustergear --bezel-preview out.bmp --lives 2 --weapon 1 --speed 0 --craw 3 --overweapon 0.90 --boss --score 28460 --stage 1 --pad 6A7F
recomp/build/bustergear disc.cue --interpret
recomp/build/bustergear disc.cue --software-video
recomp/build/fhrun disc.cue --frames 2400 --verify
```

## Default Controls

| Key / Button | Saturn Pad / Action |
|---|---|
| Arrows, D-pad, Left Stick | D-pad |
| Enter, Start | Start |
| Z / X / C, South / East / R1 | A (Shot) / B (Transform Fighter↔Armor) / C (Tracer) |
| A / S / D, West / North / L1 | X / Y / Z |
| Q / W, L2 / R2 | L / R |
| Esc / Tab, Select+Start, Guide | In-game menu |
| Q / E, L1 / R1 | Menu tabs |
| F11 | Fullscreen |
| F2 / F4 | Save / Load state (current slot) |
| F6 / F7 | Previous / Next state slot (0–9) |
