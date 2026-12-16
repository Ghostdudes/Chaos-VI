#include "lua_natives.inc"

namespace luapk {
lua_State* L = nullptr;
struct LuaFx { int start = LUA_NOREF, tick = LUA_NOREF, stop = LUA_NOREF, usable = LUA_NOREF; int packN = -1; };
std::vector<LuaFx> g_fx;
std::string g_file;  // the file being loaded, for errors
ULONGLONG g_callStart = 0;
size_t g_mem = 0;
constexpr size_t kMemCap = 128u << 20;
constexpr ULONGLONG kCallMs = 250;

void* alloc(void*, void* ptr, size_t osize, size_t nsize) {
    if (nsize == 0) {
        if (ptr) g_mem -= osize;
        free(ptr);
        return nullptr;
    }
    const size_t old = ptr ? osize : 0;
    if (g_mem - old + nsize > kMemCap) return nullptr;  // Lua raises "not enough memory"
    void* p = realloc(ptr, nsize);
    if (p) g_mem = g_mem - old + nsize;
    return p;
}
void hook(lua_State* s, lua_Debug*) {
    if (g_callStart && GetTickCount64() - g_callStart > kCallMs) luaL_error(s, "took longer than %d ms (an endless loop?)", int(kCallMs));
}

// ---- entities and vectors ----
const char* const kEntityMeta = "ChaosEntity";
void pushEntity(lua_State* s, const Entity& e) {
    auto* p = static_cast<Entity*>(lua_newuserdatauv(s, sizeof(Entity), 0));
    *p = e;
    luaL_setmetatable(s, kEntityMeta);
}
Entity toEntity(lua_State* s, int i) {
    if (lua_isnoneornil(s, i) || (lua_isboolean(s, i) && !lua_toboolean(s, i))) return Entity{};
    if (lua_isinteger(s, i) && lua_tointeger(s, i) == 0) return Entity{};
    return *static_cast<Entity*>(luaL_checkudata(s, i, kEntityMeta));
}
int entEq(lua_State* s) { return lua_pushboolean(s, toEntity(s, 1) == toEntity(s, 2)), 1; }
int entStr(lua_State* s) {
    const Entity e = toEntity(s, 1);
    lua_pushfstring(s, "Entity(%p,%p)", reinterpret_cast<void*>(e.a), reinterpret_cast<void*>(e.b));
    return 1;
}
int entValid(lua_State* s) { return lua_pushboolean(s, toEntity(s, 1).valid()), 1; }
int entExists(lua_State* s) { return lua_pushboolean(s, exists(toEntity(s, 1))), 1; }
float field(lua_State* s, int i, const char* name, int n) {
    lua_getfield(s, i, name);
    if (lua_isnil(s, -1)) {
        lua_pop(s, 1);
        lua_rawgeti(s, i, n);
    }
    const float v = float(lua_tonumber(s, -1));
    lua_pop(s, 1);
    return v;
}
Vector3 toVec(lua_State* s, int i) {
    if (lua_isnoneornil(s, i)) return Vector3{};
    luaL_checktype(s, i, LUA_TTABLE);
    const int at = lua_absindex(s, i);
    return vec(field(s, at, "x", 1), field(s, at, "y", 2), field(s, at, "z", 3));
}
void pushVec(lua_State* s, const Vector3& v) {
    lua_createtable(s, 0, 3);
    lua_pushnumber(s, v.x);
    lua_setfield(s, -2, "x");
    lua_pushnumber(s, v.y);
    lua_setfield(s, -2, "y");
    lua_pushnumber(s, v.z);
    lua_setfield(s, -2, "z");
}

// ---- game commands ----
uint64_t* guardedNative(uint64_t id, const uint64_t* cells, int n) {
    __try {
        nativeInit(id);
        for (int k = 0; k < n; ++k) nativePush64(cells[k]);
        return nativeCall();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}
int callNative(lua_State* s) {
    const LuaNative& n = kLuaNatives[size_t(lua_tointeger(s, lua_upvalueindex(1)))];
    uint64_t cells[64] = {};
    int nc = 0;
    for (int j = 0; n.args[j] && nc < 62; ++j) {
        const int i = j + 1;
        switch (n.args[j]) {
        case 'e': {
            const Entity e = toEntity(s, i);
            cells[nc++] = e.a;
            cells[nc++] = e.b;
            break;
        }
        case 'v': {
            const Vector3 v = toVec(s, i);
            memcpy(&cells[nc], &v, 16);
            nc += 2;
            break;
        }
        case 'f': {
            const float f = float(luaL_optnumber(s, i, 0));
            memcpy(&cells[nc++], &f, 4);
            break;
        }
        case 'b': cells[nc++] = lua_isboolean(s, i) ? (lua_toboolean(s, i) ? 1 : 0) : (luaL_optinteger(s, i, 0) != 0 ? 1 : 0); break;
        case 'i': {
            const int v = int(luaL_optinteger(s, i, 0));
            memcpy(&cells[nc++], &v, 4);
            break;
        }
        case 'h':
            cells[nc++] = lua_type(s, i) == LUA_TSTRING ? joaat(lua_tostring(s, i)) : uint32_t(luaL_optinteger(s, i, 0));
            break;
        default:  // 'a': a raw cell
            cells[nc++] = lua_isboolean(s, i) ? (lua_toboolean(s, i) ? 1 : 0) : uint64_t(luaL_optinteger(s, i, 0));
            break;
        }
    }
    const uint64_t* r = guardedNative(n.id, cells, nc);
    if (!r) return luaL_error(s, "%s.%s faulted inside the game", n.ns, n.name);
    switch (n.ret) {
    case '0': return 0;
    case 'b': lua_pushboolean(s, (r[0] & 0xFF) != 0); return 1;
    case 'i': lua_pushinteger(s, int32_t(uint32_t(r[0]))); return 1;
    case 'h': lua_pushinteger(s, uint32_t(r[0])); return 1;
    case 'f': {
        float f;
        memcpy(&f, r, 4);
        lua_pushnumber(s, f);
        return 1;
    }
    case 'e': {
        Entity e;
        memcpy(&e, r, 16);
        pushEntity(s, e);
        return 1;
    }
    case 'v': {
        Vector3 v;
        memcpy(&v, r, 16);
        pushVec(s, v);
        return 1;
    }
    default: lua_pushinteger(s, lua_Integer(r[0])); return 1;
    }
}
std::unordered_map<std::string, int> g_native;  // "NS.NAME" -> row
int nsIndex(lua_State* s) {  // __index of a namespace table: the command, made once and kept
    const char* ns = lua_tostring(s, lua_upvalueindex(1));
    const char* name = luaL_checkstring(s, 2);
    const auto it = g_native.find(std::string(ns) + "." + name);
    if (it == g_native.end()) return luaL_error(s, "there's no game command %s.%s", ns, name);
    lua_pushinteger(s, it->second);
    lua_pushcclosure(s, callNative, 1);
    lua_pushvalue(s, 2);
    lua_pushvalue(s, -2);
    lua_rawset(s, 1);
    return 1;
}

// ---- spawning: made on the worker fiber; the coroutine that asked waits for it ----
struct SpawnReq { int kind = 0; uint64_t key = 0; Vector3 pos{}; float heading = 0.f; bool done = false; Entity out; std::string why, what; };
void KEROSENE_CALL spawnJob(void* p) {
    SpawnReq* r = static_cast<SpawnReq*>(p);
    vh::invoke<void>(kRequestModel, r->key, FALSE);
    for (int waited = 0; waited < 8000 && !bool8(vh::invoke<uint64_t>(kHasModelLoaded, r->key)); waited += 50) {
        WAIT(50);
        vh::invoke<void>(kRequestModel, r->key, FALSE);
    }
    if (!bool8(vh::invoke<uint64_t>(kHasModelLoaded, r->key))) {
        r->why = "the model didn't load";
    } else {
        bool ok = false;
        if (r->kind == 0) {
            Vehicle v;
            ok = spawnVehicle(r->key, r->pos, r->heading, &v) && v.valid();
            r->out = v;
        } else if (r->kind == 1) {
            Ped q;
            ok = spawnPed(r->key, r->pos, r->heading, &q) && q.valid();
            r->out = q;
        } else {
            Object o;
            ok = spawnObject(r->key, r->pos, &o) && o.valid();
            r->out = o;
        }
        if (ok && exists(r->out)) {
            ENTITY::SET_ENTITY_VISIBLE(r->out, TRUE);  // the async create leaves it hidden
            g_leftovers.push_back(r->out);               // Clean Up Chaos takes it away
        } else {
            r->out = Entity{};
            r->why = "the game didn't make it";
        }
        vh::invoke<void>(kModelNoLongerNeeded, r->key);
    }
    if (!r->out.valid()) {
        char m[200];
        snprintf(m, sizeof m, "chaos: lua: spawning %s: %s", r->what.c_str(), r->why.c_str());
        logLine(m);
    }
    r->done = true;
}

// ---- coroutines ----
struct Co { int ref; lua_State* th; double at; SpawnReq* req; int fx; bool dead; };
std::vector<Co> g_cos;
std::vector<SpawnReq*> g_orphans;  // asked for by a coroutine that's gone: freed once made
void fault(int fx, const char* where, const char* msg);
void finish(Co& c) {
    luaL_unref(L, LUA_REGISTRYINDEX, c.ref);
    c.dead = true;
}
// Runs (or goes on running) a coroutine; returns false when it's over.
bool resume(Co& c, int nargs, const char* where) {
    int nres = 0;
    g_callStart = GetTickCount64();
    const int st = lua_resume(c.th, L, nargs, &nres);
    g_callStart = 0;
    if (st == LUA_YIELD) {
        c.req = nullptr;
        c.at = g_now;
        if (nres >= 1 && lua_islightuserdata(c.th, -nres)) c.req = static_cast<SpawnReq*>(lua_touserdata(c.th, -nres));
        else if (nres >= 1) c.at = g_now + std::max(0.0, lua_tonumber(c.th, -nres)) / 1000.0;
        lua_pop(c.th, nres);
        return true;
    }
    if (st != LUA_OK) fault(c.fx, where, lua_tostring(c.th, -1));
    else lua_pop(c.th, nres);
    finish(c);
    return false;
}
void startCo(int funcRef, int fx, const char* where, int nargs = 0, double arg = 0) {
    lua_State* th = lua_newthread(L);
    const int ref = luaL_ref(L, LUA_REGISTRYINDEX);
    lua_rawgeti(th, LUA_REGISTRYINDEX, funcRef);
    if (nargs) lua_pushnumber(th, arg);
    Co c{ref, th, 0, nullptr, fx, false};
    if (resume(c, nargs, where)) g_cos.push_back(c);
}
void tick() {
    if (!L) return;
    const size_t n = g_cos.size();
    for (size_t k = 0; k < n; ++k) {
        Co c = g_cos[k];
        if (c.dead) continue;
        int nargs = 0;
        if (c.req) {
            if (!c.req->done && g_now - c.at < 60.0) continue;
            if (!c.req->done) {  // 60 s and the game never made it (other jobs, like the fursuit, go first): nil
                logLine(("chaos: lua: spawning " + c.req->what + ": still waiting after 60 s; going on without it").c_str());
                g_orphans.push_back(c.req);
                c.req = nullptr;
                lua_pushnil(c.th);
                resume(c, 1, "a spawn");
                g_cos[k] = c;
                continue;
            }
            if (c.req->out.valid()) pushEntity(c.th, c.req->out);
            else lua_pushnil(c.th);
            nargs = 1;
            delete c.req;
            c.req = nullptr;
        } else if (g_now < c.at) {
            continue;
        }
        resume(c, nargs, "a wait");
        g_cos[k] = c;
    }
    g_cos.erase(std::remove_if(g_cos.begin(), g_cos.end(), [](const Co& c) { return c.dead; }), g_cos.end());
    for (size_t k = 0; k < g_orphans.size();)
        if (g_orphans[k]->done) {
            delete g_orphans[k];
            g_orphans.erase(g_orphans.begin() + long(k));
        } else {
            ++k;
        }
}
void stopAllCos() {  // Clean Up Chaos
    for (Co& c : g_cos) {
        if (c.req) g_orphans.push_back(c.req);
        if (!c.dead) finish(c);
    }
    g_cos.clear();
}

// ---- the chaos table ----
int cWait(lua_State* s) {
    if (!lua_isyieldable(s)) return luaL_error(s, "chaos.wait only works in start, stop or chaos.run (not tick or usable)");
    lua_pushnumber(s, luaL_optnumber(s, 1, 0));
    return lua_yield(s, 1);
}
int cRun(lua_State* s) {
    luaL_checktype(s, 1, LUA_TFUNCTION);
    lua_pushvalue(s, 1);
    const int ref = luaL_ref(s, LUA_REGISTRYINDEX);
    startCo(ref, -1, "chaos.run");
    luaL_unref(s, LUA_REGISTRYINDEX, ref);
    return 0;
}
int spawnKind(lua_State* s, int kind) {
    if (!lua_isyieldable(s)) return luaL_error(s, "spawning only works in start, stop or chaos.run (it waits for the game)");
    auto* r = new SpawnReq;
    r->kind = kind;
    if (lua_type(s, 1) == LUA_TSTRING) {  // v0.12.1: a vehicle by its name or title in Kerosene's list first ("bmx", "BMX")
        const char* name = lua_tostring(s, 1);
        r->what = name;
        r->key = 0;
        if (kind == 0)
            for (const CarModel& c : kCars)
                if (_stricmp(c.name, name) == 0 || _stricmp(c.title, name) == 0) { r->key = c.key; break; }
        if (!r->key) r->key = modelKey(name);
    } else {
        r->key = uint64_t(luaL_checkinteger(s, 1));
        char k[24];
        snprintf(k, sizeof k, "%016llX", (unsigned long long)r->key);
        r->what = k;
    }
    r->pos = lua_isnoneornil(s, 2) ? ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(self(), vec(0.f, 5.f, 0.f)) : toVec(s, 2);
    r->heading = float(luaL_optnumber(s, 3, ENTITY::GET_ENTITY_HEADING(self())));
    if (!postJob(spawnJob, r)) {
        delete r;
        lua_pushnil(s);
        return 1;
    }
    lua_pushlightuserdata(s, r);
    return lua_yield(s, 1);
}
int cSpawnVehicle(lua_State* s) { return spawnKind(s, 0); }
int cSpawnPed(lua_State* s) { return spawnKind(s, 1); }
int cSpawnObject(lua_State* s) { return spawnKind(s, 2); }
int cPlayer(lua_State* s) { return pushEntity(s, self()), 1; }
int cVehicle(lua_State* s) {
    if (inVehicle()) pushEntity(s, myVehicle());
    else lua_pushnil(s);
    return 1;
}
int cCoords(lua_State* s) { return pushVec(s, coords(lua_isnoneornil(s, 1) ? Entity(self()) : toEntity(s, 1))), 1; }
int cVec(lua_State* s) {
    return pushVec(s, vec(float(luaL_optnumber(s, 1, 0)), float(luaL_optnumber(s, 2, 0)), float(luaL_optnumber(s, 3, 0)))), 1;
}
int pushList(lua_State* s, const std::vector<Entity>& v) {
    lua_createtable(s, int(v.size()), 0);
    for (size_t k = 0; k < v.size(); ++k) {
        pushEntity(s, v[k]);
        lua_rawseti(s, -2, lua_Integer(k + 1));
    }
    return 1;
}
int cNearbyPeds(lua_State* s) {
    const std::vector<Ped> v = nearbyPeds(float(luaL_optnumber(s, 1, 50)), int(luaL_optinteger(s, 2, 30)));
    return pushList(s, std::vector<Entity>(v.begin(), v.end()));
}
int cNearbyVehicles(lua_State* s) {
    const std::vector<Vehicle> v = nearbyVehicles(float(luaL_optnumber(s, 1, 50)), int(luaL_optinteger(s, 2, 30)));
    return pushList(s, std::vector<Entity>(v.begin(), v.end()));
}
int cNotify(lua_State* s) { return notify(luaL_tolstring(s, 1, nullptr)), 0; }
int cLog(lua_State* s) {
    const std::string line = "lua " + g_file + ": " + luaL_tolstring(s, 1, nullptr);
    logLine(line.c_str());
    return 0;
}
int cJoaat(lua_State* s) { return lua_pushinteger(s, joaat(luaL_checkstring(s, 1))), 1; }
int cModelKey(lua_State* s) { return lua_pushinteger(s, lua_Integer(modelKey(luaL_checkstring(s, 1)))), 1; }
int cNow(lua_State* s) { return lua_pushnumber(s, g_now), 1; }
int cPush(lua_State* s) {
    push(toEntity(s, 1), float(luaL_optnumber(s, 2, 0)), float(luaL_optnumber(s, 3, 0)), float(luaL_optnumber(s, 4, 0)));
    return 0;
}
int cEffect(lua_State* s);

// ---- loading ----
std::string g_pack;
const char* optStr(lua_State* s, int t, const char* k, const char* dflt) {
    lua_getfield(s, t, k);
    const char* v = lua_isstring(s, -1) ? lua_tostring(s, -1) : dflt;
    const std::string copy = v ? v : "";
    lua_pop(s, 1);
    return v ? keep(copy) : nullptr;
}
int optRef(lua_State* s, int t, const char* k) {
    lua_getfield(s, t, k);
    if (lua_isnil(s, -1)) {
        lua_pop(s, 1);
        return LUA_NOREF;
    }
    luaL_checktype(s, -1, LUA_TFUNCTION);
    return luaL_ref(s, LUA_REGISTRYINDEX);
}
void dummyStart() {}
void dummyTick(double) {}
int cEffect(lua_State* s) {
    luaL_checktype(s, 1, LUA_TTABLE);
    ChaosEffect d{};
    d.name = optStr(s, 1, "name", nullptr);
    d.category = optStr(s, 1, "category", nullptr);
    d.desc = optStr(s, 1, "desc", nullptr);
    d.conflict = optStr(s, 1, "conflict", nullptr);
    const char* type = optStr(s, 1, "type", "instant");
    const std::string t = type ? type : "";
    d.length = t == "instant" ? CHAOS_INSTANT : t == "short" ? CHAOS_SHORT : t == "long" ? CHAOS_LONG : t == "meta" ? CHAOS_META : -1;
    if (d.length < 0) return luaL_error(s, "effect %s: type must be \"instant\", \"short\", \"long\" or \"meta\"", d.name ? d.name : "?");
    lua_getfield(s, 1, "weight");
    d.weight = int(lua_tointeger(s, -1));
    lua_pop(s, 1);
    lua_getfield(s, 1, "startsOff");
    d.startsOff = lua_toboolean(s, -1);
    lua_pop(s, 1);
    LuaFx fx;
    fx.start = optRef(s, 1, "start");
    fx.tick = optRef(s, 1, "tick");
    fx.stop = optRef(s, 1, "stop");
    fx.usable = optRef(s, 1, "usable");
    d.start = fx.start != LUA_NOREF ? dummyStart : nullptr;
    d.tick = fx.tick != LUA_NOREF ? dummyTick : nullptr;
    const int before = int(g_packFx.size());
    if (!packAdd(&d)) {  // refused: packAdd said why in the log
        for (int r : {fx.start, fx.tick, fx.stop, fx.usable}) luaL_unref(s, LUA_REGISTRYINDEX, r);
        lua_pushboolean(s, 0);
        return 1;
    }
    fx.packN = before;
    g_packFx[size_t(before)].lua = int(g_fx.size());
    g_fx.push_back(fx);
    lua_pushboolean(s, 1);
    return 1;
}
void fault(int fx, const char* where, const char* msg) {
    char m[600];
    snprintf(m, sizeof m, "chaos: lua: %s", msg ? msg : "(no message)");
    logLine(m);
    if (fx >= 0 && fx < int(g_fx.size())) packFault(g_fx[size_t(fx)].packN, where);
}
bool pcallRef(int ref, int fx, const char* where, int nargs, double arg, bool* result) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    if (nargs) lua_pushnumber(L, arg);
    g_callStart = GetTickCount64();
    const int st = lua_pcall(L, nargs, result ? 1 : 0, 0);
    g_callStart = 0;
    if (st != LUA_OK) {
        fault(fx, where, lua_tostring(L, -1));
        lua_pop(L, 1);
        return false;
    }
    if (result) {
        *result = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
    }
    return true;
}

void open() {
    L = lua_newstate(alloc, nullptr);
    if (!L) return;
    static const luaL_Reg libs[] = {{LUA_GNAME, luaopen_base}, {LUA_TABLIBNAME, luaopen_table}, {LUA_STRLIBNAME, luaopen_string},
                                    {LUA_MATHLIBNAME, luaopen_math}, {LUA_UTF8LIBNAME, luaopen_utf8}, {LUA_COLIBNAME, luaopen_coroutine}};
    for (const luaL_Reg& l : libs) {
        luaL_requiref(L, l.name, l.func, 1);
        lua_pop(L, 1);
    }
    for (const char* gone : {"dofile", "loadfile", "collectgarbage"}) {  // no files; the collector is Chaos VI's
        lua_pushnil(L);
        lua_setglobal(L, gone);
    }
    lua_sethook(L, hook, LUA_MASKCOUNT, 100000);
    luaL_newmetatable(L, kEntityMeta);
    static const luaL_Reg em[] = {{"__eq", entEq}, {"__tostring", entStr}, {nullptr, nullptr}};
    luaL_setfuncs(L, em, 0);
    lua_createtable(L, 0, 2);
    lua_pushcfunction(L, entValid);
    lua_setfield(L, -2, "valid");
    lua_pushcfunction(L, entExists);
    lua_setfield(L, -2, "exists");
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);
    // every namespace as a global table that finds its commands by name
    std::string last;
    for (size_t k = 0; k < sizeof kLuaNatives / sizeof *kLuaNatives; ++k) {
        const LuaNative& n = kLuaNatives[k];
        g_native[std::string(n.ns) + "." + n.name] = int(k);
        if (last == n.ns) continue;
        last = n.ns;
        lua_newtable(L);
        lua_createtable(L, 0, 1);
        lua_pushstring(L, n.ns);
        lua_pushcclosure(L, nsIndex, 1);
        lua_setfield(L, -2, "__index");
        lua_setmetatable(L, -2);
        lua_setglobal(L, n.ns);
    }
    static const luaL_Reg api[] = {{"effect", cEffect}, {"wait", cWait}, {"run", cRun}, {"player", cPlayer}, {"vehicle", cVehicle},
                                   {"coords", cCoords}, {"vec", cVec}, {"nearbyPeds", cNearbyPeds}, {"nearbyVehicles", cNearbyVehicles},
                                   {"notify", cNotify}, {"log", cLog}, {"joaat", cJoaat}, {"modelKey", cModelKey}, {"now", cNow},
                                   {"push", cPush}, {"spawnVehicle", cSpawnVehicle}, {"spawnPed", cSpawnPed},
                                   {"spawnObject", cSpawnObject}, {nullptr, nullptr}};
    luaL_newlib(L, api);
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "version");
    lua_setglobal(L, "chaos");
    lua_atpanic(L, [](lua_State* s) -> int {
        char m[400];
        snprintf(m, sizeof m, "chaos: lua: unprotected error: %s", lua_tostring(s, -1));
        logLine(m);
        return 0;
    });
    // math.random seeded from the clock
    lua_getglobal(L, "math");
    lua_getfield(L, -1, "randomseed");
    lua_pushinteger(L, lua_Integer(GetTickCount64()));
    lua_pcall(L, 1, 0, 0);
    lua_pop(L, 1);
}

