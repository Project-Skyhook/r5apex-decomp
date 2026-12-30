// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_registration.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>
#include <cstring>
#include <new>

// --- Merged from sw1_ai_senses_map_large.cpp ---
namespace src_u0 {
// Server AISenses datamap field registration.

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
} // namespace src_u0

// --- Merged from sw1_ai_settings_map_large.cpp ---
namespace src_u1 {
// Server AISettings datamap field registration.

namespace AISettingsFields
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

extern "C" Map g_Map_1417279D0;
extern "C" byte g_SaveOps_14238EA68[];

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    Names(const char*);
    ~Names();
};
}
using namespace AISettingsFields;

// @decomp va=0x140c98580 symbol=GetAISettingsDataMap status=cleaned name=GetAISettingsDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetAISettingsDataMap(void* entity)
{
    static Names names("AISettings");
    g_Map_1417279D0.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "name", 0x0, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "noModel", 0x50, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "collideWithPlayer", 0x51, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "defaultModelNameStr", 0x52, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "defaultModelNameIMCStr", 0xa2, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "defaultModelNameMILStr", 0xf2, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "defaultModelName", 0x148, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "headshotFX", 0x150, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "gibModel", 0x1a0, 400, 2, nullptr, nullptr, nullptr, nullptr, 400, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "gibModelSoftened", 0x330, 400, 2, nullptr, nullptr, nullptr, nullptr, 400, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "gibAttachment", 0x4c0, 400, 2, nullptr, nullptr, nullptr, nullptr, 400, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "gibAttachmentIdx", 0x650, 5, 2, nullptr, nullptr, nullptr, nullptr, 20, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "gibFX", 0x664, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "gibSound", 0x6b4, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "gibSpeed", 0x704, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "gibAngularSpeed", 0x708, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "gibMaxDist", 0x70c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "defaultWeapon", 0x710, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "grenadeWeaponName", 0x760, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimingPrecisionMin", 0x7b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimingPrecisionMax", 0x7b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimingPrecisionIncreaseRate", 0x7b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimingPrecisionDecreaseRate", 0x7bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "baseClassStr", 0x7c0, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "baseClass", 0x810, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "title", 0x818, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "titleIMC", 0x868, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "titleMIL", 0x8b8, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "behaviorSelectorStr", 0x908, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "behaviorSelector", 0x958, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "locationScoringCriteriaStr", 0x95c, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "locationScoringCriteria", 0x9ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "hullTypeStr", 0x9b0, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "hulltype", 0xa00, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "useSequenceBounds", 0xa04, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "orientToGround", 0xa05, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "ragdollOnTraverseDeath", 0xa06, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "showHolsteredWeapons", 0xa07, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "mechanical", 0xa08, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "nonCombatAI", 0xa09, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "health", 0xa0c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "FOVVertOffset", 0xa10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "cosFOVVertOffset", 0xa14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "sinFOVVertOffset", 0xa18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "lookDistDefault", 0xa1c, 3, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "FOVDist", 0xa28, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "FOV", 0xa30, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "cosFOV", 0xa60, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "noticeForgetPreTime", 0xa90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "noticeForgetPostTime", 0xa94, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "noticeDistNear", 0xa98, 3, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "noticeDistFar", 0xaa4, 3, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "noticeTimeNear", 0xab0, 3, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "noticeTimeFar", 0xabc, 3, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "noticeTimePeripheral", 0xac8, 3, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "moveYawSpeed", 0xad4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimAngularSpeed", 0xad8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeDamageMin", 0xadc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeDamageMax", 0xae0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeDamageMinHeavyArmor", 0xae4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeDamageMaxHeavyArmor", 0xae8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeDamageRadius", 0xaec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeDamageForce", 0xaf0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeDamageUpwardBias", 0xaf4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeDamageMin", 0xaf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeDamageMax", 0xafc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeDamageMinHeavyArmor", 0xb00, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeDamageMaxHeavyArmor", 0xb04, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeDamageRadius", 0xb08, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeDamageForce", 0xb0c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeDamageHeight", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "meleeChargeDamageFlagsStr", 0xb14, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "meleeDamageFlagsStr", 0xb64, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "meleeChargeDamageFlags", 0xbb4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "meleeDamageFlags", 0xbb8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeHighOffset", 0xbbc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeRangeMaxVerticalOffset", 0xbc0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeRange", 0xbc4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeRange", 0xbc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeSprintDist", 0xbcc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "meleeOmnidirectional", 0xbd0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "meleeRequiresStrictFacing", 0xbd1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "meleeChargeRequiresStrictFacing", 0xbd2, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "meleeChargeOnlyPlayers", 0xbd3, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeInterval", 0xbd4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeChargeInterval", 0xbd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "syncedMeleeEngageDist", 0xbdc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "syncedMeleePressToInitiateDist", 0xbe0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "specialRangeAttackMinDist", 0xbe4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "specialRangeAttackMaxDist", 0xbe8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimassist_bounds_override", 0xbec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "aimassist_use_short_inner_bounds", 0xbf0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "aimassist_adspull_centerAttachmentName", 0xbf1, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimassist_adspull_centerRadius", 0xc44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "aimassist_adspull_headshotAttachmentName", 0xc48, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimassist_adspull_headshotRadius", 0xc98, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "aimassist_adspull_noPitchUp", 0xc9c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "ui_targetinfo", 0xc9d, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "meleeEnemyArmorTypeStr", 0xced, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "meleeChargeEnemyArmorTypeStr", 0xd3d, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "meleeEnemyArmorType", 0xd90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "meleeChargeEnemyArmorType", 0xd94, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "meleeMaxCombo", 0xd98, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "meleeCameraShakeDuration", 0xd9c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "footstepSprintSpeedThreshold", 0xda0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "meleeImpactEffectTable", 0xda4, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "landingImpactTable", 0xdf4, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "footstepImpactTable", 0xe44, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "dodgeImpactTable", 0xe94, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "meleeImpactEffectTableIdx", 0xee4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "landingImpactEffectTableIdx", 0xee8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "footstepImpactEffectTableIdx", 0xeec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "dodgeImpactEffectTableIdx", 0xef0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "aiClassStr", 0xef4, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "bodyTypeStr", 0xf44, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "armorTypeStr", 0xf94, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "smartAmmoLockTypeStr", 0xfe4, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "footstepType", 0x1034, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "traverseAnimTypeStr", 0x1084, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "difficultTraverseFlags", 0x10d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "traverseAnimType", 0x10d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "aiClass", 0x10dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "bodyType", 0x10e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "armorType", 0x10e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "smartAmmoLockType", 0x10e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "smartAmmoLockAttachmentName", 0x10ec, 1120, 2, nullptr, nullptr, nullptr, nullptr, 1120, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "smartAmmoLockFromTitansOnly", 0x154c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "closestToCameraSound", 0x154d, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "pathMaxDetourBase", 0x15a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "pathMaxDetourMultiplier", 0x15a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "minStartMoveDist", 0x15a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxArrivalDist", 0x15ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "minForceWalkDist", 0x15b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "minForceWalkDistVsHeavyArmor", 0x15b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "goalTolerance", 0x15b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "waypointTolerance", 0x15bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "strictPointTolerance", 0x15c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "yawChangeSound", 0x15c4, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "yawChangeSoundAngle", 0x1614, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "flyingStoppingTime", 0x1618, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "tiltLookaheadTime", 0x161c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "yawLookaheadTime", 0x1620, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "randomHoverAmount", 0x1624, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "moveLoopingSound", 0x1628, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxPitch", 0x1678, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxRoll", 0x167c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxFlyingSpeedNonCombat", 0x1680, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxFlyingSpeed", 0x1684, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxFlyingAccel", 0x1688, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "summonDrone", 0x168c, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "meleeChargeSet", 0x16dc, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "leechAnimSet", 0x172c, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "leechAnimTag", 0x177c, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "leechDataKnifeTag", 0x17cc, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "onLeechFuncName", 0x181c, 80, 2, nullptr, nullptr, nullptr, nullptr, 80, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "onLeechFunc", 0x1870, 1, 2, nullptr, SaveOps(g_SaveOps_14238EA68), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "fallDeathHeight", 0x1878, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "hoverHeight", 0x187c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "attackRunHeight", 0x1880, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "attackRunDist", 0x1884, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyStrictToleranceAngle", 0x1888, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyStrictToleranceAngle_cos", 0x188c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyStrictToleranceAngle_cosHalf", 0x1890, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyToleranceAngle", 0x1894, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyToleranceAngle_cos", 0x1898, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyToleranceAngle_cosHalf", 0x189c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyAnticipateMovementDeltaTime", 0x18a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyWhileMovingDist", 0x18a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "faceEnemyWhileMovingDuration", 0x18a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "enemyAimAtMeWidth", 0x18ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "enemyAimAtMeWidthHeavyArmor", 0x18b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "tauntInterval", 0x18b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "returnToIdleTime", 0x18b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "missileAwarenessCos", 0x18bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "lockOnDodgeHealthThreshold", 0x18c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "strafeDodgeDamage", 0x18c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "painOnHeavyDamageThreshold", 0x18c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "painOnRepeatDamageThreshold", 0x18cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "repeatDamageTimeInterval", 0x18d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "breakOutOfPainDamageThreshold", 0x18d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "lightPainMinInterval", 0x18d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "heavyPainMinInterval", 0x18dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "painOnSurpriseHit", 0x18e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "painWhileRunning", 0x18e1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "meleeable", 0x18e2, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "titanStompable", 0x18e3, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "shootableByFriendlyPlayer", 0x18e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "reactChanceDefault", 0x18e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "reactBulletChanceDefault", 0x18ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "reactFriendlyChanceDefault", 0x18f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "reactInterval", 0x18f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "reactSurprised_unseenDuration", 0x18f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "reactSurprised_maxRadius", 0x18fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "reactSurprised_distDelta", 0x1900, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "reactSurprised_angleDelta", 0x1904, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "reactSurprised_angleDeltaCos", 0x1908, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "suppressLSP_duration", 0x190c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "reactionTime", 0x1910, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "waitBetweenWeaponBurst", 0x1914, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "resetBurstOnStopShootOverlay", 0x1915, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "restrictAimGunToValidSequences", 0x1916, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowFlee", 0x1917, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowCower", 0x1918, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowSignals", 0x1919, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowPatrol", 0x191a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowInvestigate", 0x191b, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowUseCover", 0x191c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowCrouchCombat", 0x191d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "shootingCoverVantageOnly", 0x191e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "canCloak", 0x191f, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "decloakOnShoot", 0x1920, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "braceWhenDangerousAreaDisplacementFails", 0x1921, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "canBeAlertedByEnemiesOutsideOfMaxDist", 0x1922, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "onlyAttackableByTitans", 0x1923, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxEnemyDist", 0x1924, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxEnemyDistHeavyArmor", 0x1928, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxEnemyDistForAttacker", 0x192c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxEnemyDistHeavyArmorForAttacker", 0x1930, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "discardAbsentEnemyDuration", 0x1934, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "shootingCoverFightRadius", 0x1938, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "patrolRangeMin", 0x193c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "patrolRangeMax", 0x1940, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "traverseCostFactor", 0x1944, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "takeCoverFromEnemyRadius", 0x1948, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "runawayPathFromEnemyDist", 0x194c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "minGoalRadius", 0x1950, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "moveDeflectionRadiusScalar", 0x1954, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "moveDeflectionSmallObstacleRadius", 0x1958, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "moveDeflectionLookAheadTime", 0x195c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "crouchCombatDistInner", 0x1960, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "crouchCombatDistOuter", 0x1964, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "leechMaxDist", 0x1968, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "chaseOnlyReachable", 0x196c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chaseTryRunningDodgeWhenAimedAtMinDist", 0x1970, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chaseStopDist", 0x1974, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chaseStopDistHeavyArmor", 0x1978, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chaseStopVerticalDist", 0x197c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "circleStrafeDist", 0x1980, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "circleStrafeAngleIncrement", 0x1984, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "rodeoMaxDist", 0x1988, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "numRodeoSlots", 0x198c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "flyingDodgeDist", 0x1990, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "dodgePeriod", 0x1994, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "dodgeForwardThreshold", 0x1998, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "dodgeBackwardThreshold", 0x199c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "minConsecutiveDodgeTime", 0x19a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "maxDodgePerPeriod", 0x19a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "blockPeriod", 0x19a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "maxBlockPerPeriod", 0x19ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "longJumpCheckMinInterval", 0x19b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "longJumpCheckMaxInterval", 0x19b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "longJumpMinDist", 0x19b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "longJumpMaxDist", 0x19bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "longJumpHeight", 0x19c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "evasiveCombatShieldPct", 0x19c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "evasiveCombatHealthSegmentPct", 0x19c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "evasiveCombatTotalHealthDiffPct", 0x19cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "evasiveCombatHealthChangeRateDiff", 0x19d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aggressiveCombatHealthSegmentPct", 0x19d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aggressiveCombatTotalHealthDiffPct", 0x19d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aggresiveCombatHealthChangeRateDiff", 0x19dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "animDataInitialized", 0x19e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "refAttachment", 0x19e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "headAttachment", 0x19e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "chestAttachment", 0x19ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "numSmartAmmoLockAttachments", 0x19f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "smartAmmoLockAttachments", 0x19f4, 14, 2, nullptr, nullptr, nullptr, nullptr, 56, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "numBarrels", 0x1a2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "propGunAttachment", 0x1a30, 4, 2, nullptr, nullptr, nullptr, nullptr, 16, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimConeCos", 0x1a40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimConeCloseCos", 0x1a44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "turnAnims", 0x1a48, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "useSlopeMoveAnims", 0x1a49, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "wallhopAnims", 0x1a4a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "runDodgeAnims", 0x1a4b, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "casualAnims", 0x1a4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "crouchAnims", 0x1a4d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "walkAnims", 0x1a4e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "flyAnims", 0x1a4f, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "combatAimAnim", 0x1a50, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "nonCombatTurnAnims", 0x1a51, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "nonCombatTurnAnimsOnlyForIdle", 0x1a52, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "turn45Anims", 0x1a53, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "gestureShootAnim", 0x1a54, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "gestureFlinchAnims", 0x1a55, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "gestureThreatAnim", 0x1a56, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "reloadDodgeAnims", 0x1a57, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "moveShootAnims", 0x1a58, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "strafeTransitionAnims", 0x1a59, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "meleeChargeResultAnims", 0x1a5a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "meleeHighAnims", 0x1a5b, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "knockbackFlinchAnims", 0x1a5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "evasiveShootAnim", 0x1a5d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowWalkAnims", 0x1a5e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowCrouchAnims", 0x1a5f, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "allowTurn45Anims", 0x1a60, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "shouldConsiderFacingDir", 0x1a61, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "eyeOffsetOverride_enabled", 0x1a62, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "eyeOffsetOverride", 0x1a64, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "eyeOffsetStand", 0x1a70, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "eyeOffsetCrouch", 0x1a7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "wallhopLeftOffset", 0x1a88, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "wallhopRightOffset", 0x1a94, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "weaponOffsetStand", 0x1aa0, 4, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "weaponOffsetCrouch", 0x1ad0, 4, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "strafeDist", 0x1b00, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "strafeDistFar", 0x1b04, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "dodgeForwardDist", 0x1b08, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "dodgeBackwardDist", 0x1b0c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "exitBackpedalDist", 0x1b10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxSpeed", 0x1b14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "runSpeed", 0x1b18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "sharedEnergyTotal", 0x1b1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "sharedEnergyRegenDelay", 0x1b20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "sharedEnergyRegenRate", 0x1b24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimAngleForward", 0x1b28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimAngleForward_cos", 0x1b2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aimAngleBackward", 0x1b30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aiEnemy_immediateThreatDist", 0x1b34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "aiEnemy_usePriorityDist", 0x1b38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "aiEnemy_priority", 0x1b3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "ai_passThroughThickness", 0x1b40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "titan_footstep_damage", 0x1b44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "titan_footstep_damage_height_check_ratio", 0x1b48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "titan_footstep_damage_interval", 0x1b4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "titan_footstep_damage_dist_interval", 0x1b50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "titan_footstep_damage_min_speed", 0x1b54, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chancetohit_spread_ontarget", 0x1b58, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chasecamDistanceMax", 0x1b5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chasecamMaxOrbitDepth", 0x1b60, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chasecamMaxPitchUp", 0x1b64, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chasecamOffsetUp", 0x1b68, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chasecamOffsetRight", 0x1b6c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chasecamOffsetForward", 0x1b70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "chasecamFoV", 0x1b74, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "magneticRange", 0x1b78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "sound", 0x1b7c, 480, 2, nullptr, nullptr, nullptr, nullptr, 480, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "fx", 0x1d5c, 160, 2, nullptr, nullptr, nullptr, nullptr, 160, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "fxParam", 0x1dfc, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "maxTurretYaw", 0x1e04, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_pKV", 0x1e08, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_1417279D0.count = 341;
    g_Map_1417279D0.fields = fields + 1;
    return &g_Map_1417279D0;
}
} // namespace src_u1

