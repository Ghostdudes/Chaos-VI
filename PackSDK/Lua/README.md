# Chaos VI Lua effect packs

A Lua pack adds effects to Chaos VI with plain text files: no compiler, no Visual Studio. Open a `.lua` file in any
text editor (Notepad works; VS Code with a Lua extension is nicer), change it, and restart the game or press Insert
to reload the plugins.

Chaos VI has Lua 5.4 built in (from lua.org, MIT licence).

## Chaos VI's own effects are a Lua pack too

Effect packs are Lua only: Chaos VI 0.14 stopped loading C++ pack DLLs. All of Chaos VI's own effects are a Lua pack,
`effects\Chaos VI\`, one file per effect. They're the best examples there are: open any of them to see how it's done.

Don't edit them in place: updating Chaos VI replaces that folder. To change one, copy its file into a pack of your own
and give the effect a new name.

Some effects need more than game commands: gravity, a ped's size, a body swap, the rains, Chaos VI's own timer... Those
parts are in Chaos VI itself and come to Lua as `chaos.` helpers (below), so any pack can use them.

## Installing a pack

Each pack is a folder under the game's mods folder (where your ViceHook loader loads plugins from). The folder's name is the pack's name, unless it has a `pack.json` (below).

```
mods\
  ChaosVI.asi
  ChaosVI\
    effects\
      Chaos VI\              (Chaos VI's own effects)
        pack.json
        thunderstorm.lua
        ...
      Example Lua\
        pack.json
        heal_me.lua
        ...
      Somebody's Pack\
        cars.lua
        peds.lua
```

Every `.lua` file in a pack folder is loaded, in name order. ViceHook.log lists each file and how many effects it
added, and any error with its file name and line number.

A pack's effects show in Chaos VI's menu (Ctrl+.) under **Choose Effects** in their categories, and under
**Effects by Pack**.

Packs shared on the [Chaos VI Workshop](https://github.com/Ghostdudes/Chaos-VI-Workshop) can be installed from
**Workshop** in the Chaos VI menu (Ctrl+.): it lists every pack with its effects, and installs, updates and removes them
in `mods\ChaosVI\effects\<pack id>\`. It only removes packs it installed itself.

## pack.json

A pack folder can hold a `pack.json` that says who made the pack and what it is:

```json
{
  "name": "Somebody's Pack",
  "author": "Somebody",
  "description": "One or two sentences on what the pack's effects do.",
  "version": "1.0.0",
  "link": "https://github.com/somebody/somebodys-pack"
}
```

Every key is optional. `name` is what menus show (without it the pack is named after its folder); the other keys show
on a row under the pack's header on **Effects by Pack**. A pack whose name another pack already uses gets its folder name
after it. The workshop needs all five; to share your pack there, see its README.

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

Give helpers names unlikely to clash with other packs' (a prefix such as `mypack_everyVehicle` is safest). Chaos VI's own
pack does this in `_teleports.lua` and `_crowd.lua`, with everything in one `ChaosVI` table.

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
                                   -- some names are shared with Chaos VI's own effects (see below)

    usable = function() return true end,   -- can it start right now? (optional)
    start = function() end,        -- when it starts
    tick = function(dt) end,       -- every frame while it lasts (short, long, meta); dt = seconds since last frame
    stop = function() end,         -- when it ends (short, long, meta)
}
```

An effect needs a `start` or a `tick`. "short" and "long" last as long as the menu's Short and Long Effect Time;
"meta" effects are Chaos VI's own meta effects and use Meta Effect Length.

**Sounds.** An effect's sound is the `.mp3`, `.ogg`, `.wav` or `.flac` file with the same name as its `.lua` file:
`everyone_hops.lua` plays `everyone_hops.ogg`. Chaos VI looks in the effect's own pack folder first, then in every other
pack folder, so a pack can be nothing but sounds (and a `pack.json`) that give other packs' effects their sounds. Chaos
VI's own effects work the same way: `launch_traffic.ogg` in any pack folder gives Launch Traffic a sound. Effects in one
`.lua` file share its sound. It plays when the effect starts, if the player has Activation Sounds on; each effect with a
sound also gets its own Sound switch under Choose Effects. Effects without one play the player's own activation sound,
if they've set one (`mods\ChaosVI\sounds\activate.mp3`). Only use sounds you have the right to share: your own, or
ones whose licence allows it, never sounds taken from games, films or music. Example Lua's Heal Me has one
(`heal_me.ogg`).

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


## Conflict names shared with Chaos VI

Any conflict name works between your own effects. These names are also the ones Chaos VI's own effects use, so an
effect with one of them never runs at the same time as the built-in effects that share it:

| Name | Never runs with |
|---|---|
| `player size` | Little Fella, Huge Player, Everyone Is Small, Everyone Is Huge |
| `game speed` | Slow Motion, Bullet Time, Superhot |
| `gravity` | Low Gravity, Zero Gravity |
| `weather` | Thunderstorm, Hurricane, Pea Soup, Sandstorm |
| `clock` | Time Lapse |
| `float` | Anti-Gravity Zone |
| `peds` | Everyone Hates You, Peds Riot, Everyone Flees, Dance Party |
| `player visibility` | Invisible |
| `god mode` | God Mode |
| `vehicle exit` | effects that take you out of or put you in a vehicle: Ejector Seat, Locked In, Remove Current Vehicle, Take a Piss... |
| `body swap` | Animal Planet, Suspect Is a Furry, Who Am I? |
| `camera` | First Person |
| `head` | Big Head Mode, Small Head Mode |
| `chaos speed` | 2x, 5x and 0.5x Chaos Speed |
| `effect duration` | 2x and 0.5x Effect Duration |
| `effect count` | Combo Time, Double Combo Time, No Chaos |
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
| `chaos.giveWeapon(ped, weapon)` | gives a weapon (hash or name) the way the game gives one, in their hands with full ammo; `true` or `false`. It waits for the game, so only in `start`, `stop` or `chaos.run` |
| `chaos.weapons()` | the game's weapon list: `{ {hash = ..., name = "..."}, ... }`. Ammo and other items are in it too; `WEAPON.IS_WEAPON_VALID(hash)` sorts them out |
| `chaos.wait(ms)` | pauses the function; the game keeps running |
| `chaos.run(function() ... end)` | runs a function on the side, so it can wait without holding anything up |
| `chaos.notify(text)` | a message on screen |
| `chaos.log(text)` | a line in ViceHook.log |
| `chaos.now()` | the time in seconds |
| `chaos.joaat(name)` | the game's 32-bit hash of a name |
| `chaos.modelKey(name)` | the game's 64-bit model key of a name |
| `chaos.mover()` | your vehicle if you're in one, else you |
| `chaos.pedsWide(radius, max)` | people further out than `nearbyPeds` reaches: yours plus the ones the people around you know of (defaults 100 m, 60) |
| `chaos.vehiclesWide(radius, max)` | the same for vehicles; not yours |
| `chaos.canScan()` | true if the nearby lists work in this game build (use it in `usable`) |
| `chaos.setWeather(name)` | weather now and kept, e.g. `"am_thunder_storm"`; `chaos.clearWeather()` gives the game its own back |
| `chaos.gravity(share)` | gravity at a share of normal (0-1) for you and the vehicles near you, with a safe landing; `chaos.gravity(1)` is normal again |
| `chaos.canScale()` | true if the game's ped scale can be used (this game build) |
| `chaos.setScale(ped, k)` | a ped's size, as Huge Player does (1 is normal); set it every frame in `tick`. `chaos.clearScale(ped)` puts it back |
| `chaos.probe(from, to, ignore)` | a line test against the world: `true` and where it hit, or `false`; `ignore` (optional) is an entity it passes through |
| `chaos.teleport(pos, options)` | takes you (and your vehicle) to `pos`, landed safely on the ground there; returns true if it started. It takes a second or more: `chaos.teleporting()` is true until it's done. Options: `heading` (radians), `name` (shown on screen), `mode`: `"ground"` (default; a `pos.z` is where you stood there, used if the ground found is more than 3 m off), `"hint"` (`pos.z` only tried first) or `"exact"` (put exactly at `pos`) |
| `chaos.canTeleport()` | true if a teleport can start now (none running, you're alive) |
| `chaos.groundZ(pos)` | the height of the ground under `pos` (asked from `pos`'s height), or nil |
| `chaos.groundOffset(e)` | how high over the ground an entity's middle sits: 1 m for a person, the model's own for a vehicle |
| `chaos.showAs(name)` | in `start`, before any wait: the effect list shows that effect's name instead of this one (how the fake teleports pretend) |
| `chaos.reveal(name)` | the line this effect shows in the effect list now shows that effect's name instead (the fakes: "Teleport to Dawson Dam" becomes "Fake Teleport") |
| `chaos.save(key, value)` | keeps a value for your pack between sessions (saving nil removes it); `chaos.load(key)` reads it back, as text, or nil |

The rest are the machinery behind Chaos VI's own effects, there for any pack to use. A `can...` helper says whether it
can happen now (use it in `usable`). The ones that run until you switch them off are switched off by Clean Up Chaos too.

| Helper | What it does |
|---|---|
| `chaos.throw(ped, velocity)` | knocks a person down and throws them as a ragdoll; on you, you land safely and get up after |
| `chaos.knockOut()`, `chaos.knockedOut()` | you fall over as a ragdoll; whether you're down |
| `chaos.godMode(on)` | nothing hurts you while on; with no argument, whether it's on (Pacifist asks before killing you) |
| `chaos.rain(kind)`, `chaos.stopRain(kind)` | things fall from the sky around you: `"vehicles"`, `"peds"` or `"animals"` |
| `chaos.changeBody(kind)`, `chaos.restoreBody(kind)`, `chaos.canChangeBody(kind)` | `"animal"` (you become one), `"fursuit"` (the fursuit head and +3 stars) or `"stranger"` (a stranger's look on Jason or Lucia) |
| `chaos.setHead("big" or "small")`, `chaos.setHead(nil)`, `chaos.canSetHead()` | your head's size; nil puts it back |
| `chaos.playerSize(k)`, `chaos.everyoneSize(k)`, `chaos.canResize()` | you (or everyone around you and you) at k times normal size, held while on; nil puts it back |
| `chaos.randomOutfit()`, `chaos.canRandomOutfit()` | a random outfit, never leaving you without top, legs or shoes |
| `chaos.takeAPiss()`, `chaos.peeing()` | you stop (out of a vehicle first) and take a leak; Lucia or an animal becomes a man for it |
| `chaos.swapVehicle()`, `chaos.swapVehicle("boomazoom")`, `chaos.canSwapVehicle(kind)` | your vehicle becomes a random one (or a Boomazoom), with you, your passengers and your speed; on foot you get one |
| `chaos.removeVehicle()`, `chaos.canRemoveVehicle()` | your vehicle vanishes and you fly on |
| `chaos.eject()` | out of your vehicle and straight up; you land safely |
| `chaos.lockIn(on)` | you can't get out of your vehicle while on |
| `chaos.detonate()`, `chaos.detonating()` | your vehicle beeps for 5 s, then blows up |
| `chaos.liftTraffic(on)`, `chaos.canLiftTraffic()` | vehicles around you get lifted suspension and off-road wheels while on |
| `chaos.upgradeVehicle()`, `chaos.upgradeTraffic(on)`, `chaos.canUpgrade()` | random parts on your vehicle, or on every vehicle around you while on |
| `chaos.invisibleWall()`, `chaos.canInvisibleWall()` | an invisible wall right in front of you |
| `chaos.fakeCrash()`, `chaos.canFakeCrash()` | the game freezes or stutters for a moment |
| `chaos.spawnHostiles("police" or "tanks")`, `chaos.canSpawnHostiles()` | cops next to you, or four tanks around you, all after you |
| `chaos.randomLoadout()`, `chaos.canRandomLoadout()` | your weapons swapped for a random set |
| `chaos.launchersForEveryone()`, `chaos.canGiveLaunchers()` | you and everyone around you get a grenade launcher |
| `chaos.firstPerson(on)`, `chaos.canFirstPerson()` | the camera held in first person while on |
| `chaos.kickflip()`, `chaos.canKickflip()` | you or your vehicle pop up and do a barrel roll |
| `chaos.setChaosSpeed(x)`, `chaos.setEffectLength(x)`, `chaos.setComboEffects(n)` | Chaos VI's timer runs x times as fast; new effects last x times as long; n more effects come each time (1 and 0 put them back) |
| `chaos.noChaos(on)`, `chaos.hideUi(on)` | every effect ends and nothing starts while on; the timer and list replaced by "What's Happening?" |
| `chaos.reinvoke()`, `chaos.hasHistory()` | the last three effects happen again |

`chaos.version` is 3 from Chaos VI 0.14.5, when these came in.

Entities have `e:valid()` (not "none") and `e:exists()` (still in the world). Entities compare with `==`.

Spawn positions default to 5 m in front of you, facing your way. Models are named as in Kerosene's lists, for
example `"bmx"`. Spawned things are removed by Clean Up Chaos.

**Saved values.** Each pack has its own store, in `mods\ChaosVI\packdata\<pack>.txt`: keys of up to 40 letters,
digits, spaces, `_`, `.` or `-`, values up to 1000 characters, 200 keys a pack. A pack can't name the file or reach
another pack's values. Use `tonumber` on a number you saved.

**Clean Up Chaos** stops every effect (each one's `stop` runs) and also puts gravity and the weather back, in case a
`stop` didn't get to it.

**Waiting.** `chaos.wait` and the spawn helpers only work in `start`, `stop` and `chaos.run`. They don't work in
`tick` or `usable`, which have to finish within the frame.

## What a pack can't do

Packs are safe to share and to run:

- no files, programs or internet: Lua's `io`, `os`, `package` and `debug` libraries aren't there, and `dofile` and
  `loadfile` are gone (the one file a pack writes is its own saved values, through `chaos.save`);
- a call that runs longer than a quarter of a second (an endless loop) is stopped with an error;
- all packs together can use up to 128 MB.

If an effect's script hits an error, that effect is switched off until the game restarts, and the error goes to
ViceHook.log with the file and line. The game and every other effect carry on.

## The example

`Example Lua` has eight commented effects, one per file, all starting switched off:

| Effect | Shows |
|---|---|
| Placeholder | a template to copy |
| Heal Me | calling game commands |
| Bouncy Vehicles | keeping state for each vehicle between frames, and noticing a hit (a touch plus a jolt) to throw it away from it |
| Explosion | blowing you (and your vehicle) up |
| Surprise BMX | spawning, and `usable` |
| Wobbly Size | the game's ped scale (`chaos.setScale`), and `conflict = "player size"` |
| Remember This Spot, Back To That Spot | keeping a value between sessions (`chaos.save`, `chaos.load`) |

Chaos VI's own effects, in `effects\Chaos VI\`, are examples too.
