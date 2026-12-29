// Server server constants registration.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace ServerConstants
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
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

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

FORCEINLINE void RegEnumInline(SQVM* v, const char* name, s32 val)
{
    PushStringInline(v, name);
    PushIntInline(v, val);
    SQ_NewSlot_141064250(v, -3);
}

}
using namespace ServerConstants;

extern "C" void SQ_PushString_141061A50(SQVM*, const char*, int);
extern "C" void SQ_PushInteger_141061C70(SQVM*, int);
extern "C" void RegisterShakeConstants(SQVM*);
struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

// @decomp va=0x140e53030 symbol=RegisterServerConstants_140E53030 status=cleaned name=RegisterServerConstants subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterServerConstants_140E53030(ScriptVM* context)
{
    SQVM* vm = context->vm;
    RegEnumInline(vm, "MAX_HEALTH", 524287);
    RegEnumInline(vm, "HULL_HUMAN", 0);
    RegEnumInline(vm, "HULL_MEDIUM", 1);
    RegEnumInline(vm, "HULL_FLYING_VEHICLE", 2);
    RegEnumInline(vm, "HULL_SMALL", 3);
    RegEnumInline(vm, "HULL_TITAN", 4);
    RegEnumInline(vm, "HULL_GOLIATH", 5);
    RegEnumInline(vm, "HULL_PROWLER", 6);
    RegEnumInline(vm, "NPC_ALLOW_PATROL", 1);
    RegEnumInline(vm, "NPC_ALLOW_INVESTIGATE", 2);
    RegEnumInline(vm, "NPC_ALLOW_FLEE", 4);
    RegEnumInline(vm, "NPC_ALLOW_HAND_SIGNALS", 8);
    RegEnumInline(vm, "NPC_STAY_CLOSE_TO_SQUAD", 16);
    PushStringInline(vm, "NPC_ANIM_FOV");
    SQ_PushInteger_141061C70(vm, 64);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_ANIM_ADVANCE_CYCLE_EVERY_FRAME", -1);
    SQ_PushInteger_141061C70(vm, 128);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_LOOK_FOR_CORPSE", -1);
    SQ_PushInteger_141061C70(vm, 256);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_RAGDOLL_IMMEDIATE", -1);
    SQ_PushInteger_141061C70(vm, 1024);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_DIE_ON_ANY_DAMAGE", -1);
    SQ_PushInteger_141061C70(vm, 2048);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_AIM_DIRECT_AT_ENEMY", -1);
    SQ_PushInteger_141061C70(vm, 4096);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_MUTE_TEAMMATE", -1);
    SQ_PushInteger_141061C70(vm, 8192);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_LISTEN_TEAMMATE", -1);
    SQ_PushInteger_141061C70(vm, 16384);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_IGNORE_FRIENDLY_SOUND", -1);
    SQ_PushInteger_141061C70(vm, 32768);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NEW_ENEMY_FROM_SOUND", -1);
    SQ_PushInteger_141061C70(vm, 65536);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_TEAM_SPOTTED_ENEMY", -1);
    SQ_PushInteger_141061C70(vm, 131072);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_PAIN_IN_SCRIPTED_ANIM", -1);
    SQ_PushInteger_141061C70(vm, 262144);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_PAIN", -1);
    SQ_PushInteger_141061C70(vm, 524288);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_GESTURE_PAIN", -1);
    SQ_PushInteger_141061C70(vm, 1048576);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_CROUCH_COMBAT", -1);
    SQ_PushInteger_141061C70(vm, 8388608);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_IGNORE_ALL", -1);
    SQ_PushInteger_141061C70(vm, 2097152);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_DISABLE_SENSING", -1);
    SQ_PushInteger_141061C70(vm, 4194304);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_USE_SHOOTING_COVER", -1);
    SQ_PushInteger_141061C70(vm, 33554432);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_WEAPON_DROP", -1);
    SQ_PushInteger_141061C70(vm, 67108864);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_MOVING_PLATFORM_DEATH", -1);
    SQ_PushInteger_141061C70(vm, 134217728);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_COMPLETE_ASSAULT_ON_FOUND_ENEMY", -1);
    SQ_PushInteger_141061C70(vm, 268435456);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_WAIT_TILL_SEEN", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_FALL_TO_GROUND", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_ALLOW_SPAWN_SOLID", -1);
    SQ_PushInteger_141061C70(vm, 8);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_START_EFFICIENT", -1);
    SQ_PushInteger_141061C70(vm, 16);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_NO_AIMASSIST", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_FADE_CORPSE", -1);
    SQ_PushInteger_141061C70(vm, 512);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_TEMPLATE", -1);
    SQ_PushInteger_141061C70(vm, 2048);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_ALTCOLLISION", -1);
    SQ_PushInteger_141061C70(vm, 4096);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_NO_PLAYER_PUSHAWAY", -1);
    SQ_PushInteger_141061C70(vm, 16384);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_PHYSPROP_DEBRIS", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_TITAN_SOUL_NO_DOOMED_EVASSIVE_COMBAT", -1);
    SQ_PushInteger_141061C70(vm, 65536);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_IGNORE_CLUSTER_DANGER_TIME", -1);
    SQ_PushInteger_141061C70(vm, -2147483647);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_FOLLOW_SAFE_PATHS", -1);
    SQ_PushInteger_141061C70(vm, -2147483646);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_PREFER_SPRINT", -1);
    SQ_PushInteger_141061C70(vm, -2147483644);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_WALK_ALWAYS", -1);
    SQ_PushInteger_141061C70(vm, -2147483640);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_WALK_NONCOMBAT", -1);
    SQ_PushInteger_141061C70(vm, -2147483632);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_DISABLE_MOVE_TRANSITIONS", -1);
    SQ_PushInteger_141061C70(vm, -2147483520);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_DISABLE_ARRIVALS", -1);
    SQ_PushInteger_141061C70(vm, -2147483392);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_SQUAD_PRIORITY_CHASER", -1);
    SQ_PushInteger_141061C70(vm, -2147482624);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_DISABLE_DANGEROUS_AREA_DISPLACEMENT", -1);
    SQ_PushInteger_141061C70(vm, -2147481600);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SQUAD_MODE_NONE", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SQUAD_MODE_ASSIGN_NODES", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SQUAD_MODE_MULTIPRONGED_ATTACK", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_MOVE_TRAVERSE", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_MOVE_SHOOT", -1);
    SQ_PushInteger_141061C70(vm, 128);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_TURN_HEAD", -1);
    SQ_PushInteger_141061C70(vm, 1024);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_WEAPON_RANGE_ATTACK1", -1);
    SQ_PushInteger_141061C70(vm, 2048);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_INNATE_MELEE_ATTACK1", -1);
    SQ_PushInteger_141061C70(vm, 8192);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_INNATE_MELEE_ATTACK2", -1);
    SQ_PushInteger_141061C70(vm, 16384);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_SYNCED_MELEE_ATTACK", -1);
    SQ_PushInteger_141061C70(vm, 32768);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_INITIATE_SYNCED_MELEE", -1);
    SQ_PushInteger_141061C70(vm, 65536);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_NO_HIT_PLAYER", -1);
    SQ_PushInteger_141061C70(vm, 524288);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_NO_HIT_SQUADMATES", -1);
    SQ_PushInteger_141061C70(vm, 1048576);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_AIM_GUN", -1);
    SQ_PushInteger_141061C70(vm, 2097152);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ACT_MODIFIER_STAGGER", -1);
    SQ_PushInteger_141061C70(vm, 6);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ACT_MODIFIER_CRAWL", -1);
    SQ_PushInteger_141061C70(vm, 7);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ACT_MODIFIER_ONEHANDED", -1);
    SQ_PushInteger_141061C70(vm, 10);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ACT_MODIFIER_UNARMED", -1);
    SQ_PushInteger_141061C70(vm, 13);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_DEFAULT_SIZE", -1);
    SQ_PushInteger_141061C70(vm, -1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_NONE", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_PILOTS", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_TITANS", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_ALL_CLASSES", -1);
    SQ_PushInteger_141061C70(vm, 3);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_OWNER", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_TEAMMATES", -1);
    SQ_PushInteger_141061C70(vm, 8);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_ENEMIES", -1);
    SQ_PushInteger_141061C70(vm, 16);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_FORCE_PILOT_DIRECT", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_FORCE_TITAN_DIRECT", -1);
    SQ_PushInteger_141061C70(vm, 64);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_FORCE_DIRECT", -1);
    SQ_PushInteger_141061C70(vm, 128);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_NO_FOV_REQUIREMENTS", -1);
    SQ_PushInteger_141061C70(vm, 256);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_HINT_ONLY", -1);
    SQ_PushInteger_141061C70(vm, 512);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_DISABLE_DISEMBARK", -1);
    SQ_PushInteger_141061C70(vm, 1024);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_CUSTOM_HINTS", -1);
    SQ_PushInteger_141061C70(vm, 2048);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_ALL_TEAMS", -1);
    SQ_PushInteger_141061C70(vm, 24);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_ALL", -1);
    SQ_PushInteger_141061C70(vm, 27);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_USE_DISTANCE_OVERRIDE", -1);
    SQ_PushInteger_141061C70(vm, 8192);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_USE_COLLISION_ORIGIN", -1);
    SQ_PushInteger_141061C70(vm, 16384);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_USE_VERTICAL_LINE", -1);
    SQ_PushInteger_141061C70(vm, 32768);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_SHRINK_USEABLE_BOX", -1);
    SQ_PushInteger_141061C70(vm, 65536);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_HIGH_DETAIL_TRACE", -1);
    SQ_PushInteger_141061C70(vm, 131072);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BLOCK_CONTINUOUS_USE", -1);
    SQ_PushInteger_141061C70(vm, 262144);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_HORIZONTAL_FOV", -1);
    SQ_PushInteger_141061C70(vm, 524288);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_CAN_USE_OVERRIDE", -1);
    SQ_PushInteger_141061C70(vm, 1048576);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VEHICLE_NONE", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VEHICLE_DROP_POD", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VEHICLE_FLYING_CAMERA", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_PRIORITY_NO_THREAT", -1);
    SQ_PushInteger_141061C70(vm, -1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_AP_FLAG_NONE", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_AP_FLAG_TITAN_ONLY", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_AP_FLAG_BIG_AI_ADD_EXTRA", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_AP_FLAG_TICKS_ADD_EXTRA", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_SENTRY_TURRET_STARTINACTIVE", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_SENTRY_TURRET_DUMBFIREMODE", -1);
    SQ_PushInteger_141061C70(vm, 64);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ENTITY_HEAL_RESOURCE_INVALID", -1);
    SQ_PushInteger_141061C70(vm, -1);
    SQ_NewSlot_141064250(vm, -3);
    RegisterShakeConstants(vm);
}
