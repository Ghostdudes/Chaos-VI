// The Example pack (C++): effects that need C++, because a Lua pack can't do them:
//   spots.cpp        Remember This Spot / Back To That Spot: a file the pack keeps, so a spot survives a restart
//   wobbly_size.cpp  Wobbly Size: calls one of the game's own routines (not a game command), checked and guarded
// Most effects are simpler in Lua (Pack SDK\Lua\README.md). Use C++ for things like these.
//
// Build: run build.bat in the pack's folder (mods\ChaosVI\effects\Example C++\), which builds ExamplePack.dll in place;
// or, from the Pack SDK, build_pack.bat Example and copy Example\ExamplePack.dll there. The folder name is the pack's name.
// Every effect starts switched off: give it a weight in Chaos VI's menu (Ctrl+.) > Effects by Pack > Example C++.
//
// One file per effect (or per pair that belong together) keeps a pack easy to manage; this file only registers them.
#include "example.h"

const ChaosApi* g_api = nullptr;

std::wstring packFolder() {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&packFolder), &self);
    wchar_t path[MAX_PATH] = L"";
    GetModuleFileNameW(self, path, MAX_PATH);
    std::wstring p = path;
    return p.substr(0, p.find_last_of(L"\\/") + 1);
}

// Chaos VI calls this once, when it's ready. Return the number of effects added (it's logged).
extern "C" __declspec(dllexport) int ChaosVI_RegisterPack(const ChaosApi* api) {
    g_api = api;
    return addSpotEffects(api) + addWobblyEffect(api);
}

BOOL APIENTRY DllMain(HMODULE, DWORD, LPVOID) { return TRUE; }  // do nothing here: Chaos VI calls the function above