// --- Merged from sw1_ai_squad_map_large.cpp ---
namespace src_u2 {
// Server AISquad datamap field registration.

namespace EntityFields_140CA3810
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

extern "C" byte g_OpsTable_14150FB18[];
struct EnemyInfoOps
{
    void* methods;
    EnemyInfoOps() { _ReadWriteBarrier(); methods = g_OpsTable_14150FB18; }
};
static FORCEINLINE void* GetEnemyInfoOps()
{
    static EnemyInfoOps ops;
    return &ops;
}

extern "C" Map g_Map_141727730;
extern "C" void CleanupMap_1412809E0();

extern "C" Map g_Map_141727580;
struct Registration
{
    Registration() { atexit(CleanupMap_1412809E0); }
};
}
using namespace EntityFields_140CA3810;

// @decomp va=0x140ca3810 symbol=GetAISquadDataMap status=cleaned name=GetAISquadDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetAISquadDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727730.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pNextSquad", 0x0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_Name", 0x8, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_SquadMembers", 0x10, 1, 0, nullptr, nullptr, nullptr, nullptr, 72, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_membersSorted", 0x58, 1, 0, nullptr, nullptr, nullptr, nullptr, 72, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_memberSortPos", 0xa0, 1, 0, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_memberSortTime", 0xac, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_useShortestPathThresholdSqr", 0xb0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_useShortestPathPercent", 0xb4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flSquadSoundWaitTime", 0xb8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSquadSoundPriority", 0xbc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSquadInflictor", 0xc0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_squadEnemy", 0xc4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_squadEnemyUpdateTime", 0xc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_squadEnemySeeTime", 0xcc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_investigatePos", 0xd0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_centroid", 0xdc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_centroidTime", 0xe8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_attackPathAssignPos", 0xec, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_attackPathAssignCluster", 0xf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextThinkTime", 0xfc, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_slotTimers", 0x100, 2, 2, nullptr, nullptr, nullptr, &g_Map_141727580, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_squadHealthInteruptThreshold", 0x110, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_squadModifierFlags", 0x114, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_mutex", 0x118, 1, 0, nullptr, nullptr, nullptr, nullptr, 40, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pLastFoundEnemyInfo", 0x140, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_EnemyInfos", 0x148, 1, 2, nullptr, GetEnemyInfoOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flEnemyInfoCleanupTime", 0x168, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_squadMemberDeathTime", 0x16c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_squadPathData", 0x170, 1, 0, nullptr, nullptr, nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_squadMode", 0x180, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727730.count = 30;
    g_Map_141727730.fields = fields + 1;
    return &g_Map_141727730;
}
} // namespace src_u2

// --- Merged from sw1_cscriptmover_map_large.cpp ---
namespace src_u3 {
// Server CScriptMover datamap field registration.

namespace EntityFields_140C1C320
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    extern bool s_MotionOpsReady_16A31D900;
    extern int s_MotionOpsIndex_142392EB8;
    extern int s_MotionOpsIndex_142392EC8;
    extern int s_MotionOpsIndex_142392ED8;
    if (!s_MotionOpsReady_16A31D900)
    {
        s_MotionOpsReady_16A31D900 = true;
        s_MotionOpsIndex_142392EB8 = 0;
        s_MotionOpsIndex_142392EC8 = 1;
        s_MotionOpsIndex_142392ED8 = 2;
    }
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_14172AE40;
extern "C" Map g_Map_1417266D0;
extern "C" byte g_SaveOps_142392ED0[];
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140C21110();
extern "C" void Input_140C214D0();
}
using namespace EntityFields_140C1C320;

