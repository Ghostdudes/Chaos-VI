// Shared by the Example pack's files: the API Chaos VI handed over, and a few helpers.
#pragma once
#include <windows.h>
#include <string>
#include "natives.h"        // ViceHook SDK: every game command, e.g. PLAYER::PLAYER_PED_ID()
#include "chaosvi_pack.h"   // the pack format

extern const ChaosApi* g_api;

// The folder this pack's DLL is in (mods\ChaosVI\effects\<Pack Name>\), for files the pack keeps.
std::wstring packFolder();

// Each effect file adds its effects; pack.cpp calls these. Returns how many were added.
int addSpotEffects(const ChaosApi* api);
int addWobblyEffect(const ChaosApi* api);
