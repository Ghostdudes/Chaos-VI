# Chaos VI

A chaos mod for **GTA VI**, in the spirit of GTA V's [Chaos Mod V](https://github.com/gta-chaos-mod/ChaosModV), with
Twitch and TikTok voting. It's a [ViceHook](#credits) plugin (`ChaosVI.asi`) and ships no game files.

Download the latest build from [Releases](https://github.com/Ghostdudes/Chaos-VI/releases).

![Chaos VI's splash screen when Chaos Mode starts](images/splash.jpg)

| | |
|---|---|
| ![The Chaos VI menu (Ctrl+.) with an effect running](images/menu.jpg) | ![The effect list (Ctrl+,) with search, sort and filters](images/effect-list.jpg) |
| ![Everyone Is Huge and Beyblade running together](images/everyone-is-huge.jpg) | ![Small Head Mode on top of a lighthouse](images/small-head-mode.jpg) |

## Features

- **120 built-in effects** in 9 categories (list below). Each is instant, short or long, and short and long times are set in the menu.
- **Meta effects** on their own timer: chaos speed, effect duration, Combo Time, No Chaos, What's Happening?
- **Voting:**
  - **Twitch:** Chaos VI reads your chat itself, with no login.
  - **TikTok:** through a small Python bridge.
  - **Modes:** Majority or Proportional (each option's share of the votes is its chance).
  - **Stream view:** an on-screen ballot, and an OBS browser-source overlay.
- **Your own mix:** a weight for every effect and every category, a searchable effect list to run any effect on demand,
  and Clean Up Chaos for when something gets you stuck.
- **Effect packs:** add your own effects in **Lua**: plain text, no compiler, safe to share. Each pack is a folder,
  Chaos VI's own effects included, and an example pack comes with it.
- **Workshop:** browse, install and update Lua packs other people shared, from the
  [Chaos VI Workshop](https://github.com/Ghostdudes/Chaos-VI-Workshop), right in the menu.
- **Activation sounds:** play a sound each time an effect starts. Drop your own in as
  `mods\ChaosVI\sounds\activate.mp3` (or `.ogg`, `.wav`, `.flac`). A sound named like an effect's `.lua` file is that
  effect's own sound, so packs can be just sounds for other packs' effects.
- **Settings:** the menu, remappable hotkeys, and start on game load.

## Install

You need GTA VI running with **[ViceHook](https://github.com/0x000NULL/vicehook) 0.14.0 or newer** (the `mods` folder your
loader reads `.asi` plugins from). If you don't want its ViceMenu, copy only `bin\ViceHook.dll` from its zip. The ViceHook
that Kerosene ships is an older fork: Chaos VI runs on it but tells you to update.

1. Download the latest zip from [Releases](https://github.com/Ghostdudes/Chaos-VI/releases) and open it.
2. Copy everything in its `mods` folder into your game's `mods` folder:
   - `ChaosVI.asi`
   - `ChaosVI\effects\Chaos VI\` (Chaos VI's own effects, as a Lua pack: keep it)
   - `ChaosVI\effects\Example Lua\` (an example pack, every effect starting switched off)
3. Start the game and load into story mode.

| Key | What it does |
|---|---|
| **Ctrl+L** | Chaos Mode on / off |
| **Ctrl+.** | the Chaos VI menu |
| **Ctrl+,** | the effect list: run any effect at will (type to search) |

Change any of them in the menu under **Chaos VI Settings > Hotkeys**: pick a row and press the new key (Backspace
clears it). Two more start with no key, for you to set there: **Pause Chaos** (running effects switch off and the timers
hold still; resuming switches them back on for the time they had left) and **Random Effect** (a random effect right now).

**Effect Hotkeys**, in the same place, gives any effect a key of its own: it opens the effect list, where Enter on an
effect and then a key sets it (Backspace instead of a key clears it).

## Voting

**Twitch:** in the menu > Voting, switch on Twitch Voting and type your channel name. Chat votes with `1`-`4`
(`5`-`8` the next round). Each viewer has one vote a round. With Viewers Can Change Their Vote on (the default),
their last vote counts.

**TikTok:**
1. Install [Python 3](https://www.python.org/downloads/). Tick "Add python.exe to PATH".
2. Run `TikTok Bridge\Start TikTok Bridge.bat` and leave it open. The first time, it installs the
   [TikTokLive](https://github.com/isaackogan/TikTokLive) library and asks which port to use (Enter for 9091).
3. In the menu > Voting, set **Overlay Port Number** to that same port, switch on TikTok Voting and type your TikTok username.

The bridge watches your LIVE as a guest, with no login. To connect, TikTokLive asks Euler Stream's signing service, which
sees the username you watch.

**OBS:**
- **The ballot:** add a Browser source at `http://127.0.0.1:9091` (520 x 400).
- **The timer and effect list:** these are drawn on ViceHook's overlay window, so capture that window (class
  `ViceHookOverlay`) above your game capture, or use a Display Capture.

## Effects

| Category | Effects |
|---|---|
| Player | Yeet, Sideways Yeet, Invisible, God Mode, Full Heal, 1HP, Wanted: +2 Stars, Animal Planet, Suspect Is a Furry, Who Am I?, First Person, Big Head Mode, Small Head Mode, Random Outfit, Little Fella, Huge Player, Take a Piss, Randomize Loadout, Ignite Player, Pacifist, No Sprint or Jump, Ragdoll, Never Wanted, Most Wanted, Drunk, Teleport Into Nearby Vehicle, Kickflip |
| Vehicles | Turbo Boost, Flat Tire, Flip Vehicle, Random Vehicle, Remove Current Vehicle, Running on Fumes, Boomazoom, Ejector Seat, Locked In, Detonate Current Vehicle, Vehicles Explode on Impact, Lifted Traffic, Random Upgrade Current Vehicle, Random Upgrade Traffic, Exploding Traffic, Launch Traffic, Vehicle Rain, Spawn Tanks, Traffic Magnet, Kill Engine, Repair All Vehicles, Pop Tires of Every Vehicle, 30 MPH Limit, Full Acceleration, Lock All Vehicles, Beyblade, Jumpy Traffic, Doors Fall Off, Musical Chairs |
| Peds | Everyone Hates You, Peds Riot, Ignite Peds, Spawn Police, Grenade Launchers For Everyone, Surprise Passengers, Peds Go Flying, Ped Rain, Animal Rain, Explosive Peds, Frozen Peds, Invisible Peds, Invincible Peds, Dance Party, Everyone Flees, Obliterate Nearby Peds, Everyone Out, Everyone Is Small, Everyone Is Huge |
| Props | Invisible Wall |
| Teleport | Leonida State Prison, Mile Zero Air Station, Wild Hog Point, Buckskin Swamp, Dawson Dam, Allied Crystal Stadium, Tortoise Head Power Station, the Lighthouse, the Quarry, Waypoint, Fake Teleport (up to Fake Fake Fake Fake), Teleporter Malfunction, Teleport a Few Meters |
| Time | Fake Crash, Slow Motion, Bullet Time, Time Lapse, Midnight, High Noon, Superhot |
| World | Shockwave, Anti-Gravity Zone, Earthquake, Meteor Shower, Explosion Ahead, Low Gravity, Zero Gravity |
| Weather | Thunderstorm, Hurricane, Pea Soup, Sandstorm |
| Meta | 2x / 5x / 0.5x Chaos Speed, 2x / 0.5x Effect Duration, Combo Time, Double Combo Time, No Chaos, What's Happening?, Re-Invoke Recent Effects |

## Making effects

Each pack is a folder in `mods\ChaosVI\effects\<Pack Name>\`, with a `pack.json` giving its name, author, description,
version and link (without one, the folder's name is the pack's name).

Packs are written in Lua: plain text files, no compiler. A Lua effect can use any game command (all of ViceHook's
natives) plus Chaos VI's helpers, and packs are sandboxed: no files, programs or internet, and a script error only
stops that effect's run, so they're safe to share. Start from [`PackSDK/Lua`](PackSDK/Lua).

Chaos VI's own effects are a Lua pack too, one file per effect, in
[`ChaosVI/effects/Chaos VI`](ChaosVI/effects/Chaos%20VI). They're the best examples there are. An effect can also
play its own sound: a sound file named like its `.lua` file (`boom.lua` plays `boom.ogg`), in its pack or any other.

A Lua effect is one small file:

```lua
chaos.effect{
    name = "Heal Me",
    category = "Player",
    type = "instant",          -- instant, short, long or meta
    start = function()
        local me = chaos.player()
        local full = ENTITY.GET_ENTITY_MAX_HEALTH(me, false)
        ENTITY.SET_ENTITY_HEALTH(me, full, nil, false, false)
        chaos.notify("Healed!")
    end,
}
```

**Reload Effects** on the Chaos VI menu loads every pack again without restarting the game.

To share a Lua pack, submit it to the [Chaos VI Workshop](https://github.com/Ghostdudes/Chaos-VI-Workshop) with a pull
request. Once it's in, everyone can install it from **Workshop** in the Chaos VI menu.

## Building from source

You need Visual Studio 2022 or newer with the **Desktop development with C++** workload.

```
ChaosVI\build.bat
```

This builds `ChaosVI\build\ChaosVI.asi`. The ViceHook SDK headers (`sdk/vicehook`), Lua 5.4.7 (`lua/`) and the sound libraries (`audio-lib/`) are in
the repository, so there's nothing else to fetch. The game also needs `ChaosVI\effects\Chaos VI\` copied to
`mods\ChaosVI\effects\Chaos VI\`, as in the release.

Effect code calls GTA VI's script natives through ViceHook. A few features, such as body size, head size and vehicle parts,
call game routines directly. Those are checked against the exact game build they were found on, and switch themselves off on any other.

## Credits

- **[Chaos Mod V](https://github.com/gta-chaos-mod/ChaosModV)** by pongo1231 and its contributors: the idea itself,
  many effect ideas, meta effects, proportional voting and the overlay message format. Chaos VI is a love letter to
  it. No Chaos Mod V code is used.
- **[Kerosene](https://github.com/ACDevkit/Kerosene)** by ACDevkit and the Kerosene contributors (MIT): where most of the
  hashes for everything from vehicles to weapons and clothing were. Thanks for organizing them and displaying the hashes
  in the menu.
- **Menyoo DX12** by joeplenty: the game's own ped scale routines, which Huge Player,
  Little Fella and the crowd size effects use. Only their addresses are used, as published in Menyoo's settings.
- **[ViceHook](https://github.com/0x000NULL/vicehook)** by Ethan Aldrich (MIT): the plugin loader, overlay and SDK Chaos VI is built on. Its native table comes
  from the GTA VI NativeDB of [ScriptHook VI](https://github.com/modpapi/scripthook-vi) (CC BY 4.0).
- **[Lua](https://www.lua.org)** 5.4.7 by Lua.org, PUC-Rio (MIT), for Lua effect packs.
- **[miniaudio](https://github.com/mackron/miniaudio)** by David Reid and **[stb_vorbis](https://github.com/nothings/stb)** by Sean Barrett (both public domain), for the activation sounds.
- **[TikTokLive](https://github.com/isaackogan/TikTokLive)** by Isaac Kogan, used by the TikTok bridge.

Full licence texts are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Chaos VI is by **[Ghostdudes](https://github.com/Ghostdudes)**. It's a fan project, not affiliated with Rockstar Games or Take-Two Interactive.
GTA VI is a trademark of Take-Two Interactive.

## Licence

[MIT](LICENSE).

## Support

If you'd like to support me: https://ko-fi.com/ghostdudes