// @decomp va=0x140c1c320 symbol=GetScriptMoverDataMap status=cleaned name=GetScriptMoverDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetScriptMoverDataMap(char* storage)
{
    static Names names = { "CScriptMover", 12, nullptr, 0, 0, 0 };
    g_Map_1417266D0.parent = &g_Map_14172AE40;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IMotionEvent", 0x13b0, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pMotionController", 0x13b8, 1, 2, nullptr, SaveOps(g_SaveOps_142392ED0), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_moveModePhysics", 0x13c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_desiredPositionMovingGround", 0x13c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_desiredPosition", 0x13c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_maxSpeed", 0x13d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_desiredVelocity", 0x13d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_noiseScale", 0x13e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_noiseSpeedScale", 0x13e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_accelScale", 0x13ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_desiredYaw", 0x13f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_yawRate", 0x13f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isYawOverrideOn", 0x13f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_minimalHeightMode", 0x13f9, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_moved", 0x13fa, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_disabledForNPCPaths", 0x13fb, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_toggleNPCPathsOnMove", 0x13fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_allowNPCGroundEnt", 0x13fd, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_minimalHeight", 0x1400, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_maxCorrectionDistance", 0x1404, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_rollTorque", 0x1408, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_leftForce", 0x140c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_noiseMod", 0x1410, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_currentVelocity", 0x141c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_currentBanking", 0x1428, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 24, "m_initialTransform", 0x1440, 1, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 16, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 24, "m_toInitialTransform", 0x1470, 1, 0, nullptr, nullptr, nullptr, nullptr, 48, 0, 16, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_transformTime", 0x14a0, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_removeFromLagCompensationTimer", 0x14a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_breakZiplines", 0x14a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnCollided", 0x14b0, 1, 22, "OnCollided", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_clientsideOnly", 0x14d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_moveModeNonPhysics", 0x14dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_moveModeIsLocal", 0x14e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_moveToStartPos", 0x14e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_moveToEndPos", 0x14f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_moveToTimeStart", 0x14fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_moveToTimeEnd", 0x1500, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_moveToTimeEaseIn", 0x1504, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_moveToTimeEaseOut", 0x1508, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_moveVelocity", 0x150c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_moveGravity", 0x1518, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_trainStartTime", 0x1524, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_trainStopTime", 0x1528, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainStartDistance", 0x152c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_trainCurrentNode", 0x1530, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_trainStopNode", 0x1534, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainInitialSpeed", 0x1538, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainGoalSpeed", 0x153c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainAcceleration", 0x1540, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_trainLastNode", 0x1544, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainLastDistance", 0x1548, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainLastSpeed", 0x154c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_trainFollowMover", 0x1550, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainFollowDistance", 0x1554, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_trainBreadcrumb", 0x1558, 8, 2, nullptr, nullptr, nullptr, nullptr, 32, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_trainBreadcrumbBegin", 0x1578, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_trainBreadcrumbCount", 0x157c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainAutoRollStrength", 0x1580, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainAutoRollLookAheadDistance", 0x1584, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trainAutoRollMax", 0x1588, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_rotateModeNonPhysics", 0x158c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_rotateModeIsLocal", 0x1590, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_RotateToAnglesStart", 0x1594, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_RotateToAnglesEnd", 0x15a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_rotateToTimeStart", 0x15ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_rotateToTimeEnd", 0x15b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_rotateToTimeEaseIn", 0x15b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_rotateToTimeEaseOut", 0x15b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_rotateAxis", 0x15bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_rotateSpeed", 0x15c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_spawnAsPhysicsMover", 0x15cc, 1, 6, "SpawnAsPhysicsMover", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_moveToWorldLocalParent", 0x15d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_moveToWorldLocalParentAttachment", 0x15d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "ScriptMoverThink"), 0, 1, 32, nullptr, nullptr, Input_140C21110 },
        { 0, names.Get(storage, "ThinkDisableLagCompensation"), 0, 1, 32, nullptr, nullptr, Input_140C214D0 },
    };
    g_Map_1417266D0.count = 76;
    g_Map_1417266D0.fields = fields + 1;
    return &g_Map_1417266D0;
}
} // namespace src_u3

// --- Merged from sw1_csprite_map_large.cpp ---
namespace src_u4 {
// Server CSprite datamap field registration.

namespace EntityFields_140C306A0
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
extern "C" Map g_Map_141726800;
extern "C" void Input_140C321B0();
extern "C" void Input_140C32330();
extern "C" void Input_140C322E0();
extern "C" void Input_140C30640();
extern "C" void Input_140C32720();
extern "C" void Input_140C32750();
extern "C" void Input_140C32820();
extern "C" void Input_140C32760();
extern "C" void Input_140C327A0();
extern "C" void Input_140C327E0();
}
using namespace EntityFields_140C306A0;

// @decomp va=0x140c306a0 symbol=GetSpriteDataMap status=cleaned name=GetSpriteDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetSpriteDataMap(char* storage)
{
    static Names names = { "CSprite", 7, nullptr, 0, 0, 0 };
    g_Map_141726800.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hAttachedToEntity", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nAttachment", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpriteFramerate", 0xb18, 1, 6, "framerate", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flFrame", 0xb1c, 1, 6, "frame", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flDieTime", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 9, "m_clrRenderFriendly", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nBrightness", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flBrightnessDuration", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpriteScale", 0xb30, 1, 14, "SetScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flScaleDuration", 0xb34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bWorldSpaceScale", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flGlowProxySize", 0xb3c, 1, 6, "GlowProxySize", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flHDRColorScale", 0xb40, 1, 6, "HDRColorScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastTime", 0xb44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMaxFrame", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flStartScale", 0xb4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDestScale", 0xb50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flScaleTimeStart", 0xb54, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nStartBrightness", 0xb58, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDestBrightness", 0xb5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flBrightnessTimeStart", 0xb60, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "AnimateThink"), 0, 1, 32, nullptr, nullptr, Input_140C321B0 },
        { 0, names.Get(storage, "ExpandThink"), 0, 1, 32, nullptr, nullptr, Input_140C32330 },
        { 0, names.Get(storage, "AnimateUntilDead"), 0, 1, 32, nullptr, nullptr, Input_140C322E0 },
        { 0, names.Get(storage, "BeginFadeOutThink"), 0, 1, 32, nullptr, nullptr, Input_140C30640 },
        { 1, "m_flSpriteScale", 0xb30, 1, 4, "scale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputHideSprite", 0, 1, 8, "HideSprite", nullptr, Input_140C32720 },
        { 0, "InputShowSprite", 0, 1, 8, "ShowSprite", nullptr, Input_140C32750 },
        { 0, "InputToggleSprite", 0, 1, 8, "ToggleSprite", nullptr, Input_140C32820 },
        { 1, "InputColorRedValue", 0, 1, 8, "ColorRedValue", nullptr, Input_140C32760 },
        { 1, "InputColorGreenValue", 0, 1, 8, "ColorGreenValue", nullptr, Input_140C327A0 },
        { 1, "InputColorBlueValue", 0, 1, 8, "ColorBlueValue", nullptr, Input_140C327E0 },
    };
    g_Map_141726800.count = 32;
    g_Map_141726800.fields = fields + 1;
    return &g_Map_141726800;
}
} // namespace src_u4

