// Server AISenses datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140CA06D0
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

extern "C" void* GetSaveOps_140D10520();
extern "C" Map g_Map_14172AF40;
extern "C" Map g_Map_1417271B0;
extern "C" void CleanupMap_141280920();

extern "C" Map g_Map_14172ADC0;
struct Registration
{
    Registration() { atexit(CleanupMap_141280920); }
};
}
using namespace EntityFields_140CA06D0;

// @decomp va=0x140ca06d0 symbol=GetAISensesDataMap status=cleaned name=GetAISensesDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetAISensesDataMap(void* entity)
{
    static Registration registration;
    g_Map_1417271B0.parent = &g_Map_14172AF40;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_seenEnemiesCount", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_ClosestHighPriority", 0x14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_ClosestEnemyNPC", 0x18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lookDistOverride", 0x1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_LastLookDist", 0x20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_TimeLastLook", 0x24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_hearingSensitivity", 0x28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iAudibleList", 0x2c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_NextAudibleSound", 0x30, 1, 0, nullptr, nullptr, nullptr, nullptr, 1024, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_reactToSound", 0x430, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172ADC0, 40, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_sightProgress", 0x458, 1, 0, nullptr, nullptr, nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_SeenHighPriority", 0x478, 1, 2, nullptr, GetSaveOps_140D10520(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_SeenNPCs", 0x498, 1, 2, nullptr, GetSaveOps_140D10520(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_SeenMisc", 0x4b8, 1, 2, nullptr, GetSaveOps_140D10520(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_TeamSpotted", 0x4d8, 1, 2, nullptr, GetSaveOps_140D10520(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_SeenCorpseIndex", 0x4f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bGatheringSeenEntities", 0x4fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_currentSeenArray", 0x500, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_SeenArrays", 0x508, 1, 0, nullptr, nullptr, nullptr, nullptr, 24, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_TimeLastLookHighPriority", 0x520, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_TimeLastLookNPCs", 0x524, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_TimeLastLookMisc", 0x528, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_TimeLastLookCorpse", 0x52c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iSensingFlags", 0x530, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_mutex", 0x538, 1, 0, nullptr, nullptr, nullptr, nullptr, 40, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_1417271B0.count = 25;
    g_Map_1417271B0.fields = fields + 1;
    return &g_Map_1417271B0;
}