// Every .lua file in every pack folder, in name order.
// v0.12.6 (Reload Effects): nothing of Lua's still running or waiting (a coroutine, a spawn on the worker).
bool idle() { return g_cos.empty() && g_orphans.empty(); }
void unload() {
    if (L) lua_close(L);
    L = nullptr;
    g_fx.clear();
    g_cos.clear();
}
void load() {
    const std::wstring root = menu::pluginDir() + L"ChaosVI\\effects\\";
    WIN32_FIND_DATAW dir;
    HANDLE hd = FindFirstFileW((root + L"*").c_str(), &dir);
    if (hd == INVALID_HANDLE_VALUE) return;
    int files = 0;
    const int before = kCount;
    std::vector<std::wstring> folders;  // v0.12.2: pack folders in name order too, so a pack's _shared.lua comes first
    do
        if ((dir.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && dir.cFileName[0] != L'.') folders.push_back(dir.cFileName);
    while (FindNextFileW(hd, &dir));
    FindClose(hd);
    std::sort(folders.begin(), folders.end(), [](const std::wstring& x, const std::wstring& y) { return _wcsicmp(x.c_str(), y.c_str()) < 0; });
    for (const std::wstring& folderName : folders) {
        const std::wstring folder = root + folderName + L"\\";
        char packName[MAX_PATH];
        WideCharToMultiByte(CP_UTF8, 0, folderName.c_str(), -1, packName, MAX_PATH, nullptr, nullptr);
        std::vector<std::wstring> names;
        WIN32_FIND_DATAW f;
        HANDLE hf = FindFirstFileW((folder + L"*.lua").c_str(), &f);
        if (hf == INVALID_HANDLE_VALUE) continue;
        do names.push_back(f.cFileName);
        while (FindNextFileW(hf, &f));
        FindClose(hf);
        std::sort(names.begin(), names.end(), [](const std::wstring& x, const std::wstring& y) { return _wcsicmp(x.c_str(), y.c_str()) < 0; });
        for (const std::wstring& w : names) {
            if (!L) open();
            if (!L) {
                logLine("chaos: lua: couldn't start Lua; Lua packs are off");
                return;
            }
            char file[MAX_PATH], m[600];
            WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, file, MAX_PATH, nullptr, nullptr);
            FILE* fp = _wfopen((folder + w).c_str(), L"rb");
            if (!fp) continue;
            std::string src;
            char buf[8192];
            for (size_t got; (got = fread(buf, 1, sizeof buf, fp)) > 0 && src.size() < (4u << 20);) src.append(buf, got);
            fclose(fp);
            g_pack = packName;
            g_loadingPack = packName;
            g_file = std::string(packName) + "/" + file;
            const int had = kCount;
            const std::string chunk = "@" + g_file;
            if (luaL_loadbufferx(L, src.data(), src.size(), chunk.c_str(), "t") != LUA_OK) {
                snprintf(m, sizeof m, "chaos: lua: %s", lua_tostring(L, -1));
                logLine(m);
                lua_pop(L, 1);
                continue;
            }
            g_callStart = GetTickCount64();
            const int st = lua_pcall(L, 0, 0, 0);
            g_callStart = 0;
            if (st != LUA_OK) {
                snprintf(m, sizeof m, "chaos: lua: %s (%d effects added before that)", lua_tostring(L, -1), kCount - had);
                logLine(m);
                lua_pop(L, 1);
            } else {
                snprintf(m, sizeof m, "chaos: lua pack %s: %s added %d effect%s", packName, file, kCount - had, kCount - had == 1 ? "" : "s");
                logLine(m);
            }
            ++files;
        }
    }
    g_loadingPack.clear();
    g_file = "(running)";
    if (files) {
        char m[160];
        snprintf(m, sizeof m, "chaos: lua: %d effects from %d file%s (Lua 5.4.7)", kCount - before, files, files == 1 ? "" : "s");
        logLine(m);
    }
}
}  // namespace luapk