// --- Merged from sw1_network_vars_large.cpp ---
namespace src_u5 {
// Server network variables registration.

namespace NetworkVariables
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

extern "C" void SQ_NewTable_141061FB0(SQVM*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

FORCEINLINE void Pop(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}


using Args = ScriptRegistration::ParamVec;

struct Entry : ScriptRegistration::StaticBinding
{
    Entry()
    {
        m_b28 = 1;
        m_nReturnType = 33;
    }
};

extern "C" void Init_1401E9980(Args*, s64, s64);

struct DynamicEntry : Entry
{
    FORCEINLINE DynamicEntry()
    {
        Init_1401E9980(&m_ParamVec, 0, 0);
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = false;
        m_nReturnType = 33;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};

extern "C" void Callback_140C7C9B0();
extern "C" void Callback_140C7C9F0();
extern "C" void Callback_140C8A1A0();
extern "C" void Callback_140C8A100();
extern "C" void Callback_140C8A060();
extern "C" void Callback_140C89FA0();
extern "C" void Callback_140C89F30();
extern "C" void Callback_140C89E80();
extern "C" void Callback_140C89E20();
extern "C" void Callback_140C89D40();
extern "C" void Callback_140C89C60();
extern "C" void Callback_140C89BC0();
extern "C" void Callback_140C89B60();
}
using namespace NetworkVariables;

// @decomp va=0x140c19bb0 symbol=RegisterNetworkVariables_140C19BB0 status=cleaned name=RegisterNetworkVariables subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterNetworkVariables_140C19BB0(ScriptVM* script)
{
    SQVM* v = script->vm;
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "SNDC_GLOBAL");
    PushIntInline(v, 0);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNDC_PLAYER_GLOBAL");
    PushIntInline(v, 1);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNDC_PLAYER_EXCLUSIVE");
    PushIntInline(v, 2);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNDC_TITAN_SOUL");
    PushIntInline(v, 3);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNDC_DEATH_BOX");
    PushIntInline(v, 4);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_BOOL");
    PushIntInline(v, 0);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_INT");
    PushIntInline(v, 1);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_UNSIGNED_INT");
    PushIntInline(v, 2);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_BIG_INT");
    PushIntInline(v, 3);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_FLOAT_RANGE");
    PushIntInline(v, 4);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_FLOAT_RANGE_OVER_TIME");
    PushIntInline(v, 5);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_TIME");
    PushIntInline(v, 6);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_ENTITY");
    PushIntInline(v, 7);
    SQ_NewSlot_141064250(v, -3);
    Pop(v);
    {
        static Entry e;
        e.m_b28 = 0;
        e.m_pszDescription = "Registers a named networked variable.";
        e.m_pszReturnType = "void";
        e.m_nFlags = 0;
        e.m_pszArgTypes = "string name, int SNDC_category, int SNVT_type, var defaultValue = 0, float rangemin = 0, float rangemax = 0";
        e.m_pszScriptName = "RegisterNetworkedVariable";
        e.m_pszFunction = "Script_RegisterNetworkedVariable";
        e.m_pAdapter = (void*)&Callback_140C7C9B0;
        Register_141058EA0(script, &e, nullptr, true, false);
    }
    {
        static Entry e;
        e.m_b28 = 0;
        e.m_pszDescription = "Gets the internal index used to reference a scripted network variable. For use with FX_PATTACH_SCRIPT_NETWORK_VAR.";
        e.m_pszReturnType = "int";
        e.m_nFlags = 0;
        e.m_pszArgTypes = "string name";
        e.m_pszScriptName = "GetNetworkedVariableIndex";
        e.m_pszFunction = "Script_GetNetworkedVariableIndex";
        e.m_pAdapter = (void*)&Callback_140C7C9F0;
        Register_141058EA0(script, &e, nullptr, true, false);
    }
    {
        static Entry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Sets a global bool network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "SetGlobalNetBool";
        e.m_pszFunction = "Script_SetGlobalNetBool";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 2);
        e.m_ParamVec.AddParameter(34);
        e.m_ParamVec.AddParameter(6);
        e.m_pAdapter = (void*)&Callback_140C8A1A0;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Sets a global int network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "SetGlobalNetInt";
        e.m_pszFunction = "Script_SetGlobalNetInt";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 2);
        e.m_ParamVec.AddParameter(34);
        e.m_ParamVec.AddParameter(5);
        e.m_pAdapter = (void*)&Callback_140C8A100;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Sets a global float network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "SetGlobalNetFloat";
        e.m_pszFunction = "Script_SetGlobalNetFloat";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 2);
        e.m_ParamVec.AddParameter(34);
        e.m_ParamVec.AddParameter(1);
        e.m_pAdapter = (void*)&Callback_140C8A060;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Sets a global float network variable gradually over time from its current value to the specified new value (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "SetGlobalNetFloatOverTime";
        e.m_pszFunction = "Script_SetGlobalNetFloatOverTime";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 3);
        e.m_ParamVec.AddParameter(34);
        e.m_ParamVec.AddParameter(1);
        e.m_ParamVec.AddParameter(1);
        e.m_pAdapter = (void*)&Callback_140C89FA0;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Sets a global time (float) network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "SetGlobalNetTime";
        e.m_pszFunction = "Script_SetGlobalNetTime";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 2);
        e.m_ParamVec.AddParameter(34);
        e.m_ParamVec.AddParameter(1);
        e.m_pAdapter = (void*)&Callback_140C89F30;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Sets a global entity network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "SetGlobalNetEnt";
        e.m_pszFunction = "Script_SetGlobalNetEnt";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 2);
        e.m_ParamVec.AddParameter(34);
        e.m_ParamVec.AddParameter(13);
        e.m_pAdapter = (void*)&Callback_140C89E80;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Gets a global bool network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "GetGlobalNetBool";
        e.m_pszFunction = "Script_GetGlobalNetBool";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 6;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 1);
        e.m_ParamVec.AddParameter(34);
        e.m_pAdapter = (void*)&Callback_140C89E20;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Gets an global int network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "GetGlobalNetInt";
        e.m_pszFunction = "Script_GetGlobalNetInt";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 5;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 1);
        e.m_ParamVec.AddParameter(34);
        e.m_pAdapter = (void*)&Callback_140C89D40;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Gets a global float network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "GetGlobalNetFloat";
        e.m_pszFunction = "Script_GetGlobalNetFloat";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 1;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 1);
        e.m_ParamVec.AddParameter(34);
        e.m_pAdapter = (void*)&Callback_140C89C60;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Gets a global time (float) network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "GetGlobalNetTime";
        e.m_pszFunction = "Script_GetGlobalNetTime";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 1;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 1);
        e.m_ParamVec.AddParameter(34);
        e.m_pAdapter = (void*)&Callback_140C89BC0;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.m_ParamVec.m_Size = 0;
        e.m_pszDescription = "Gets a global entity network variable (see RegisterNetworkedVariable)";
        e.m_pszScriptName = "GetGlobalNetEnt";
        e.m_pszFunction = "Script_GetGlobalNetEnt";
        e.m_pParamTypes = nullptr;
        e.m_nParamCount = 0;
        e.m_bIsStatic = false;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_nFlags = 0;
        e.m_nReturnType = 13;
        e.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&e.m_ParamVec, 1);
        e.m_ParamVec.AddParameter(34);
        e.m_pAdapter = (void*)&Callback_140C89B60;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
}
} // namespace src_u5

// --- Merged from sw1_restore_block_headers_large.cpp ---
namespace src_u6 {
// Server CSaveRestoreBlockSet helper: restore block headers.

namespace
{
struct Restore
{
    struct Methods
    {
        int (*Position)(Restore*);
        void (*Seek)(Restore*, int);
        void* reserved[13];
        void (*ReadInt)(Restore*, int*, int, int);
    }* methods;
};

struct Handler
{
    struct Methods
    {
        const char* (*Name)(Handler*);
        void* reserved[5];
        void (*ReadHeaders)(Handler*, Restore*);
    }* methods;
};

struct Block
{
    char name[32];
    int headerOffset;
    int bodyOffset;
};

template<class T>
struct List
{
    T* data;
    s64 capacity;
    s64 grow;
    int size;
};

struct BlockSet
{
    byte pad[0x28];
    List<Handler*> handlers;
    int headerSize;
    int bodySize;
    List<Block> blocks;
};

struct RestoreContext
{
    List<Block>* blocks;
    void* owner;
    void* field;
};

struct FieldOps;
struct Methods
{
    void* reserved;
    void (*Read)(FieldOps*, RestoreContext*, Restore*);
};

extern "C" Methods g_Methods_1414F5038;
struct FieldOps
{
    Methods* methods;
    FieldOps() { _ReadWriteBarrier(); methods = &g_Methods_1414F5038; }
};

}

// @decomp va=0x140c11ce0 symbol=RestoreBlockHeaders_140C11CE0 status=cleaned name=CSaveRestoreBlockSet::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreBlockHeaders_140C11CE0(BlockSet* set, Restore* restore)
{
    int base = restore->methods->Position(restore);
    int* header = &set->headerSize;
    restore->methods->ReadInt(restore, header, 1, 0);
    restore->methods->ReadInt(restore, &set->bodySize, 1, 0);

    {
        static FieldOps operations;
        RestoreContext context = {&set->blocks, nullptr, nullptr};
        operations.methods->Read(&operations, &context, restore);
    }
    for (int i = 0; i < set->handlers.size; ++i)
    {
        Handler* handler = set->handlers.data[i];
        const char* name = handler->methods->Name(handler);
        for (int j = 0; j < set->blocks.size; ++j)
        {
            if (std::strcmp(set->blocks.data[j].name, name) == 0)
            {
                int offset = set->blocks.data[j].headerOffset;
                if (offset != -1)
                {
                    restore->methods->Seek(restore, base + offset);
                    handler = set->handlers.data[i];
                    handler->methods->ReadHeaders(handler, restore);
                }
                break;
            }
        }
    }
    restore->methods->Seek(restore, base + *header);
}
} // namespace src_u6

// --- Merged from sw1_save_headers_large.cpp ---
namespace src_u7 {
// Server CSaveRestoreBlockSet helper: write block headers.

namespace
{
struct Save
{
    struct Methods
    {
        void* slots[2];
        int (*Position)(Save*);
        void (*Seek)(Save*, int);
        void* reserved[8];
        void (*WriteInt)(Save*, int*, int);
    }* methods;
};

struct Handler
{
    struct Methods
    {
        const char* (*Name)(Handler*);
        void* reserved[2];
        void (*WriteHeaders)(Handler*, Save*);
    }* methods;
};

struct Block
{
    char name[32];
    int headerOffset;
    int bodyOffset;
};

template<class T>
struct List
{
    T* data;
    s64 capacity;
    s64 grow;
    int size;
};

struct BlockSet
{
    byte pad[0x28];
    List<Handler*> handlers;
    int headerSize;
    int bodySize;
    List<Block> blocks;
};

struct SaveContext
{
    List<Block>* blocks;
    void* owner;
    void* field;
};

struct FieldOps;
struct Methods
{
    void (*Write)(FieldOps*, SaveContext*, Save*);
};

extern "C" Methods g_Methods_1414F5038;
struct FieldOps
{
    Methods* methods;
    FieldOps() { _ReadWriteBarrier(); methods = &g_Methods_1414F5038; }
};

}


namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Resize_140C8F810(List<Block>*, int, int);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE void Purge(List<Block>& blocks)
{
    if (blocks.grow >= 0)
    {
        if (blocks.data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->Free(blocks.data);
            blocks.data = nullptr;
        }
        blocks.capacity = 0;
    }
}

static FORCEINLINE void Write(Save* save, List<Block>& blocks)
{
    static FieldOps operations;
    SaveContext context = {&blocks, nullptr, nullptr};
    operations.methods->Write(&operations, &context, save);
}
}

// @decomp va=0x140c11930 symbol=WriteBlockHeaders_140C11930 status=cleaned name=CSaveRestoreBlockSet::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void WriteBlockHeaders_140C11930(BlockSet* set, Save* save)
{
    int base = save->methods->Position(save);
    int placeholder = -1;
    List<Block> temp;
    temp.data = nullptr;
    temp.capacity = 0;
    temp.grow = 0;
    temp.size = 0;
    Resize_140C8F810(&temp, 0, set->blocks.size);
    Clear_14119FFD0(temp.data, 0xff, temp.size * sizeof(Block));
    save->methods->WriteInt(save, &placeholder, 1);
    save->methods->WriteInt(save, &placeholder, 1);
    Write(save, temp);
    for (int i = 0; i < set->handlers.size; ++i)
    {
        Block& block = set->blocks.data[i];
        block.headerOffset = save->methods->Position(save) - base;
        Handler* handler = set->handlers.data[i];
        handler->methods->WriteHeaders(handler, save);
    }
    set->headerSize = save->methods->Position(save) - base;
    int end = save->methods->Position(save);
    save->methods->Seek(save, base);
    save->methods->WriteInt(save, &set->headerSize, 1);
    save->methods->WriteInt(save, &set->bodySize, 1);
    Write(save, set->blocks);
    save->methods->Seek(save, end);
    temp.size = 0;
    Purge(temp);
    Purge(temp);
}
} // namespace src_u7

