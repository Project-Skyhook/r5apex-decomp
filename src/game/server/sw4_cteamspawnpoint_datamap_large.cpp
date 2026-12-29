// Server CTeamSpawnPoint datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140E13D90
{
struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

static FORCEINLINE void* SaveOps(void* ops)
{
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141729CF0;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140E161E0();
extern "C" void Input_140E161F0();
extern "C" void CleanupMap_141287700();

struct Registration
{
    Registration() { atexit(CleanupMap_141287700); }
};
}
using namespace EntityFields_140E13D90;

// @decomp va=0x140e13d90 symbol=GetCTeamSpawnPointDataMap status=cleaned name=GetCTeamSpawnPointDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTeamSpawnPointDataMap(void* entity)
{
    static Registration registration;
    g_Map_141729CF0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlayerSpawn", 0xb10, 1, 22, "OnPlayerSpawn", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bStartOnlySpawn", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fRating", 0xb3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iDisabled", 0xb40, 1, 6, "StartDisabled", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_petTitanScore", 0xb44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastTeamUpdateTime", 0xb48, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastRecentlySpawnedPlayerIndex", 0xb4c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_teamData", 0xb50, 1, 0, nullptr, nullptr, nullptr, nullptr, 6144, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140E161E0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140E161F0 },
    };
    g_Map_141729CF0.count = 10;
    g_Map_141729CF0.fields = fields + 1;
    return &g_Map_141729CF0;
}
