// @decomp-remove-flags /GT
// @decomp-flags /GA
// CBaseEntity typedescription datamap registration for save/restore and entity I/O.
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityDataMap
{
struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    Names(const char*); // 0x1405A8190
    ~Names();
    const char* Get(const char*); // 0x140B37C60
};

struct Map;
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" Map g_Map_141727070;
extern "C" void* GetOps_140BD5DF0(int);

// Keep the save operations in the guarded initialization of the field table.
static __forceinline void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" byte g_Ops_14238CE08[];
extern "C" byte g_Ops_1423937F8[];
extern "C" void Input_1401B3280();
extern "C" void Input_140CFBA30();
extern "C" void Input_140CFBA90();
extern "C" void Input_140CFBB50();
extern "C" void Input_140CFBB60();
extern "C" void Input_140CFBB70();
extern "C" void Input_140CFBC00();
extern "C" void Input_140CFC7D0();
extern "C" void Input_140D02B80();
extern "C" void Input_140D02BE0();
extern "C" void Input_140D03430();
extern "C" void Input_140D03440();
extern "C" void Input_140D034B0();
extern "C" void Input_140D03EE0();
extern "C" void Input_140D03FB0();
extern "C" void Input_140D04200();
extern "C" void Input_140E0FF80();
extern "C" Map g_Map_141725900;
extern "C" Map g_Map_14172AE00;

