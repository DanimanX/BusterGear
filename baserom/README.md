# baserom/

Place your own legally dumped **Hyper Duel (Japan, `T-1809G`)** Sega Saturn disc image
(`.cue` + `.bin` or `.iso`) in `baserom/japan/`, then run:

```bash
make extract DISC="baserom/japan/Hyper Duel (Japan).cue" VERSION=japan
make check   VERSION=japan
```

Everything inside `baserom/` (except this file and `.gitkeep`) is git-ignored by construction.
Never commit disc images or extracted binaries.
