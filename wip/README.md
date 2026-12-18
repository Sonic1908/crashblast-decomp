# Work in progress

Target spawner (`C020026d8`, 0x020026D8-0x02002C9F). Not wired into `make match` yet:
`wip/game.hpp` is `include/game.hpp` plus the real `Lane`/`Round` types and class layout.

| Function | Address | Status |
|---|---|---|
| constructor | 0x020026D8 | close, 20 bytes short (register allocation of the lane loop) |
| `M020027B4` (start of round) | 0x020027B4 | matches (228 bytes) |
| `M02002898` (spawn timer) | 0x02002898 | close, a few instructions off (speed expression) |
| `M020029C4` (create target) | 0x020029C4 | not close yet (jump table / locals) |
