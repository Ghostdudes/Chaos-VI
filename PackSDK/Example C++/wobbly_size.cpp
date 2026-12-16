// Wobbly Size: your size swings between 0.6x and 1.6x. It calls the game's own ped scale routines, the ones Menyoo
// DX12's Body Height / Scale and Chaos VI's Huge Player use; they aren't game commands, so a Lua pack can't reach them.
//
// Calling into the game safely:
//   * only on the game build the addresses come from (getGameVersion), and only if each routine's first bytes match;
//   * every call inside __try / __except, so a fault switches the effect off instead of crashing the game;
//   * no C++ objects with destructors in a function that has __try (MSVC's rule).
// Addresses are offsets from the game's base (getGameBase) for GTA VI 1.0.2.1 (PE timestamp 1794606036).
#include <string.h>
#include <math.h>
#include "example.h"

static const uint32_t kBuild = 1794606036u;
static const uint64_t kResolve = 0x0526E340;  // a script entity -> the ped in memory
static const uint64_t kComp = 0x4E726B0;      // the ped's scale component, from the ped's id (ped + 0x9C)
static const uint64_t kSet = 0x2968BA0;       // set the scale override: (component, scale, blend seconds)
static const uint64_t kClear = 0x2968D40;     // clear it: (component, blend seconds)
static const uint8_t kSigResolve[] = {0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8};
static const uint8_t kSigComp[] = {0x89, 0xc8, 0x25, 0x00, 0x00, 0x3e, 0x00, 0x3d, 0x00, 0x00, 0x06, 0x00, 0x75, 0x3a, 0x81, 0xe1};
static const uint8_t kSigSet[] = {0x56, 0x57, 0x48, 0x83, 0xec, 0x48, 0xc5, 0xf8, 0x29, 0x7c, 0x24, 0x30, 0xc5, 0xf8, 0x29, 0x74};
static const uint8_t kSigClear[] = {0x56, 0x48, 0x83, 0xec, 0x30, 0xc5, 0xf8, 0x29, 0x74, 0x24, 0x20, 0x8b, 0x41, 0x10, 0xa8, 0x01};

static uint64_t g_base = 0;
static int g_ready = 0;  // 0 not checked, 1 ready, -1 not usable this session

static bool readable(uint64_t p, size_t n) {
    MEMORY_BASIC_INFORMATION mi;
    if (!VirtualQuery(reinterpret_cast<void*>(p), &mi, sizeof mi) || mi.State != MEM_COMMIT) return false;
    if (mi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) return false;
    return p + n <= reinterpret_cast<uint64_t>(mi.BaseAddress) + mi.RegionSize;
}
static bool same(uint64_t rva, const uint8_t* sig, size_t n) {
    return readable(g_base + rva, n) && memcmp(reinterpret_cast<const void*>(g_base + rva), sig, n) == 0;
}
static bool ready() {
    if (g_ready == 0) {
        g_base = reinterpret_cast<uint64_t>(getGameBase());
        const bool ok = g_base && getGameVersion() == kBuild && same(kResolve, kSigResolve, sizeof kSigResolve) &&
                        same(kComp, kSigComp, sizeof kSigComp) && same(kSet, kSigSet, sizeof kSigSet) && same(kClear, kSigClear, sizeof kSigClear);
        g_ready = ok ? 1 : -1;
        g_api->log(ok ? "Wobbly Size: the game's scale routines found" : "Wobbly Size: not this game build: switched off");
    }
    return g_ready > 0;
}

// The calls themselves; each returns false on a fault.
static bool component(const Entity& e, uint64_t* comp) {
    alignas(16) uint64_t ref[2] = {e.a, e.b};
    __try {
        const uint64_t ped = reinterpret_cast<uint64_t (*)(const void*)>(g_base + kResolve)(ref);
        if (!ped) { *comp = 0; return true; }
        const uint32_t id = *reinterpret_cast<const volatile uint32_t*>(ped + 0x9C);
        *comp = reinterpret_cast<uint64_t (*)(uint32_t)>(g_base + kComp)(id);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
static bool setScale(uint64_t comp, float scale) {
    __try {
        reinterpret_cast<void (*)(uint64_t, float, float)>(g_base + kSet)(comp, scale, 0.f);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
static bool clearScale(uint64_t comp) {
    __try {
        reinterpret_cast<void (*)(uint64_t, float)>(g_base + kClear)(comp, 0.f);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
static void faulted() {
    g_ready = -1;
    g_api->log("Wobbly Size: a game routine faulted: switched off until the game restarts");
}

static double g_t = 0;
static void wobblyStart() { g_t = 0; }
static void wobblyTick(double dt) {
    if (g_ready < 0) return;
    g_t += dt;
    uint64_t comp = 0;
    if (!component(PLAYER::PLAYER_PED_ID(), &comp)) return faulted();
    if (!comp) return;  // no scale component this frame
    const float scale = 1.1f + 0.5f * float(sin(g_t * 2.5));  // 0.6 .. 1.6, about every 2.5 s
    if (!setScale(comp, scale)) faulted();
}
static void wobblyStop() {
    uint64_t comp = 0;
    if (g_ready > 0 && component(PLAYER::PLAYER_PED_ID(), &comp) && comp) clearScale(comp);  // your own size again
}
static int wobblyUsable() { return ready() ? 1 : 0; }

int addWobblyEffect(const ChaosApi* api) {
    ChaosEffect e = {};
    e.name = "Wobbly Size";
    e.category = "Player";
    e.length = CHAOS_SHORT;
    e.desc = "You keep growing and shrinking.";
    e.start = wobblyStart;
    e.tick = wobblyTick;
    e.stop = wobblyStop;
    e.usable = wobblyUsable;
    e.conflict = "player size";  // never with another pack effect of that conflict name
    e.startsOff = 1;
    return api->addEffect(&e);
}
