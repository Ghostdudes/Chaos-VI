# Chaos VI Pack SDK

Chaos VI's effect packs are written in Lua: see [`Lua/README.md`](Lua/README.md), and the `Example Lua` pack in
[`Lua/Example Lua`](Lua/Example%20Lua).

C++ packs (Chaos VI 0.11-0.13) are no longer loaded: Chaos VI 0.14 runs only `.lua` files. What C++ packs were for
(the game's own routines, keeping a file) is now in `chaos.` helpers, such as `chaos.setScale` and `chaos.save`.
