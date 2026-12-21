# Toolchain & Compiler Identification — Hyper Duel (Sega Saturn)

This document records the empirical measurements used to identify the compiler that
built **Hyper Duel** (`T-1809G`, Japan, Technosoft, 1996) and how the verification
loop runs against the retail `0KERNEL.BIN` executable (`0x06010000`, 43,964 bytes).

## Which compiler built this game?

Running `tools/fingerprint.py` on all **302** Ghidra-recovered functions of
`0KERNEL.BIN` gives an unambiguous signal:

| Metric | Retail `0KERNEL.BIN` | Hitachi SHC 5.0r32 | Cygnus `2.7-96q3` | `sh-elf-gcc 13` |
|---|---:|---:|---:|---:|
| First scratch register = `r3` | **56.6%** (151/267) | ~50%+ | ~10% | ~10% |
| First scratch register = `r1` | **7.9%** (21/267) | ~10% | ~71% | ~78% |
| `rts` delay slot filled | **83.5%** (289/346) | ~75–85% | ~77% | ~75% |
| Pool-load destination = `r3` | **41%** (`r2` 25%, `r1` 10%) | ~41% | ~15% | ~10% |
| `r14` frame-pointer prologues | **0** | 0 | optional | optional |
| SDK library family | **Sega Basic Library (SBL / GFS)** + `CPK Version 1.20 1995-10-05` | — | — | — |

**Conclusion:** *Hyper Duel* was compiled with **Hitachi SHC** (the Sega Saturn
Hitachi C compiler) linked against **Sega Basic Library (SBL)** — the same compiler
and kernel foundation Technosoft later evolved for *Thunder Force V* (`T-1811G`, 1997).

## Recovering the translation units (`tools/find_tu_bounds.py`)

Because Hitachi SHC shares one literal pool per translation unit, a function compiled
in isolation carries a different `mov.l @(disp,pc)` displacement than it does inside
the retail image. Running `make tu-bounds` on `0KERNEL.BIN` recovers:

- **84 translation units** across 43,964 bytes (`26,664` bytes in 302 functions)
- **98 literal pool blocks** (490 words, 1,818 referenced bytes)
- **1,009 / 1,009 (100.00%)** PC-relative pool references land inside their predicted TU (**0 strays**)
- **63** multi-function TUs

## Running the three compilers

This repository supports three SH-2 compilers for verification:

1. **Hitachi SHC 5.0r32** (`tools/shc/setup.sh`, 32-bit Windows PE under `wine`):
   ```bash
   tools/shc/setup.sh --check
   make verify SHC=1
   ```
   Drives `shc.exe` via `tools/shc/cc.py` and translates SHC assembly via `tools/shc/shc_asm.py`
   into `sh-elf-as` ELF objects so every function can be diffed against retail `0KERNEL.BIN`.
2. **Cygnus `2.7-96q3`** (`tools/cc1/setup.sh`, Sega DTS November 1996):
   ```bash
   make verify CC1=1
   ```
3. **Modern `sh-elf-gcc 13.3.0`** (`tools/sh-elf/setup.sh`):
   ```bash
   make build
   make verify
   ```

`make coverage` trusts `work/verify_shc.json` whenever it exists, so the `MATCHING`
counts in `README.md` are backed by independent byte-for-byte verification against
Hitachi SHC 5.0r32.
