# Disc and Executable Format — Hyper Duel (Sega Saturn)

## 1. Images supported by `tools/extract_disc.py`

| Input | Geometry | User-data offset |
|---|---|---|
| `.cue` + `.bin` `MODE1/2048` | 2048 B/sector | 0 |
| `.cue` + `.bin` `MODE1/2352` | 2352 B/sector | 16 |
| `.cue` + `.bin` `MODE2/2352` | 2352 B/sector | 24 (Form 1) |
| `.iso` | 2048 B/sector | 0 |

The extractor validates the geometry by reading the *Primary Volume
Descriptor* (`CD001` at sector 16) before walking ISO9660.

## 2. `IP.BIN` (Hyper Duel Japan `T-1809G`, `V1.001`)

- Occupies the first 16 sectors of Track 01 (32 KB, system area).
- Header fields verified from retail disc dump:

| Offset | Field | Value (`Hyper Duel (Japan)`) |
|---|---|---|
| `0x00` | Magic | `SEGA SEGASATURN ` |
| `0x10` | Maker ID | `SEGA TP    T-18` (Technosoft) |
| `0x20` | Product number | `T-1809G` |
| `0x2A` | Version | `V1.001` |
| `0x30` | Release date | `19961002` |
| `0x38` | Device info | `CD-1/1` |
| `0x40` | Area codes | `J` |
| `0x60` | Game title | `HYPER DUEL` |
| `0xF0` | First Read Load Address | `0x06010000` |

## 3. Boot Executable & Overlay Modules

- **Boot executable:** `0KERNEL.BIN` (43,964 bytes, `crc32 8839e70a`, loaded at `0x06010000`).
  Stored locally under the canonical name `baserom/japan/1ST_READ.BIN` (git-ignored).
- **15 Code Overlays** (all loaded at `0x06020000` by `0KERNEL.BIN`):
  - Boot & Intro: `WARNING.BIN` (26 KB), `LOGO.BIN` (33 KB), `OPENING.BIN` (87 KB, Cinepak `OPENING.CPK`)
  - Arcade Mode (`A`): `TITLEA.BIN`, `SELECTA.BIN`, `DEMOA.BIN`, `ENDINGA.BIN`, `RANKINGA.BIN`
  - Saturn Mode (`B`): `TITLEB.BIN`, `SELECTB.BIN`, `DEMOB.BIN`, `ENDINGB.BIN`, `RANKINGB.BIN`
  - Main Gameplay & Service: `GAME.BIN` (542 KB — complete gameplay engine for all 8 stages in both Arcade and Saturn modes), `TEST.BIN` (53 KB)
- **Data Packs & Sound:** `KIHON00A/B.PAC`, `STAGE01A..08B.PAC`, `SOUND000.PAC`, `SDDRVS.TSK`, `S_HD_MAP.BIN`, plus **35 Redbook CD-DA audio tracks** (Tracks 02–36).

## 4. Legal & Integrity Notes

- Never commit `.cue`, `.bin`, `.iso`, `.7z`, `IP.BIN`, or `1ST_READ.BIN` (`baserom/` is git-ignored by construction).
- `make check VERSION=japan` verifies the extracted `1ST_READ.BIN` SHA-256 (`6444aba3fe857361b4587112c0d327adc4d6056aab3d9f20b0350a9f37918764`) and `IP.BIN` header.
