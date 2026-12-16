# Chaos VI Lua effect packs

A Lua pack adds effects to Chaos VI with plain text files: no compiler, no Visual Studio. Open a `.lua` file in any
text editor (Notepad works; VS Code with a Lua extension is nicer), change it, and restart the game or press Insert
to reload the plugins.

Chaos VI has Lua 5.4 built in (from lua.org, MIT licence).

## Lua or C++?

Chaos VI takes packs written either way, and one pack folder can hold both (`.lua` files and `.dll` files side by
side). Chaos VI's own effects are built in and stay as they are; they show as "Chaos VI (built in)" under
**Effects by Pack**.

| | Lua (this file) | C++ (`..\README.md`) |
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

Each pack is a folder under the game's mods folder (where your ViceHook loader loads plugins from). The folder's name is the pack's name.

```
mods\
  ChaosVI.asi
  ChaosVI\
    effects\
      Example Lua\
        examples.lua
      Somebody's Pack\
        cars.lua
        peds.lua
```

Every `.lua` file in a pack folder is loaded, in name order. ViceHook.log lists each file and how many effects it
added, and any error with its file name and line number.

A pack's effects show in Chaos VI's menu (Ctrl+.) under **Choose Effects** in their categories, and under
**Effects by Pack**.

## Organising a pack

One effect per file is the easiest to manage: a file's name says what's in it, an effect is shared by sending one
file, and taking one out is deleting its file. A file can still hold several effects if they belong together.

All files of all packs run in one Lua, in name order (pack folders A to Z, then the files in each). So helpers that
several files use can go in a file named to load first, such as `_shared.lua`, as globals:

```lua
-- _shared.lua
function everyVehicle(radius)          -- nearby vehicles plus yours
    local list = chaos.nearbyVehicles(radius or 80, 30)
    local mine = chaos.vehicle()
    if mine then table.insert(list, mine) end
    return list
end
```

Give helpers names unlikely to clash with other packs' (a prefix such as `mypack_everyVehicle` is safest).

## An effect

```lua
chaos.effect{
    name = "Everyone Hops",        -- unique across all packs
    category = "Peds",             -- menu group; a new one gets its own header
    type = "instant",              -- "instant", "short", "long" or "meta"
    desc = "Everyone near you jumps.",   -- one line for the menu (optional)
    weight = 5,                    -- 1-10, how often it comes up (optional, 5 by default)
    startsOff = false,             -- true: off until the player gives it a weight (optional)
    conflict = "jumping",          -- effects with the same conflict name never run at once (optional);
                                   -- "player size" also keeps it apart from Chaos VI's own size effects

    usable = function() return true end,   -- can it start right now? (optional)
    start = function() end,        -- when it starts
    tick = function(dt) end,       -- every frame while it lasts (short, long, meta); dt = seconds since last frame
    stop = function() end,         -- when it ends (short, long, meta)
}
```

An effect needs a `start` or a `tick`. "short" and "long" last as long as the menu's Short and Long Effect Time;
"meta" effects are Chaos VI's own meta effects and use Meta Effect Length.

## Game commands

Every game command in the ViceHook native list can be called by name as `NAMESPACE.COMMAND(...)`, for example
`ENTITY.SET_ENTITY_HEALTH(ped, 200, nil, false, false)` or `VEHICLE.SET_VEHICLE_FORWARD_SPEED(car, 40)`.
The list, with each command's arguments, is `natives.h` (in the Pack SDK: `vicehook\inc\natives.h`).

| In the native list | In Lua |
|---|---|
| `Entity`, `Ped`, `Vehicle`, `Object` | an entity value (from `chaos.player()`, a spawn, a list, or a command); `nil` for none |
| `Vector3` | a table `{x=, y=, z=}` (`chaos.vec(x, y, z)` makes one) |
| `BOOL` | `true` / `false` |
| `int`, `float`, `Any` | numbers |
| `Hash` | a number, or a name string (hashed for you) |

A command the game doesn't like may fault inside the game: that's caught, and becomes a Lua error.

## The `chaos` helpers

| Helper | What it does |
|---|---|
| `chaos.effect{...}` | adds an effect (above); returns false if refused (the log says why) |
| `chaos.player()` | your character |
| `chaos.vehicle()` | the vehicle you're in, or nil on foot |
| `chaos.coords(e)` | where an entity is, as `{x, y, z}`; you if `e` is left out |
| `chaos.vec(x, y, z)` | a position table |
| `chaos.nearbyPeds(radius, max)` | a list of people near you, not you (defaults 50 m, 30) |
| `chaos.nearbyVehicles(radius, max)` | a list of vehicles near you, not yours (defaults 50 m, 30) |
| `chaos.push(e, x, y, z)` | shoves an entity; scaled by its weight, so the same numbers move a person and a truck alike |
| `chaos.spawnVehicle(model, pos, heading)` | makes a vehicle and returns it, or nil; waits for the game |
| `chaos.spawnPed(model, pos, heading)` | the same for a person |
| `chaos.spawnObject(model, pos)` | the same for an object |
| `chaos.wait(ms)` | pauses the function; the game keeps running |
| `chaos.run(function() ... end)` | runs a function on the side, so it can wait without holding anything up |
| `chaos.notify(text)` | a message on screen |
| `chaos.log(text)` | a line in ViceHook.log |
| `chaos.now()` | the time in seconds |
| `chaos.joaat(name)` | the game's 32-bit hash of a name |
| `chaos.modelKey(name)` | the game's 64-bit model key of a name |

Entities have `e:valid()` (not "none") and `e:exists()` (still in the world). Entities compare with `==`.

Spawn positions default to 5 m in front of you, facing your way. Models are named as in Kerosene's lists, for
example `"bmx"`. Spawned things are removed by Clean Up Chaos.

**Waiting.** `chaos.wait` and the spawn helpers only work in `start`, `stop` and `chaos.run`. They don't work in
`tick` or `usable`, which have to finish within the frame.

## What a pack can't do

Packs are safe to share and to run:

- no files, programs or internet: Lua's `io`, `os`, `package` and `debug` libraries aren't there, and `dofile` and
  `loadfile` are gone;
- a call that runs longer than a quarter of a second (an endless loop) is stopped with an error;
- all packs together can use up to 128 MB.

If an effect's script hits an error, that effect is switched off until the game restarts, and the error goes to
ViceHook.log with the file and line. The game and every other effect carry on.

## The example

`Example Lua` has five commented effects, one per file, all starting switched off:

| Effect | Shows |
|---|---|
| Placeholder | a template to copy |
| Heal Me | calling game commands |
| Bouncy Vehicles | keeping state for each vehicle between frames, and noticing a hit (a touch plus a jolt) to throw it away from it |
| Explosion | blowing you (and your vehicle) up |
| Surprise BMX | spawning, and `usable` |

For what C++ packs are for, see the `Example C++` pack (source in the Pack SDK's `Example` folder).
