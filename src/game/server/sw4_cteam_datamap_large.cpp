// Server CTeam datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140E12830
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

extern "C" byte g_SpawnTable_141543148[];
extern "C" byte g_PlayerTable_141539E30[];
struct VectorOps
{
    explicit VectorOps(void* table) { (void)__readeflags(); methods = table; }
    void* methods;
};

static FORCEINLINE void* SpawnOps()
{
    (void)__readeflags();
    static VectorOps ops(g_SpawnTable_141543148);
    return &ops;
}

static FORCEINLINE void* PlayerOps()
{
    (void)__readeflags();
    static VectorOps ops(g_PlayerTable_141539E30);
    return &ops;
}

extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A8E0;
extern "C" byte g_SaveOps_16A3364C0[];
extern "C" byte g_SaveOps_16A338B60[];
extern "C" void CleanupMap_141287570();

struct Registration
{
    Registration() { atexit(CleanupMap_141287570); }
};
}
using namespace EntityFields_140E12830;

// @decomp va=0x140e12830 symbol=GetCTeamDataMap status=cleaned name=GetCTeamDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTeamDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172A8E0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_aSpawnPoints", 0xb10, 1, 2, nullptr, SpawnOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_aPlayers", 0xb30, 1, 2, nullptr, PlayerOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_matchmakingParamsAsInt", 0xb50, 5, 2, nullptr, nullptr, nullptr, nullptr, 20, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_szTeamname", 0xb64, 256, 2, nullptr, nullptr, nullptr, nullptr, 256, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_score", 0xc64, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_score2", 0xc68, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_kills", 0xc6c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_deaths", 0xc70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iRoundsWon", 0xc74, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_reservedPlayerCount", 0xc78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_connectingPlayerCount", 0xc7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_loadingPlayerCount", 0xc80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iDeaths", 0xc84, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_mu", 0xc88, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iLastSpawn", 0xc8c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_playersAdded", 0xc90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_playersRemoved", 0xc94, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 29, "m_statPlayerCounts", 0xc98, 50, 2, nullptr, nullptr, nullptr, nullptr, 400, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 29, "m_statSnapshotCount", 0xe28, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iTeamTeamNum", 0xe30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172A8E0.count = 20;
    g_Map_14172A8E0.fields = fields + 1;
    return &g_Map_14172A8E0;
}
