// Remember This Spot / Back To That Spot: the pack writes your position to spots.txt beside its DLL, and reads it back,
// even after the game restarts. Lua packs can't touch files; C++ packs can.
#include <stdio.h>
#include "example.h"

static std::wstring spotsFile() { return packFolder() + L"spots.txt"; }

// The last line of spots.txt: "x y z heading".
static bool lastSpot(float* x, float* y, float* z, float* h) {
    FILE* f = _wfopen(spotsFile().c_str(), L"r");
    if (!f) return false;
    char line[128];
    bool got = false;
    while (fgets(line, sizeof line, f))
        if (sscanf(line, "%f %f %f %f", x, y, z, h) == 4) got = true;
    fclose(f);
    return got;
}

static void rememberStart() {
    const Ped me = PLAYER::PLAYER_PED_ID();
    const Vector3 p = ENTITY::GET_ENTITY_COORDS(me, FALSE);
    const float h = ENTITY::GET_ENTITY_HEADING(me);
    FILE* f = _wfopen(spotsFile().c_str(), L"a");
    if (!f) {
        g_api->notify("Couldn't write spots.txt");
        return;
    }
    fprintf(f, "%.2f %.2f %.2f %.1f\n", p.x, p.y, p.z, h);
    fclose(f);
    g_api->notify("Spot remembered");
    char m[96];
    sprintf(m, "spot saved: %.1f %.1f %.1f", p.x, p.y, p.z);
    g_api->log(m);
}

static void backStart() {
    float x, y, z, h;
    if (!lastSpot(&x, &y, &z, &h)) return;
    const Ped me = PLAYER::PLAYER_PED_ID();
    const Vehicle car = PED::GET_VEHICLE_PED_IS_USING(me, FALSE);
    const Entity who = PED::IS_PED_IN_ANY_VEHICLE(me, FALSE, FALSE, FALSE) ? car : me;  // your vehicle comes along
    ENTITY::SET_ENTITY_COORDS(who, Vector3{x, y, z, 0.f}, FALSE, FALSE, FALSE, FALSE, -1.0f);
    ENTITY::SET_ENTITY_HEADING(who, h);
    g_api->notify("Back to that spot");
}
static int backUsable() {  // only once a spot has been remembered
    float x, y, z, h;
    return lastSpot(&x, &y, &z, &h) ? 1 : 0;
}

int addSpotEffects(const ChaosApi* api) {
    int added = 0;

    ChaosEffect remember = {};
    remember.name = "Remember This Spot";
    remember.category = "Teleport";          // an existing category adds to it
    remember.length = CHAOS_INSTANT;
    remember.desc = "Saves where you are to a file, for Back To That Spot.";
    remember.start = rememberStart;
    remember.startsOff = 1;
    added += api->addEffect(&remember);

    ChaosEffect back = {};
    back.name = "Back To That Spot";
    back.category = "Teleport";
    back.length = CHAOS_INSTANT;
    back.desc = "Takes you back to the last remembered spot, even from a past session.";
    back.start = backStart;
    back.usable = backUsable;
    back.startsOff = 1;
    added += api->addEffect(&back);

    return added;
}