// @decomp va=0x140ce87e0 symbol=GetEntityDataMap status=cleaned name=CBaseEntity::GetDataMap subsys=server_and_world
extern "C" Map* GetEntityDataMap(void* entity)
{
    static Names names("CBaseEntity");
    g_Map_141727070.parent = nullptr;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_RefEHandle", 0x8, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_collideable", 0x10, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_networkable", 0x18, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "genericKeyValueCount", 0x20, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "genericKeyValues", 0x28, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 21, "m_pfnMoveDone", 0x30, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 21, "m_pfnThink", 0x38, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_Network", 0x40, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172AE00, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_ModelName", 0x68, 1, 7, "model", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_entIndex", 0x70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iClassname", 0x78, 1, 6, "classname", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flAnimTime", 0x80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flSimulationTime", 0x84, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_creationTick", 0x88, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_nLastThinkTick", 0x8c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_PredictableID", 0x90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "touchStamp", 0x94, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_aThinkFunctions", 0x98, 1, 2, nullptr, SaveOps(g_Ops_1423937F8), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_entitySpawnTime", 0xb8, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_spawner", 0xbc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_wantsDamageCallbacks", 0xc0, 1, 14, "damageNotifications", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_wantsDeathCallbacks", 0xc1, 1, 14, "deathNotifications", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_nNextThinkTick", 0xc4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fEffects", 0xc8, 1, 6, "effects", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_thinkNextFrame", 0xcc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_target", 0xd0, 1, 6, "target", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_networkedFlags", 0xd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_nRenderFX", 0xdc, 1, 6, "renderfx", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_nRenderMode", 0xdd, 1, 6, "rendermode", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_nModelIndex", 0xde, 1, 7, "modelindex", nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 9, "m_clrRender", 0xe0, 1, 6, "rendercolor", nullptr, nullptr, nullptr, 4, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_clIntensity", 0xe4, 1, 6, "intensity", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_desiredHibernationType", 0xe8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptMinHibernationType", 0xec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_minSelfAndDescendantHibernationType", 0xf0, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_actualHibernationType", 0xf4, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_hibernationQueueIndex", 0xf8, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bRenderWithViewModels", 0xfc, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nameVisibilityFlags", 0x100, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakEndTime", 0x104, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakFadeInEndTime", 0x108, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakFadeOutStartTime", 0x10c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakFadeInDuration", 0x110, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakFlickerAmount", 0x114, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakFlickerEndTime", 0x118, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakFadeOutDuration", 0x11c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_highlightParams", 0x120, 16, 2, nullptr, nullptr, nullptr, nullptr, 192, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_highlightFunctionBits", 0x1e0, 8, 2, nullptr, nullptr, nullptr, nullptr, 32, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_highlightServerFadeBases", 0x200, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_highlightServerFadeStartTimes", 0x208, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_highlightServerFadeEndTimes", 0x210, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_highlightServerContextID", 0x218, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_highlightTeamBits", 0x21c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextGrenadeTargetTime", 0x220, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_grenadeTargetDebounce", 0x224, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_nSimulationTick", 0x228, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fDataObjectTypes", 0x22c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iEFlags", 0x230, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fFlags", 0x234, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iName", 0x238, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptNameIndex", 0x240, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_instanceNameIndex", 0x244, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_scriptName", 0x248, 64, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_instanceName", 0x288, 64, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_holdUsePrompt", 0x2c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_pressUsePrompt", 0x2d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_attachmentLerpStartTime", 0x2d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_attachmentLerpEndTime", 0x2dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_attachmentLerpStartOrigin", 0x2e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_attachmentLerpStartAngles", 0x2ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_parentAttachmentType", 0x2f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_parentAttachmentIndex", 0x2fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_parentAttachmentHitbox", 0x300, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_parentAttachmentModel", 0x304, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_MoveType", 0x308, 1, 6, "MoveType", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_MoveCollide", 0x309, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_RestoreMoveTypeOnDetach", 0x30c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hMoveParent", 0x310, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hMoveChild", 0x314, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hMovePeer", 0x318, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bIsActiveChild", 0x31c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPrevAbsOriginValid", 0x31d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_descendantZiplineCount", 0x320, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_Collision", 0x328, 1, 2, nullptr, nullptr, nullptr, &g_Map_141725900, 120, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hOwnerEntity", 0x3a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_CollisionGroup", 0x3a4, 1, 6, "CollisionGroup", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_contents", 0x3a8, 1, 6, "contents", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_collideWithOwner", 0x3ac, 1, 6, "CollideWithOwner", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_baseSolidType", 0x3b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pPhysicsObject", 0x3b8, 1, 2, nullptr, GetOps_140BD5DF0(1), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNavIgnoreUntilTime", 0x3c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hGroundEntity", 0x3c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flGroundChangeTime", 0x3c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecBaseVelocity", 0x3cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_baseVelocityEnt", 0x3d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecAbsVelocity", 0x3dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecAngVelocity", 0x3e8, 1, 6, "avelocity", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_rgflCoordinateFrame", 0x400, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 16, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flFriction", 0x430, 1, 6, "friction", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flLocalTime", 0x434, 1, 6, "ltime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flVPhysicsUpdateLocalTime", 0x438, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMoveDoneTime", 0x43c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nPushEnumCount", 0x440, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecPrevAbsOrigin", 0x444, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecAbsOrigin", 0x450, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_angAbsRotation", 0x45c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecVelocity", 0x468, 1, 6, "velocity", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iParent", 0x478, 1, 6, "parentname", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iHammerID", 0x480, 1, 6, "hammerid", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpeed", 0x484, 1, 6, "speed", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMaxHealth", 0x488, 1, 6, "max_health", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iHealth", 0x48c, 1, 6, "health", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 21, "m_pfnTouch", 0x490, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bClientSideRagdoll", 0x498, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_lifeState", 0x499, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_scriptNetData", 0x49c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_phaseShiftFlags", 0x4a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_baseTakeDamage", 0x4a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_invulnerableToDamageCount", 0x4a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_passDamageToParent", 0x4ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_deathVelocity", 0x4b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastTitanFootstepDamageTime", 0x4bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMaxspeed", 0x4c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_visibilityFlags", 0x4c4, 1, 6, "VisibilityFlags", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnUser1", 0x4c8, 1, 22, "OnUser1", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDeath", 0x4f0, 1, 22, "OnDeath", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDestroy", 0x518, 1, 22, "OnDestroy", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_cellWidth", 0x540, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_cellBits", 0x544, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_cellX", 0x548, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_cellY", 0x54c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_cellZ", 0x550, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_localOrigin", 0x554, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_localAngles", 0x560, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecViewOffset", 0x56c, 1, 6, "view_ofs", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ListByClass", 0x578, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pPrevByClass", 0x580, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pNextByClass", 0x588, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iInitialTeamNum", 0x590, 1, 14, "TeamNum", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iTeamNum", 0x594, 1, 6, "teamnumber", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_teamMemberIndex", 0x598, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_squadID", 0x59c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_grade", 0x5a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ignorePredictedTriggerFlags", 0x5a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_passThroughFlags", 0x5a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_passThroughThickness", 0x5ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_passThroughDirection", 0x5b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_spawnflags", 0x5b4, 1, 6, "spawnflags", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flGravity", 0x5b8, 1, 6, "gravity", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_entityFadeDist", 0x5bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_dissolveEffectEntityHandle", 0x5c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fadeDist", 0x5c4, 1, 14, "fadedist", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iSignifierName", 0x5c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_collectedInvalidateFlags", 0x5d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_collectingInvalidateFlags", 0x5d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lagCompensationCounter", 0x5d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bLagCompensate", 0x5dc, 1, 6, "LagCompensate", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bNetworkQuantizeOriginAndAngles", 0x5dd, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bForcePurgeFixedupStrings", 0x5de, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_debugOverlays", 0x5e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pTimedOverlay", 0x5e8, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_ScriptScope", 0x5f0, 1, 0, nullptr, nullptr, nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_hScriptInstance", 0x610, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszScriptId", 0x618, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_bossPlayer", 0x620, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_usableType", 0x624, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_usablePriority", 0x628, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_usableDistanceOverride", 0x62c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_usableFOV", 0x630, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_usePromptSize", 0x634, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasDispatchedSpawn", 0x638, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDoDestroyCallback", 0x639, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDoPusherCallback", 0x63a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDoPreSpawnCallback", 0x63b, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDoOnSpawnedCallback", 0x63c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_spottedBeginTimes", 0x640, 128, 2, nullptr, nullptr, nullptr, nullptr, 512, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_spottedLatestTimes", 0x840, 128, 2, nullptr, nullptr, nullptr, nullptr, 512, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 29, "m_spottedByTeams", 0xa40, 4, 2, nullptr, nullptr, nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_minimapData", 0xa60, 1, 0, nullptr, nullptr, nullptr, nullptr, 88, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_shieldHealth", 0xab8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_shieldHealthMax", 0xabc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_firstChildEntityLink", 0xac0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_firstParentEntityLink", 0xac4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bIsSoundCodeControllerValueSet", 0xac8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSoundCodeControllerValue", 0xacc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_pusherWithChildrenRadius", 0xad0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_childPusherMoveHandlerCount", 0xad4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_inWater", 0xad8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_statusEffectPlugin", 0xae0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "InputSetTeam", 0x0, 1, 8, "SetTeam", nullptr, Input_140CFC7D0 },
        { 0, "InputKill", 0x0, 1, 8, "Kill", nullptr, Input_140CFBB70 },
        { 0, "InputKillHierarchy", 0x0, 1, 8, "KillHierarchy", nullptr, Input_140CFBC00 },
        { 5, "InputAlpha", 0x0, 1, 8, "Alpha", nullptr, Input_140CFBA30 },
        { 9, "InputColor", 0x0, 1, 8, "Color", nullptr, Input_140CFBA90 },
        { 0, "InputEnableDamageForces", 0x0, 1, 8, "EnableDamageForces", nullptr, Input_140CFBB50 },
        { 0, "InputDisableDamageForces", 0x0, 1, 8, "DisableDamageForces", nullptr, Input_140CFBB60 },
        { 0, "InputDisableDraw", 0x0, 1, 8, "DisableDraw", nullptr, Input_140D03430 },
        { 0, "InputEnableDraw", 0x0, 1, 8, "EnableDraw", nullptr, Input_140D03440 },
        { 2, "InputAddOutput", 0x0, 1, 8, "AddOutput", nullptr, Input_140D034B0 },
        { 2, "InputFireUser1", 0x0, 1, 8, "FireUser1", nullptr, Input_140D02B80 },
        { 2, "InputCallScriptFunction", 0x0, 1, 8, "CallScriptFunction", nullptr, Input_140D02BE0 },
        { 0, names.Get("SUB_Remove"), 0x0, 1, 32, nullptr, nullptr, Input_140E0FF80 },
        { 0, names.Get("SUB_DoNothing"), 0x0, 1, 32, nullptr, nullptr, Input_1401B3280 },
        { 0, names.Get("SUB_StartFadeOut"), 0x0, 1, 32, nullptr, nullptr, Input_140D03EE0 },
        { 0, names.Get("SUB_FadeOut"), 0x0, 1, 32, nullptr, nullptr, Input_140D04200 },
        { 0, names.Get("SUB_Vanish"), 0x0, 1, 32, nullptr, nullptr, Input_140D03FB0 },
        { 29, "m_realmsBitMask", 0xae8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_realmsTransmitMaskCached", 0xaf0, 1, 0, nullptr, nullptr, nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_realmsTransmitMaskCachedSerialNumber", 0xb00, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };

    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_141727070.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_141727070.fields = &fields[1];
    }
    else
    {
        g_Map_141727070.count = 1;
        g_Map_141727070.fields = fields;
    }
    return &g_Map_141727070;
}
}
