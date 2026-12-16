# Chaos VI effect packs

An effect pack adds effects to Chaos VI without changing Chaos VI itself. Packs can be made and shared on their own.

## Lua or C++?

Chaos VI takes packs written either way, and one pack folder can hold both (`.lua` files and `.dll` files side by
side). Chaos VI's own effects are built in and stay as they are; they show as "Chaos VI (built in)" under
**Effects by Pack**.

| | Lua (`Lua\README.md`) | C++ (this file) |
|---|---|---|
| What you need | a text editor | Visual Studio's C++ tools |
| Making a change | edit the file, restart the game or press Insert | edit, rebuild the DLL, restart |
| Game commands | all of ViceHook's list, by name | all of ViceHook's list |
| Waiting | `chaos.wait`, spawns wait for you | your own jobs on the script fiber |
| Beyond the command list (game memory, the game's own routines, patches) | no | yes, through ViceHook |
| Files, programs, internet | no | yes |
| Heavy work each frame | a quarter of a second per call at most | no limit |
| If it goes wrong | the effect switches off, the error is logged | a crash in the pack is caught and the effect switches off; anything else it breaks is on the pack |
| Safe to install from anyone | yes | only from people you trust |

**Use Lua** for almost everything: effects made of game commands, spawns, loops over nearby people and vehicles,
timers.

**Use C++** when an effect needs something Lua can't reach: reading or changing the game's memory, calling the
game's own routines that aren't in the command list (as Chaos VI's body size and Big Head Mode do), patches, or
talking to files or other programs.

## Installing a pack

Put the pack's DLL in its own folder under the game's mods folder (where your ViceHook loader loads plugins from):

```
mods\
  ChaosVI.asi
  ChaosVI\
    effects\
      Example\
        ExamplePack.dll
      Somebody's Pack\
        SomebodysPack.dll
```

The folder's name is the pack's name. Restart the game, or press Insert to reload the plugins. The pack's effects show
in Chaos VI's menu (Ctrl+.) under **Choose Effects**, in their categories. A pack that brings a new category gets its
own header there. ViceHook.log lists each pack and how many effects it added.

Only install packs from people you trust: a pack is code that runs in the game like any other mod.

## Weights

Every effect and every category in **Choose Effects** has a weight from 0 to 10, 5 by default. How often an effect
comes up, in random picks and in votes, is its weight times its category's. 0 switches it off; "All <category>" at
0 switches off the whole category.

## Making a pack

You need Visual Studio's C++ tools (the "Desktop development with C++" workload).

1. Copy the `Example` folder and rename the copy: the new name becomes the pack's name.
2. Edit the `.cpp` files. Every `.cpp` in the folder is built into the pack, so one file per effect (or per pair that
   belong together) keeps it easy to manage, with one file that registers them all. Each effect is one `ChaosEffect`:

| Field | What it is |
|---|---|
| `name` | Shown in the menu, the overlay and votes. Must not match any other effect's name. |
| `category` | The menu group, such as `"Peds"`, `"Vehicles"` or `"Teleport"`. A new name gets its own header. |
| `length` | `CHAOS_INSTANT`, `CHAOS_SHORT`, `CHAOS_LONG` or `CHAOS_META`. |
| `desc` | One line for the menu. |
| `start` | Runs when the effect begins. For an instant effect it's everything the effect does. |
| `tick` | Runs every frame while a timed effect lasts. Optional. |
| `stop` | Runs when the effect's time is up or it's stopped; undo what you changed here. Optional. |
| `usable` | Returns nonzero if the effect can start now, for example "the player is in a vehicle". Optional. |
| `conflict` | Effects with the same conflict name never run together. `"player size"` also keeps it from running with Chaos VI's own size effects (Little Fella, Huge Player, Everyone Is Small/Huge). Optional. |
| `weight` | The default weight, 1-10 (0 means 5). |
| `startsOff` | Nonzero: the effect is off until the player turns it on. |

   Add each one with `api->addEffect(&effect)` in `ChaosVI_RegisterPack`.
3. Build it with `build_pack.bat <folder>`. That makes `<folder>\<folder>Pack.dll`.
4. Copy the DLL to `mods\ChaosVI\effects\<Pack Name>\`.

Rules:
- `start`, `tick`, `stop` and `usable` run every frame on Chaos VI's own script. They must return quickly and must never
  wait. Put anything that waits (loading a model, a delay) in `api->runJob(fn, user)`, which runs it where waiting is
  fine.
- Natives come from `vicehook\inc\natives.h` (the ViceHook SDK, MIT licence, see `vicehook\LICENSE` and
  `vicehook\NOTICE.md`).
- If a pack's function crashes, Chaos VI switches that effect off until the game restarts and says so in ViceHook.log.
  The game goes on.

## The example

`Example` has three effects that need C++, all starting switched off. It's installed as the `Example C++` pack, and
that installed folder (`mods\ChaosVI\effects\Example C++\`) holds everything to change and rebuild it in place: the
`.cpp` files, the headers (`sdk\`) and `build.bat`. Run `build.bat` with the game closed and it rebuilds
`ExamplePack.dll` right there. To start a pack of your own, copy that folder under a new name.

| File | Effects | Shows |
|---|---|---|
| `pack.cpp` | | registering a pack's effects; finding the pack's own folder |
| `spots.cpp` | Remember This Spot, Back To That Spot | a file the pack keeps (`spots.txt` beside the DLL), so a spot survives a game restart |
| `wobbly_size.cpp` | Wobbly Size | calling the game's own routines (here its ped scale, as Menyoo DX12 does) safely: only on the right game build, each routine's first bytes checked, every call guarded so a fault switches the effect off |

The routines' addresses in `wobbly_size.cpp` are for GTA VI 1.0.2.1; on any other build the effect switches itself
off.