// --- Merged from sw2_add_collision_large.cpp ---
namespace src_u8 {
// Server add collision bits.

namespace
{
struct Node
{
    void* links[6];
    int state;
    u16 count, next;
    void* owner;
    Node(void* entity)
    {
        memset(this, 0, 0x34);
        count = 1;
        next = 0xffff;
        owner = entity;
    }
};
struct Tree
{
    byte prefix[0x20];
    Node* nodes;
    byte reserved[0x10];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);

struct DirtyList
{
    byte pad[0x18640];
    void* lock;
    byte held[128];
};
struct Collision
{
    void* methods;
    void* owner;
    byte pad[0x21];
    bool deferred;
    byte gap[4];
    u16 handle, group;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x230 - 0x5a];
    unsigned flags;
    byte pad2[0x328 - 0x234];
    Collision collision;
    byte pad3[0x624 - 0x328 - sizeof(Collision)];
    unsigned mask;
};
extern "C" Globals* g_Server_14D4EC368;
extern "C" Tree g_Tree_14C01BB10;
extern "C" DirtyList g_Dirty_14234C4A0;
extern "C" __declspec(thread) unsigned g_ThreadIndex;
extern "C" u16 CurrentGroup_140B74E00(Collision*);
extern "C" void SetPartitionGroup_1402EF030(void*, u16, u16);
extern "C" void UpdateCollisionGroup_140B74FF0(Collision*, u16);
extern "C" void InsertCollision_140B75390(Collision*);

static FORCEINLINE u16 AllocateNode(Tree* tree)
{
    unsigned index = AllocateSlot_1404363F0(tree);
    if (index == ~0u)
    {
        const int capacity = tree->capacity + 200;
        AcquireSRWLockExclusive(&tree->resizeLock);
        Resize_1402EE270(tree, capacity, true);
        ReleaseSRWLockExclusive(&tree->resizeLock);
        index = AllocateSlot_1404363F0(tree);
    }
    return static_cast<u16>(index) & 0x7fff;
}

static FORCEINLINE void Refresh(Collision* collision)
{
    u16 group = CurrentGroup_140B74E00(collision);
    if (collision->group == group)
        return;
    if (!collision->handle)
    {
        bool locked;
        if (g_Dirty_14234C4A0.held[g_ThreadIndex])
            locked = false;
        else
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 1;
            AcquireSRWLockExclusive(&g_Dirty_14234C4A0.lock);
            locked = true;
        }
        void* owner = collision->owner;
        u16 handle = AllocateNode(&g_Tree_14C01BB10);
        new (&g_Tree_14C01BB10.nodes[handle]) Node(owner);
        collision->handle = handle;
        if (locked)
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 0;
            ReleaseSRWLockExclusive(&g_Dirty_14234C4A0.lock);
        }
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        InsertCollision_140B75390(collision);
    }
    else
    {
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        if (!collision->deferred)
            UpdateCollisionGroup_140B74FF0(collision, group);
    }
}
}

// @decomp va=0x140d07730 symbol=AddCollisionBits_140D07730 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddCollisionBits_140D07730(Entity* self, int bits)
{
    unsigned previous = self->mask;
    if (previous & bits)
        bits &= ~previous;
    if (bits <= 0)
        return;
    unsigned newMask = previous | bits;
    if (previous != newMask)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        self->mask = newMask;
    }
    Refresh(&self->collision);
}
} // namespace src_u8

// --- Merged from sw2_canimationlayer_datamap_large.cpp ---
namespace src_u9 {
// Server AnimationLayer datamap field registration.

namespace EntityFields_140CBDF80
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
extern "C" Map g_Map_141727600;
extern "C" byte g_SaveOps_1422E2478[];
extern "C" void CleanupMap_1412830B0();

struct Registration
{
    Registration() { atexit(CleanupMap_1412830B0); }
};
}
using namespace EntityFields_140CBDF80;

// @decomp va=0x140cbdf80 symbol=GetAnimationLayerDataMap status=cleaned name=GetAnimationLayerDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetAnimationLayerDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727600.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSequenceFinished", 0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fFlags", 0x4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_layerIndex", 0x8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_modelIndex", 0xc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flKillRate", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flKillDelay", 0x14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_nActivity", 0x18, 1, 2, nullptr, SaveOps(g_SaveOps_1422E2478), nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nPriority", 0x1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flLastEventCheck", 0x20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_animationLayerOwner", 0x28, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727600.count = 10;
    g_Map_141727600.fields = fields + 1;
    return &g_Map_141727600;
}
} // namespace src_u9

// --- Merged from sw2_cbaseanimating_datamap_large.cpp ---
namespace src_u10 {
// Server CBaseAnimating datamap field registration.

namespace EntityFields_140CBF820
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
extern "C" Map g_Map_141727E50;
extern "C" byte g_SaveOps_142393608[];
extern "C" Map g_Map_1417270F0;
extern "C" Map g_Map_141727C60;
extern "C" void Input_140CC8F20();
extern "C" void Input_140CC67A0();
}
using namespace EntityFields_140CBF820;

// @decomp va=0x140cbf820 symbol=GetBaseAnimatingDataMap status=cleaned name=GetBaseAnimatingDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetBaseAnimatingDataMap(char* storage)
{
    static Names names = { "CBaseAnimating", 14, nullptr, 0, 0, 0 };
    g_Map_141727E50.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_markedForServerInterpolation", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animRemoveFromServerInterpolationNextFrame", 0xb11, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flGroundSpeed", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastEventCheck", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nForceBone", 0xb1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecForce", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSkin", 0xb2c, 1, 6, "skin", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_skinMod", 0xb30, 1, 6, "skinMod", nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nBody", 0xb34, 1, 6, "body", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_camoIndex", 0xb38, 1, 6, "camo", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_decalIndex", 0xb3c, 1, 6, "decal", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nHitboxSet", 0xb40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flModelScale", 0xb44, 1, 6, "ModelScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nRagdollImpactFXTableId", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSkyScaleStartTime", 0xb4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSkyScaleEndTime", 0xb50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSkyScaleStartValue", 0xb54, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSkyScaleEndValue", 0xb58, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_SequenceTransitioner", 0xb60, 1, 0, nullptr, nullptr, nullptr, nullptr, 368, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flIKGroundContactTime", 0xcd0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flIKGroundMinHeight", 0xcd4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flIKGroundMaxHeight", 0xcd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flEstIkFloor", 0xcdc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flEstIkOffset", 0xce0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pIk", 0xce8, 1, 2, nullptr, g_SaveOps_142393608, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ikPrevSequence", 0xcf0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSequenceFinished", 0xcf4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSequenceLooped", 0xcf5, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSequenceLoops", 0xcf6, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_continueAnimatingAfterRagdoll", 0xcf7, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lockedAnimDeltaYaw", 0xcf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_threadedBoneSetup", 0xcfc, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_settingUpBones", 0xcfd, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flDissolveStartTime", 0xd00, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_baseAnimatingActivity", 0xd04, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPoseParameter", 0xd08, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_poseParameterOverTimeActive", 0xd38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_poseParameterGoalValue", 0xd3c, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_poseParameterEndTime", 0xd6c, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastTimeSetPoseParametersSameAs", 0xd9c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bClientSideAnimation", 0xda0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bReallyClientSideAnimation", 0xda1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nNewSequenceParity", 0xda4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nResetEventsParity", 0xda8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_boneCacheHandle", 0xdb0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_fBoneCacheFlags", 0xdb8, 1, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animNetworkFlags", 0xdbc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animActive", 0xdc0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animCollisionEnabled", 0xdc1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animPlantingEnabled", 0xdc2, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animInitialCorrection", 0xdc3, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animWaitingForCleanup", 0xdc4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animWaitingForCleanupTime", 0xdc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_recordedAnim", 0xdd0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_recordedAnimIndex", 0xdd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_recordedAnimCachedFrameIndex", 0xddc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_recordedAnimPlaybackRate", 0xde0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_recordedAnimPlaybackTime", 0xde4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 24, "m_recordedAnimTransform", 0xde8, 1, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_recordedAnimPlaybackEnt", 0xe18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_recordedAnimBlendTime", 0xe1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_recordedAnimBlendOffset", 0xe20, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_recordedAnimBlendAngles", 0xe2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_animRelativeData", 0xe38, 1, 2, nullptr, nullptr, nullptr, &g_Map_1417270F0, 136, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_syncingWithEntity", 0xec0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_predictedAnimEventData", 0xec8, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727C60, 96, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animRefEntityAttachmentIndex", 0xf28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fireAttachmentSmartAmmoIndex", 0xf2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fireAttachmentChestFocusIndex", 0xf30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fireAttachmentModelIndex", 0xf34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_keyHitboxes", 0xf38, 1, 0, nullptr, nullptr, nullptr, nullptr, 160, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pStudioHdr", 0xfd8, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animSequence", 0xfe0, 1, 6, "sequence", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_animCycle", 0xfe4, 1, 6, "cycle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animModelIndex", 0xfe8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_animStartTime", 0xfec, 1, 6, "startTime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_animStartCycle", 0xff0, 1, 6, "startCycle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_animPlaybackRate", 0xff4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animFrozen", 0xff8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "AnimThink"), 0, 1, 32, nullptr, nullptr, Input_140CC8F20 },
        { 0, names.Get(storage, "PoseParameterOverTimeThink"), 0, 1, 32, nullptr, nullptr, Input_140CC67A0 },
        { 31, "m_createdProp", 0x1000, 8, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numCreatedProps", 0x1040, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_currentFramePropEvents", 0x1048, 16, 2, nullptr, nullptr, nullptr, nullptr, 128, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numCurrentFramePropEvents", 0x10c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_activeScriptAnimWindows", 0x10d0, 8, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numActiveScriptAnimWindows", 0x1110, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_currentFrameWindowEvents", 0x1118, 16, 2, nullptr, nullptr, nullptr, nullptr, 128, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numCurrentFrameWindowEvents", 0x1198, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_AnimSyncScriptProps", 0x11a0, 8, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numAnimSyncScriptProps", 0x11e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727E50.count = 91;
    g_Map_141727E50.fields = fields + 1;
    return &g_Map_141727E50;
}
} // namespace src_u10

// --- Merged from sw2_cbasehelicopter_datamap_large.cpp ---
namespace src_u11 {
// Server CBaseHelicopter datamap field registration.

namespace EntityFields_140D2ACF0
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
extern "C" Map g_Map_1417270B0;
extern "C" Map g_Map_141728540;
extern "C" void Input_140D88B4C();
extern "C" void Input_140D2D4C0();
extern "C" void Input_140D2ABC0();
extern "C" void Input_140D88B58();
extern "C" void Input_140D88B40();
extern "C" Map g_Map_14172BE60;
extern "C" Map g_Map_14172BE20;
extern "C" Map g_Map_14172BDA0;
extern "C" Map g_Map_14172BEA0;
}
using namespace EntityFields_140D2ACF0;