// Called by the pack thunks for an effect that came from Lua.
void luaStart(int n) {
    const luapk::LuaFx& f = luapk::g_fx[size_t(g_packFx[size_t(n)].lua)];
    if (f.start != LUA_NOREF) luapk::startCo(f.start, g_packFx[size_t(n)].lua, "start");
}
void luaTick(int n, double dt) {
    const luapk::LuaFx& f = luapk::g_fx[size_t(g_packFx[size_t(n)].lua)];
    if (f.tick != LUA_NOREF) luapk::pcallRef(f.tick, g_packFx[size_t(n)].lua, "tick", 1, dt, nullptr);
}
void luaStop(int n) {
    const luapk::LuaFx& f = luapk::g_fx[size_t(g_packFx[size_t(n)].lua)];
    if (f.stop != LUA_NOREF) luapk::startCo(f.stop, g_packFx[size_t(n)].lua, "stop");
}
int luaUsable(int n) {
    const luapk::LuaFx& f = luapk::g_fx[size_t(g_packFx[size_t(n)].lua)];
    if (f.usable == LUA_NOREF) return 1;
    bool ok = false;
    return luapk::pcallRef(f.usable, g_packFx[size_t(n)].lua, "usable", 0, 0, &ok) ? (ok ? 1 : 0) : -1;
}
