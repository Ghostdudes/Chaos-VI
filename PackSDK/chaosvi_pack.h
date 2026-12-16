// Chaos VI effect packs (Chaos VI 0.11.1 and later)
// ==================================================
// A pack is a DLL that adds effects to Chaos VI. Chaos VI loads every DLL it finds in
//     mods\ChaosVI\effects\<Pack Name>\*.dll
// (the folder's name is the pack's name) and calls its ChaosVI_RegisterPack, which adds effects with api->addEffect.
// Each effect then shows in the Chaos VI menu under Choose Effects, in its category, with a weight, and Chaos Mode and
// the votes pick it like a built-in one.
//
// An effect is: a name, a category (the menu group: "Peds", "Vehicles", "Teleport"... a new one gets its own header),
// a length (instant, short, long or meta) and what it does:
//   start   when it begins (instant effects: all they do);
//   tick    every frame while a timed effect runs (dt: seconds since the last frame); may be null;
//   stop    when a timed effect's time runs out, or it's stopped (Stop All Effects, Clean Up Chaos); may be null;
//   usable  whether it can start right now (null: always), e.g. "the player is in a vehicle".
// Short and long effects last as long as the Short / Long Effect Time settings say; meta effects use Meta Effect
// Length and run on the meta timer (Meta effects never show in votes).
//
// Rules for the code:
//   * start, tick, stop and usable run on Chaos VI's UI fiber, every frame: they must return quickly and must never
//     WAIT (scriptWait). Anything that waits (loading a model, a delay) goes in a job: api->runJob(fn, user) runs
//     fn(user) on Chaos VI's worker fiber, where WAIT is fine.
//   * Natives come from the ViceHook SDK (vicehook\inc\natives.h); link vicehook's ViceHook.lib (build_pack.bat).
//   * A pack that faults in one of its functions has that effect switched off for the session (ViceHook.log says so);
//     the game goes on.
//   * DllMain should do nothing: Chaos VI calls ChaosVI_RegisterPack when it's ready.
//
// See the Example folder (pack.cpp registers; one file per effect) and README.md. Most effects are simpler as Lua
// packs: Lua\README.md.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define CHAOSVI_PACK_VERSION 1

enum ChaosLength {
    CHAOS_INSTANT = 0,  // happens once
    CHAOS_SHORT = 1,    // lasts Short Effect Time (30 s by default)
    CHAOS_LONG = 2,     // lasts Long Effect Time (90 s by default)
    CHAOS_META = 3      // changes the chaos itself; on the meta timer, never in votes
};

typedef struct ChaosEffect {
    const char* name;      // unique across all packs, e.g. "Everyone Dances"
    const char* category;  // menu group, e.g. "Peds"; an existing one adds to it
    int length;            // a ChaosLength
    const char* desc;      // one line for the menu; may be null
    void (*start)(void);
    void (*tick)(double dt);   // timed effects; may be null
    void (*stop)(void);        // timed effects; may be null
    int (*usable)(void);       // nonzero: can start now; may be null (always)
    const char* conflict;      // effects with the same conflict name never run at once; may be null
    int weight;                // how often it comes up, 1-10 (0: 5, the default); the player can change it
    int startsOff;             // nonzero: off (weight 0) until the player turns it on in the menu
} ChaosEffect;

typedef struct ChaosApi {
    int version;  // CHAOSVI_PACK_VERSION of the Chaos VI that loaded the pack
    // Adds an effect; 1 on success, 0 if refused (no name or category, a name taken, no start or tick). Copies what it
    // needs: the strings must stay valid while the pack is loaded (string literals are fine).
    int (*addEffect)(const ChaosEffect* effect);
    void (*notify)(const char* text);  // a message on screen
    void (*log)(const char* text);     // a line in ViceHook.log, marked with the pack's name
    int (*runJob)(void (*fn)(void* user), void* user);  // fn(user) on the worker fiber (may WAIT); 1 if queued
    double (*now)(void);               // seconds since Chaos VI started (game time, paused with the game)
} ChaosApi;

// The one function a pack exports. Return the number of effects added (or anything: it's logged).
__declspec(dllexport) int ChaosVI_RegisterPack(const ChaosApi* api);
typedef int (*ChaosRegisterFn)(const ChaosApi* api);

#ifdef __cplusplus
}
#endif