// @decomp va=0x140d2acf0 symbol=GetBaseHelicopterDataMap status=cleaned name=GetBaseHelicopterDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetBaseHelicopterDataMap(char* storage)
{
    static Names names = { "CBaseHelicopter", 15, nullptr, 0, 0, 0 };
    g_Map_141728540.parent = &g_Map_1417270B0;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "HelicopterThink"), 0, 1, 32, nullptr, nullptr, Input_140D88B4C },
        { 0, names.Get(storage, "RotorWashThink"), 0, 1, 32, nullptr, nullptr, Input_140D2D4C0 },
        { 0, names.Get(storage, "CallDyingThink"), 0, 1, 32, nullptr, nullptr, Input_140D2ABC0 },
        { 0, names.Get(storage, "CrashTouch"), 0, 1, 32, nullptr, nullptr, Input_140D88B58 },
        { 0, names.Get(storage, "FlyTouch"), 0, 1, 32, nullptr, nullptr, Input_140D88B40 },
        { 1, "m_flForce", 0x6730, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecAngAcceleration", 0x6734, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fMaxAngAcceleration", 0x6740, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vMaxAngVelocity", 0x6744, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecDesiredFaceDir", 0x6750, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_distToNext", 0x675c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastSeen", 0x6760, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flPrevSeen", 0x6764, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecTargetPosition", 0x6768, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flGoalSpeed", 0x6774, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flRandomOffsetTime", 0x6778, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecRandomOffset", 0x677c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_facingEntity", 0x6788, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_AssaultBehavior", 0x6790, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BE60, 232, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_FollowBehavior", 0x6878, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BE20, 312, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_SearchBehavior", 0x69b0, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BDA0, 80, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_PatrolBehavior", 0x6a00, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BEA0, 80, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_cullBoxMins", 0x6a50, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_cullBoxMaxs", 0x6a5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141728540.count = 24;
    g_Map_141728540.fields = fields + 1;
    return &g_Map_141728540;
}
} // namespace src_u11

// --- Merged from sw2_cbreakablesurface_datamap_large.cpp ---
namespace src_u12 {
// Server CBreakableSurface datamap field registration.

namespace EntityFields_140D4DE50
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
extern "C" Map g_Map_141728250;
extern "C" Map g_Map_141727FD0;
extern "C" void Input_140D50E90();
extern "C" void Input_140D4EC70();
extern "C" void Input_140D50850();
}
using namespace EntityFields_140D4DE50;

// @decomp va=0x140d4de50 symbol=GetBreakableSurfaceDataMap status=cleaned name=GetBreakableSurfaceDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetBreakableSurfaceDataMap(char* storage)
{
    static Names names = { "CBreakableSurface", 17, nullptr, 0, 0, 0 };
    g_Map_141727FD0.parent = &g_Map_141728250;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nNumWide", 0xc10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nNumHigh", 0xc14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPanelWidth", 0xc18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPanelHeight", 0xc1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vNormal", 0xc20, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vUp", 0xc2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vCorner", 0xc38, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bIsBroken", 0xc44, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSurfaceType", 0xc48, 1, 6, "surfacetype", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nNumBrokenPanes", 0xc4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSupport", 0xc50, 256, 2, nullptr, nullptr, nullptr, nullptr, 1024, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nFragility", 0x1050, 1, 6, "fragility", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vLLVertex", 0x1054, 1, 6, "lowerleft", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vULVertex", 0x1060, 1, 6, "upperleft", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vLRVertex", 0x106c, 1, 6, "lowerright", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vURVertex", 0x1078, 1, 6, "upperright", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nQuadError", 0x1084, 1, 6, "error", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vLocalNormal", 0x1088, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vLocalUp", 0x1094, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vLocalRight", 0x10a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vLocalCorner", 0x10ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_RawPanelBitVec", 0x10b8, 256, 2, nullptr, nullptr, nullptr, nullptr, 256, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "BreakThink"), 0, 1, 32, nullptr, nullptr, Input_140D50E90 },
        { 0, names.Get(storage, "SurfaceTouch"), 0, 1, 32, nullptr, nullptr, Input_140D4EC70 },
        { 3, "InputShatter", 0, 1, 8, "Shatter", nullptr, Input_140D50850 },
    };
    g_Map_141727FD0.count = 25;
    g_Map_141727FD0.fields = fields + 1;
    return &g_Map_141727FD0;
}
} // namespace src_u12

// --- Merged from sw2_cenvbeam_datamap_large.cpp ---
namespace src_u13 {
// Server CEnvBeam datamap field registration.

namespace EntityFields_140D40380
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141725980;
extern "C" Map g_Map_141728C10;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D40F40();
extern "C" void Input_140D418A0();
extern "C" void Input_140D40D80();
extern "C" void Input_140D40D90();
extern "C" void Input_140D40DA0();
extern "C" void Input_140D40DC0();
}
using namespace EntityFields_140D40380;

// @decomp va=0x140d40380 symbol=GetEnvBeamDataMap status=cleaned name=GetEnvBeamDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvBeamDataMap(char* storage)
{
    static Names names = { "CEnvBeam", 8, nullptr, 0, 0, 0 };
    g_Map_141728C10.parent = &g_Map_141725980;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_active", 0xbc0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_spriteTexture", 0xbc4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszStartEntity", 0xbc8, 1, 6, "LightningStart", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszEndEntity", 0xbd0, 1, 6, "LightningEnd", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_life", 0xbd8, 1, 6, "life", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_boltWidth", 0xbdc, 1, 6, "BoltWidth", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_noiseAmplitude", 0xbe0, 1, 6, "NoiseAmplitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_speed", 0xbe4, 1, 6, "TextureScroll", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_restrike", 0xbe8, 1, 6, "StrikeTime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszSpriteName", 0xbf0, 1, 6, "texture", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_frameStart", 0xbf8, 1, 6, "framestart", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vEndPointWorld", 0xbfc, 1, 6, "targetpoint", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vEndPointRelative", 0xc08, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_radius", 0xc14, 1, 6, "Radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_TouchType", 0xc18, 1, 6, "TouchType", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nClipStyle", 0xba4, 1, 4, "ClipStyle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnTouchedByEntity", 0xc20, 1, 22, "OnTouchedByEntity", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "StrikeThink"), 0, 1, 32, nullptr, nullptr, Input_140D40F40 },
        { 0, names.Get(storage, "UpdateThink"), 0, 1, 32, nullptr, nullptr, Input_140D418A0 },
        { 0, "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, Input_140D40D80 },
        { 0, "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, Input_140D40D90 },
        { 0, "InputToggle", 0, 1, 8, "Toggle", nullptr, Input_140D40DA0 },
        { 0, "InputStrikeOnce", 0, 1, 8, "StrikeOnce", nullptr, Input_140D40DC0 },
    };
    g_Map_141728C10.count = 23;
    g_Map_141728C10.fields = fields + 1;
    return &g_Map_141728C10;
}
} // namespace src_u13

// --- Merged from sw2_cenvexplosion_datamap_large.cpp ---
namespace src_u14 {
// Server CEnvExplosion datamap field registration.

namespace EntityFields_140D46BE0
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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

extern "C" byte g_IgnoreEntsOpsVtable_141518210[];

struct IgnoreEntsOps
{
    void* vtable;
    IgnoreEntsOps()
    {
        _ReadWriteBarrier();
        vtable = g_IgnoreEntsOpsVtable_141518210;
    }
};

static FORCEINLINE void* SaveOps()
{
    static IgnoreEntsOps ops;
    _ReadWriteBarrier();
    return &ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_1417288F0;
extern "C" Map g_Map_141727ED0;
extern "C" void Input_140D485E0();
extern "C" void Input_140D47D90();
}
using namespace EntityFields_140D46BE0;

// @decomp va=0x140d46be0 symbol=GetEnvExplosionDataMap status=cleaned name=GetEnvExplosionDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvExplosionDataMap(char* storage)
{
    static Names names = { "CEnvExplosion", 13, nullptr, 0, 0, 0 };
    g_Map_1417288F0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMagnitude", 0xb10, 1, 6, "iMagnitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMagnitudeHeavyArmor", 0xb14, 1, 6, "iMagnitudeHeavyArmor", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iRadiusOverride", 0xb18, 1, 6, "iRadiusOverride", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iInnerRadius", 0xb1c, 1, 6, "iInnerRadius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_spriteScale", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamageForce", 0xb24, 1, 6, "DamageForce", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszFireballSprite", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_sFireballSprite", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hInflictor", 0xb34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iCustomDamageType", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_scriptDamageInfo", 0xb3c, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727ED0, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_impactEffectTableIndex", 0xb44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_surfaceProp", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_hWeaponFileInfo", 0xb4c, 1, 0, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iClassIgnore", 0xb50, 1, 6, "ignoredClass", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_ignoreEnts", 0xb58, 1, 2, nullptr, SaveOps(), nullptr, nullptr, 24, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_projectileLaunchOrigin", 0xb70, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_criticalHitScale", 0xb7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_shieldDamageScale", 0xb80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "Smoke"), 0, 1, 32, nullptr, nullptr, Input_140D485E0 },
        { 0, "InputExplode", 0, 1, 8, "Explode", nullptr, Input_140D47D90 },
        { 5, "m_scriptDamageInfo.m_scriptDamageType", 0xb3c, 1, 12, "scriptDamageType", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptDamageInfo.m_damageSourceIdentifier", 0xb40, 1, 12, "damageSourceId", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_1417288F0.count = 23;
    g_Map_1417288F0.fields = fields + 1;
    return &g_Map_1417288F0;
}
} // namespace src_u14

// --- Merged from sw2_cenvlaser_datamap_large.cpp ---
namespace src_u15 {
// Server CEnvLaser datamap field registration.

namespace EntityFields_140D43080
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
extern "C" Map g_Map_141725980;
extern "C" Map g_Map_141728580;
extern "C" void Input_140D43CA0();
extern "C" void Input_140D43B20();
extern "C" void Input_140D43B40();
extern "C" void Input_140D43B60();
extern "C" byte g_SaveOps_14238CE08[];
}
using namespace EntityFields_140D43080;

// @decomp va=0x140d43080 symbol=GetEnvLaserDataMap status=cleaned name=GetEnvLaserDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvLaserDataMap(char* storage)
{
    static Names names = { "CEnvLaser", 9, nullptr, 0, 0, 0 };
    g_Map_141728580.parent = &g_Map_141725980;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszLaserTarget", 0xbc0, 1, 6, "LaserTarget", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pSprite", 0xbc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszSpriteName", 0xbd0, 1, 6, "EndSprite", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_firePosition", 0xbd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flStartFrame", 0xbe4, 1, 6, "framestart", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "StrikeThink"), 0, 1, 32, nullptr, nullptr, Input_140D43CA0 },
        { 0, "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, Input_140D43B20 },
        { 0, "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, Input_140D43B40 },
        { 0, "InputToggle", 0, 1, 8, "Toggle", nullptr, Input_140D43B60 },
        { 11, "m_OnTouchedByEntity", 0xbe8, 1, 22, "OnTouchedByEntity", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141728580.count = 10;
    g_Map_141728580.fields = fields + 1;
    return &g_Map_141728580;
}
} // namespace src_u15

// --- Merged from sw2_cenvwind_datamap_large.cpp ---
namespace src_u16 {
// Server CEnvWind datamap field registration.

namespace EntityFields_140D34490
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141728160;
extern "C" Map g_Map_141725A00;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D35130();
}
using namespace EntityFields_140D34490;

// @decomp va=0x140d34490 symbol=GetEnvWindDataMap status=cleaned name=GetEnvWindDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvWindDataMap(char* storage)
{
    static Names names = { "CEnvWind", 8, nullptr, 0, 0, 0 };
    g_Map_141728160.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_EnvWindShared", 0xb10, 1, 2, nullptr, nullptr, nullptr, &g_Map_141725A00, 456, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iMinWind", 0xb20, 1, 4, "minwind", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iMaxWind", 0xb24, 1, 4, "maxwind", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iMinGust", 0xb2c, 1, 4, "mingust", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iMaxGust", 0xb30, 1, 4, "maxgust", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_EnvWindShared.m_flMinGustDelay", 0xb34, 1, 4, "mingustdelay", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_EnvWindShared.m_flMaxGustDelay", 0xb38, 1, 4, "maxgustdelay", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iGustDirChange", 0xb40, 1, 4, "gustdirchange", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_EnvWindShared.m_flGustDuration", 0xb3c, 1, 4, "gustduration", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_EnvWindShared.m_OnGustStart", 0xb88, 1, 20, "OnGustStart", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_EnvWindShared.m_OnGustEnd", 0xbb0, 1, 20, "OnGustEnd", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "WindThink"), 0, 1, 32, nullptr, nullptr, Input_140D35130 },
    };
    g_Map_141728160.count = 12;
    g_Map_141728160.fields = fields + 1;
    return &g_Map_141728160;
}
} // namespace src_u16

// --- Merged from sw2_ceventaction_datamap_large.cpp ---
namespace src_u17 {
// Server EventAction datamap field registration.

namespace EntityFields_140D0CA20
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
extern "C" Map g_Map_141727680;
extern "C" byte g_SaveOps_14238F3F8[];
extern "C" void CleanupMap_141284650();

struct Registration
{
    Registration() { atexit(CleanupMap_141284650); }
};
}
using namespace EntityFields_140D0CA20;

// @decomp va=0x140d0ca20 symbol=GetEventActionDataMap status=cleaned name=GetEventActionDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEventActionDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727680.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_type", 0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iTarget", 0x8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iTargetInput", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iParameter", 0x18, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_scriptEnt", 0x20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_scriptFunc", 0x28, 1, 2, nullptr, SaveOps(g_SaveOps_14238F3F8), nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDelay", 0x38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nTimesToFire", 0x3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iIDStamp", 0x40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pNext", 0x48, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727680.count = 10;
    g_Map_141727680.fields = fields + 1;
    return &g_Map_141727680;
}
} // namespace src_u17

