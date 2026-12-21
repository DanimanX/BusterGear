# Hyper Duel — Subsystems & Architecture

Technical reference for **Hyper Duel** (Sega Saturn, Japan `T-1809G`, `V1.001`, Technosoft, 1996) derived from static analysis in **Ghidra 12.2** (`SuperH:BE:32:SH-2`) and verified live Work RAM telemetry dumps.

---

## 1. Recovery Overview

| Binary | Load Address | File Size | Ghidra Project | Symbol File | Functions | Code Bytes | Status |
|---|---|---:|---|---|---:|---:|---|
| `0KERNEL.BIN` (`1ST_READ.BIN`) | `0x06010000` | 43,964 B (`0xABBC`) | `ghidra_proj/bustergear` | [`config/symbols.txt`](../config/symbols.txt) | 302 | 26,664 B (60.7%) | 100.0% decompiled to C in `src/` (0 errors GCC + SHC 5.0r32) |
| `GAME.BIN` | `0x06020000` | 542,072 B (`0x84578`) | `ghidra_proj/bustergear` | [`config/game_symbols.txt`](../config/game_symbols.txt) | 768 | 182,035 B (`0x2C713`, 33.6%) | Ghidra symbols exported; statically recompiled in `recomp/` |

---

## 2. High Work RAM & Overlay Memory Map

All addresses are physical 29-bit Saturn bus addresses (`addr & 0x1FFFFFFF`). Code commonly accesses hardware registers through the SH-2 cache-through mirror (`0x20000000` base).

```mermaid
flowchart TD
    BIOS["0x06000000 - 0x06000FFF<br/>BIOS Vectors / Jump Table"]
    KERNEL["0x06010000 - 0x0601ABBB<br/>0KERNEL.BIN (43,964 B)<br/>Resident kernel, SBL/GFS CD, SMPC, SCU, VDP helpers"]
    OVL["0x06020000 - 0x060A4577<br/>Overlay Slot (15 modules)<br/>GAME.BIN (542 KB) / TITLEA,B / SELECTA,B / OPENING / ENDINGA,B / RANKINGA,B"]
    SYNC["0x060BFC04 - 0x060BFC1E<br/>VBlank Sync Counters & Frame Wait Flags"]
    STATE["0x060C2938 - 0x060C9504<br/>Player State, Buster Gear Form, Pilot, Score, Lives, Gauge & Stage RAM"]

    BIOS --> KERNEL --> OVL --> SYNC --> STATE
```

### 15 Overlay Modules (`0x06020000`)

All 15 overlay binaries begin with the identical Hitachi SHC CRT0 prologue at offset `0x00` and are statically recompiled at build time by `recomp/tools/sh2recomp.py`:

| Module | Size (B) | Recompiled Blocks | Recompiled Insns | Role |
|---|---:|---:|---:|---|
| `WARNING.BIN` | 26,420 | 1,491 | 7,660 | Legal/boot warning screen |
| `LOGO.BIN` | 33,056 | 2,004 | 10,803 | Technosoft animated logo (`704×240`) |
| `OPENING.BIN` | 86,648 | 6,241 | 29,936 | Opening Cinepak movie (`OPENING.CPK`, `CPK 1.20`) |
| `TITLEA.BIN` | 42,225 | 2,278 | 12,390 | Arcade Mode title screen (`1993` arcade presentation) |
| `TITLEB.BIN` | 81,080 | 4,239 | 21,698 | Saturn Mode title, options, sound test, ranking viewer |
| `SELECTA.BIN` | 41,205 | 2,322 | 12,609 | Arcade Mode Buster Gear unit selection |
| `SELECTB.BIN` | 65,337 | 3,344 | 17,619 | Saturn Mode pilot/unit select (`BG01-G`, `BG02-G`, `BG03-M`) |
| `DEMOA.BIN` | 42,345 | 2,339 | 12,512 | Arcade Mode attract demo |
| `DEMOB.BIN` | 55,361 | 2,612 | 14,245 | Saturn Mode attract demo |
| `GAME.BIN` | 542,072 | 19,940 | 184,885 | Complete 8-stage gameplay engine (Arcade & Saturn modes) |
| `ENDINGA.BIN` | 60,663 | 3,116 | 16,911 | Arcade Mode ending sequence |
| `ENDINGB.BIN` | 47,029 | 2,615 | 13,834 | Saturn Mode ending sequence |
| `RANKINGA.BIN` | 35,325 | 2,108 | 11,321 | Arcade Mode high-score entry |
| `RANKINGB.BIN` | 48,441 | 2,303 | 12,564 | Saturn Mode high-score entry |
| `TEST.BIN` | 53,061 | 2,676 | 13,495 | Arcade service/test menu |

---

## 3. Verified Live Work RAM Telemetry Map (`recomp/src/host/telemetry.h`)

All offsets below were empirically verified by controlled live WRAM snapshots (`fhrun --dump-hwram`) across Saturn Mode, Arcade Mode, all 3 selectable pilots, and Fighter↔Armor transformations:

| Physical Address | Type (BE) | Description |
|---|---|---|
| `0x060C929E` | `u16` | Game Mode (`1` = Saturn Mode, `0` = Arcade Mode) |
| `0x060C92AC` | `u16` | Selected Pilot / Unit (`0` = `BG01-G` Keith Spader, `1` = `BG02-G` Lisa Rowland, `2` = `BG03-M` Dr. B. Lloyd) |
| `0x060C92E8` | `u32` | Credits remaining |
| `0x060C9308` | `u32` | 1P Live Score |
| `0x060C9310` | `u32` | Hi-Score (default `100,000`) |
| `0x060C9328` | `u32` | 1P Reserve Buster Gear Units (Lives) |
| `0x060C932C` | `u32` | Special / Buster Gauge charge (`0..120+`) |
| `0x060C293E` | `u16` | Buster Gear Form (`0` = Fighter Form, `1` = Armor Form) |
| `0x060C9474` | `u32` | Current Stage (`1..8`) |
| `0x060C94B0` | `u32` | Stage Frame Counter (`60 Hz`) |

---

## 4. Key SH-2 Synchronization Loops (`recomp/src/machine/native.c`)

Profiling Stage 1 combat revealed 4 tight polling loops that account for >95% of idle SH-2 cycles per frame:

| CPU | Address | Pattern | Optimization Result |
|---|---|---|---|
| Slave SH-2 | `0x06020C7C` | `mov r11,r4; dt r4; bf -3; mov.b @r13,r3; extu.b r3,r3; tst r8,r3; bt -8` (`FTCSR` poll) | Fast-forwarded to slice boundary until `SINIT` |
| Master SH-2 | `0x060228D0` | `dt` VBlank counter + wait flag poll (`0x060BFC1E` / `0x060BFC1A`) | Fast-forwarded to VBlank slice boundary |
| Master SH-2 | `0x060228F6` | Alternate `dt` VBlank wait loop | Fast-forwarded to VBlank slice boundary |
| Master SH-2 | `0x0602281A` | `dt` WRAM wait flag poll (`0x060228C0` literal) | Fast-forwarded to slice boundary |

Together these reduce executed SH-2 blocks over 600 Stage 1 frames from **136.8M** to **6.06M** (**22.6× reduction**) and cut frame emulation time from **1.7 ms** to **0.5 ms** (**636 FPS** Vulkan GPU on desktop) with **0 pixel differences** vs the SH-2 interpreter.