// --- Merged from sw2_collision_bits_large.cpp ---
namespace src_u18 {
// Server clear collision bits.

namespace
{
struct Node
{
    void* links[6];
    int state;
    u16 count, next;
    void* owner;
    Node(void* entity)
    {
        memset(this, 0, 0x34);
        count = 1;
        next = 0xffff;
        owner = entity;
    }
};
struct Tree
{
    byte prefix[0x20];
    Node* nodes;
    byte reserved[0x10];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);

struct DirtyList
{
    byte pad[0x18640];
    void* lock;
    byte held[128];
};
struct Collision
{
    void* methods;
    void* owner;
    byte pad[0x21];
    bool deferred;
    byte gap[4];
    u16 handle, group;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x230 - 0x5a];
    unsigned flags;
    byte pad2[0x328 - 0x234];
    Collision collision;
    byte pad3[0x624 - 0x328 - sizeof(Collision)];
    unsigned mask;
};
extern "C" Globals* g_Server_14D4EC368;
extern "C" Tree g_Tree_14C01BB10;
extern "C" DirtyList g_Dirty_14234C4A0;
extern "C" __declspec(thread) unsigned g_ThreadIndex;
extern "C" u16 CurrentGroup_140B74E00(Collision*);
extern "C" void SetPartitionGroup_1402EF030(void*, u16, u16);
extern "C" void UpdateCollisionGroup_140B74FF0(Collision*, u16);
extern "C" void InsertCollision_140B75390(Collision*);

static FORCEINLINE u16 AllocateNode(Tree* tree)
{
    unsigned index = AllocateSlot_1404363F0(tree);
    if (index == ~0u)
    {
        const int capacity = tree->capacity + 200;
        AcquireSRWLockExclusive(&tree->resizeLock);
        Resize_1402EE270(tree, capacity, true);
        ReleaseSRWLockExclusive(&tree->resizeLock);
        index = AllocateSlot_1404363F0(tree);
    }
    return static_cast<u16>(index) & 0x7fff;
}

static FORCEINLINE void Refresh(Collision* collision)
{
    u16 group = CurrentGroup_140B74E00(collision);
    if (collision->group == group)
        return;
    if (!collision->handle)
    {
        bool locked;
        if (g_Dirty_14234C4A0.held[g_ThreadIndex])
            locked = false;
        else
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 1;
            AcquireSRWLockExclusive(&g_Dirty_14234C4A0.lock);
            locked = true;
        }
        void* owner = collision->owner;
        u16 handle = AllocateNode(&g_Tree_14C01BB10);
        new (&g_Tree_14C01BB10.nodes[handle]) Node(owner);
        collision->handle = handle;
        if (locked)
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 0;
            ReleaseSRWLockExclusive(&g_Dirty_14234C4A0.lock);
        }
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        InsertCollision_140B75390(collision);
    }
    else
    {
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        if (!collision->deferred)
            UpdateCollisionGroup_140B74FF0(collision, group);
    }
}
}

// @decomp va=0x140d07950 symbol=ClearCollisionBits_140D07950 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearCollisionBits_140D07950(Entity* self, unsigned bits)
{
    if (!(self->mask & bits))
        return;
    unsigned newMask = self->mask & ~bits;
    if (self->mask != newMask)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        self->mask = newMask;
    }
    Refresh(&self->collision);
}
} // namespace src_u18

// --- Merged from sw2_collision_large.cpp ---
namespace src_u19 {
// Server activate collision.

namespace
{
struct Node
{
    void* links[6];
    int state;
    u16 count, next;
    void* owner;
    Node(void* entity)
    {
        memset(this, 0, 0x34);
        count = 1;
        next = 0xffff;
        owner = entity;
    }
};
struct Tree
{
    byte prefix[0x20];
    Node* nodes;
    byte reserved[0x10];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);

struct DirtyList
{
    byte pad[0x18640];
    void* lock;
    byte held[128];
};
struct Collision
{
    void* methods;
    void* owner;
    byte pad[0x21];
    bool deferred;
    byte gap[4];
    u16 handle, group;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x230 - 0x5a];
    unsigned flags;
    byte pad2[0x328 - 0x234];
    Collision collision;
    byte pad3[0x624 - 0x328 - sizeof(Collision)];
    unsigned mask;
};
extern "C" Globals* g_Server_14D4EC368;
extern "C" Tree g_Tree_14C01BB10;
extern "C" DirtyList g_Dirty_14234C4A0;
extern "C" __declspec(thread) unsigned g_ThreadIndex;
extern "C" u16 CurrentGroup_140B74E00(Collision*);
extern "C" void SetPartitionGroup_1402EF030(void*, u16, u16);
extern "C" void UpdateCollisionGroup_140B74FF0(Collision*, u16);
extern "C" void InsertCollision_140B75390(Collision*);

static FORCEINLINE u16 AllocateNode(Tree* tree)
{
    unsigned index = AllocateSlot_1404363F0(tree);
    if (index == ~0u)
    {
        const int capacity = tree->capacity + 200;
        AcquireSRWLockExclusive(&tree->resizeLock);
        Resize_1402EE270(tree, capacity, true);
        ReleaseSRWLockExclusive(&tree->resizeLock);
        index = AllocateSlot_1404363F0(tree);
    }
    return static_cast<u16>(index) & 0x7fff;
}

static FORCEINLINE void Refresh(Collision* collision)
{
    u16 group = CurrentGroup_140B74E00(collision);
    if (collision->group == group)
        return;
    if (!collision->handle)
    {
        bool locked;
        if (g_Dirty_14234C4A0.held[g_ThreadIndex])
            locked = false;
        else
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 1;
            AcquireSRWLockExclusive(&g_Dirty_14234C4A0.lock);
            locked = true;
        }
        void* owner = collision->owner;
        u16 handle = AllocateNode(&g_Tree_14C01BB10);
        new (&g_Tree_14C01BB10.nodes[handle]) Node(owner);
        collision->handle = handle;
        if (locked)
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 0;
            ReleaseSRWLockExclusive(&g_Dirty_14234C4A0.lock);
        }
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        InsertCollision_140B75390(collision);
    }
    else
    {
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        if (!collision->deferred)
            UpdateCollisionGroup_140B74FF0(collision, group);
    }
}
}

// @decomp va=0x140d07510 symbol=ActivateCollision_140D07510 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ActivateCollision_140D07510(Entity* self)
{
    unsigned previous = self->mask;
    if (self->mask != 27)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        self->mask = 27;
    }
    if (!previous)
    {
        self->flags |= 0x40000;
        Refresh(&self->collision);
    }
}
} // namespace src_u19

// --- Merged from sw2_combat_datamap_large.cpp ---
namespace src_u20 {
// Server BaseCombatCharacter datamap field registration.

namespace EntityFields_140CCF530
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

extern "C" byte g_AnimEventOpsVtable_14150BC30[];

struct AnimEventOps
{
    void* vtable;
    AnimEventOps()
    {
        _ReadWriteBarrier();
        vtable = g_AnimEventOpsVtable_14150BC30;
    }
};

static FORCEINLINE void* SaveOps()
{
    static AnimEventOps ops;
    _ReadWriteBarrier();
    return &ops;
}
extern "C" Map g_Map_141727E10;
extern "C" Map g_Map_141727920;
extern "C" Map g_Map_141727640;
extern "C" Map g_Map_141727770;
extern "C" Map g_Map_1417278E0;
extern "C" void CleanupMap_1412831F0();

struct Registration
{
    Registration() { atexit(CleanupMap_1412831F0); }
};
}
using namespace EntityFields_140CCF530;

// @decomp va=0x140ccf530 symbol=GetBaseCombatCharacterDataMap status=cleaned name=GetBaseCombatCharacterDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetBaseCombatCharacterDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727920.parent = &g_Map_141727E10;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPreventWeaponPickup", 0x15b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_phaseShiftTimeStart", 0x15b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_phaseShiftTimeEnd", 0x15b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextAttack", 0x15bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastFiredTime", 0x15c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_lastFiredWeapon", 0x15c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_raiseFromMeleeEndTime", 0x15c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_nextFlamethrowerStatusEffectUpdateTime", 0x15cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_lastFlamethrowerStatusEffectInflictor", 0x15d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_lastFlamethrowerStatusEffectAttacker", 0x15d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_sharedEnergyCount", 0x15d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_sharedEnergyTotal", 0x15dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_sharedEnergyLockoutThreshold", 0x15e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastSharedEnergyRegenTime", 0x15e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sharedEnergyRegenRate", 0x15e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sharedEnergyRegenDelay", 0x15ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastSharedEnergyTakeTime", 0x15f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_eHull", 0x15f4, 1, 6, "HullType", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fieldOfViewCos", 0x15f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_HackedGunPos", 0x15fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_impactEnergyScale", 0x1608, 1, 14, "physdamagescale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_weaponDropInfo", 0x160c, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727640, 32, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_physicsMass", 0x162c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamageAccumulator", 0x1630, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevHealth", 0x1634, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_healthChangeRate", 0x1638, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_healthChangeAmount", 0x163c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_healthChangeStartTime", 0x1640, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastHealthChangeTime", 0x1644, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lastHitGroup", 0x1648, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lastDamageDir", 0x164c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lastDamageForce", 0x1658, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_deathPackage", 0x1664, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_deathDirection2DInverse", 0x1668, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_CurrentWeaponProficiency", 0x1674, 1, 6, "WeaponProficiency", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flEnemyAccurcyMultiplier", 0x1678, 1, 6, "EnemyAccuracyMultiplier", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_npcPriorityOverride", 0x167c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_healthPerSegment", 0x1680, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_inventory", 0x1688, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727770, 80, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_selectedWeapons", 0x16d8, 2, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_latestPrimaryWeapons", 0x16dc, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_latestPrimaryWeaponsIndexZeroOrOne", 0x16e4, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_latestNonOffhandWeapons", 0x16ec, 2, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_selectedOffhands", 0x16ee, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_selectedOffhandsPendingHybridAction", 0x16f1, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_lastCycleSlot", 0x16f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_weaponGettingSwitchedOut", 0x16f8, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_showActiveWeapon3p", 0x1700, 2, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponPermission", 0x1704, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_weaponDelayEnableTime", 0x1708, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_weaponDisabledFlags", 0x170c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hudInfo_visibilityTestAlwaysPasses", 0x170d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponDisabledInScript", 0x170e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_removeWeaponOnSelectSwitch", 0x1710, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_latestMeleeWeapon", 0x1714, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_doOffhandAnim", 0x1718, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_wantInventoryChangedScriptCall", 0x1719, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_doInventoryChangedScriptCall", 0x171a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakReactEndTime", 0x171c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_tethers", 0x1720, 2, 2, nullptr, nullptr, nullptr, &g_Map_1417278E0, 40, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_titanSoul", 0x1770, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lastFootstepDamagePos", 0x1774, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_lastFootstepDamageOnGround", 0x1780, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_muzzleAttachment", 0x1784, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponHandAttachment", 0x178c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponAltHandAttachment", 0x1790, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevNearestNode", 0x1794, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nearestNode", 0x1798, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nearestNodeCheckTime", 0x179c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_nearestNodeCheckPos", 0x17a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nearestPolyRef", 0x17ac, 5, 2, nullptr, nullptr, nullptr, nullptr, 20, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_nearestPolyCheckPos", 0x17c0, 5, 2, nullptr, nullptr, nullptr, nullptr, 60, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_contextAction", 0x17fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_weaponAnimEvents", 0x1800, 1, 2, nullptr, SaveOps(), nullptr, nullptr, 16648, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_targetInfoIconName", 0x5908, 64, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_titanStepDamage", 0x5948, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_latest3pWeaponGettingEquipped", 0x594c, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727920.count = 77;
    g_Map_141727920.fields = fields + 1;
    return &g_Map_141727920;
}
} // namespace src_u20

// --- Merged from sw2_cwindowpane_datamap_large.cpp ---
namespace src_u21 {
// Server CWindowPane datamap field registration.

namespace EntityFields_140D4D6D0
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_141728350;
extern "C" void Input_140D4DB80();
extern "C" void Input_140D4DB60();
}
using namespace EntityFields_140D4D6D0;

// @decomp va=0x140d4d6d0 symbol=GetWindowPaneDataMap status=cleaned name=GetWindowPaneDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetWindowPaneDataMap(char* storage)
{
    static Names names = { "CWindowPane", 11, nullptr, 0, 0, 0 };
    g_Map_141728350.parent = &g_Map_141727E50;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "Die"), 0, 1, 32, nullptr, nullptr, Input_140D4DB80 },
        { 0, names.Get(storage, "PaneTouch"), 0, 1, 32, nullptr, nullptr, Input_140D4DB60 },
    };
    g_Map_141728350.count = 2;
    g_Map_141728350.fields = fields + 1;
    return &g_Map_141728350;
}
} // namespace src_u21

// --- Merged from sw2_disable_collision_large.cpp ---
namespace src_u22 {
// Server disable collision.

namespace
{
struct Node
{
    void* links[6];
    int state;
    u16 count, next;
    void* owner;
    Node(void* entity)
    {
        memset(this, 0, 0x34);
        count = 1;
        next = 0xffff;
        owner = entity;
    }
};
struct Tree
{
    byte prefix[0x20];
    Node* nodes;
    byte reserved[0x10];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);

struct DirtyList
{
    byte pad[0x18640];
    void* lock;
    byte held[128];
};
struct Collision
{
    void* methods;
    void* owner;
    byte pad[0x21];
    bool deferred;
    byte gap[4];
    u16 handle, group;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x230 - 0x5a];
    unsigned flags;
    byte pad2[0x328 - 0x234];
    Collision collision;
    byte pad3[0x624 - 0x328 - sizeof(Collision)];
    unsigned mask;
};
extern "C" Globals* g_Server_14D4EC368;
extern "C" Tree g_Tree_14C01BB10;
extern "C" DirtyList g_Dirty_14234C4A0;
extern "C" __declspec(thread) unsigned g_ThreadIndex;
extern "C" u16 CurrentGroup_140B74E00(Collision*);
extern "C" void SetPartitionGroup_1402EF030(void*, u16, u16);
extern "C" void UpdateCollisionGroup_140B74FF0(Collision*, u16);
extern "C" void InsertCollision_140B75390(Collision*);

static FORCEINLINE u16 AllocateNode(Tree* tree)
{
    unsigned index = AllocateSlot_1404363F0(tree);
    if (index == ~0u)
    {
        const int capacity = tree->capacity + 200;
        AcquireSRWLockExclusive(&tree->resizeLock);
        Resize_1402EE270(tree, capacity, true);
        ReleaseSRWLockExclusive(&tree->resizeLock);
        index = AllocateSlot_1404363F0(tree);
    }
    return static_cast<u16>(index) & 0x7fff;
}

static FORCEINLINE void Refresh(Collision* collision)
{
    u16 group = CurrentGroup_140B74E00(collision);
    if (collision->group == group)
        return;
    if (!collision->handle)
    {
        bool locked;
        if (g_Dirty_14234C4A0.held[g_ThreadIndex])
            locked = false;
        else
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 1;
            AcquireSRWLockExclusive(&g_Dirty_14234C4A0.lock);
            locked = true;
        }
        void* owner = collision->owner;
        u16 handle = AllocateNode(&g_Tree_14C01BB10);
        new (&g_Tree_14C01BB10.nodes[handle]) Node(owner);
        collision->handle = handle;
        if (locked)
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 0;
            ReleaseSRWLockExclusive(&g_Dirty_14234C4A0.lock);
        }
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        InsertCollision_140B75390(collision);
    }
    else
    {
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        if (!collision->deferred)
            UpdateCollisionGroup_140B74FF0(collision, group);
    }
}
}

// @decomp va=0x140d08350 symbol=DisableCollision_140D08350 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisableCollision_140D08350(Entity* self)
{
    unsigned previous = self->mask;
    if (self->mask)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        self->mask = 0;
    }
    if (previous)
        Refresh(&self->collision);
}
} // namespace src_u22

// --- Merged from sw2_eventqueueprioritizedevent_t_datamap_large.cpp ---
namespace src_u23 {
// Server PrioritizedEvent datamap field registration.

namespace EntityFields_140D0EE10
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
extern "C" Map g_Map_141727D10;
extern "C" byte g_SaveOps_14238F3F8[];
extern "C" byte g_SaveOps_14238F1C8[];
extern "C" void CleanupMap_141284840();

struct Registration
{
    Registration() { atexit(CleanupMap_141284840); }
};
}
using namespace EntityFields_140D0EE10;

// @decomp va=0x140d0ee10 symbol=GetPrioritizedEventDataMap status=cleaned name=GetPrioritizedEventDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetPrioritizedEventDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727D10.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_type", 0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flFireTime", 0x4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iTarget", 0x8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iTargetInput", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pActivator", 0x18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pCaller", 0x1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iOutputID", 0x20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pEntTarget", 0x24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_scriptFunc", 0x28, 1, 2, nullptr, SaveOps(g_SaveOps_14238F3F8), nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_VariantValue", 0x38, 1, 2, nullptr, g_SaveOps_14238F1C8, nullptr, nullptr, 24, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_VariantScriptValue", 0x50, 1, 2, nullptr, g_SaveOps_14238F1C8, nullptr, nullptr, 24, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pNext", 0x68, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pPrev", 0x70, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727D10.count = 13;
    g_Map_141727D10.fields = fields + 1;
    return &g_Map_141727D10;
}
} // namespace src_u23
