// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

struct DifficultyOwner
{
    u8 pad00[0x5a6c];
    s32 m_iDifficulty; // +0x5a6c
    u8 pad5A70[0xd0];
    s32 m_iType;       // +0x5b40
};

struct DifficultyWrapper
{
    u8 pad00[0x08];
    DifficultyOwner* owner; // +0x08
    u8 pad10[0x0c];
    float overrideVal;      // +0x1c
};

struct EngageInfo
{
    byte reserved[0x28];
    float expireTime;
};

struct EngageGlobals
{
    byte reserved[0x10];
    float curtime;
};

struct EngageNPC
{
    byte reserved[0x5b48];
    DifficultyWrapper* difficulty;
    byte padding[0x3fc];
    float nextTime;
};

extern "C" byte* g_pNpcTypeTable_165E4B850;
extern "C" EngageGlobals* g_globals_14D4EC368;
extern "C" float EnemyDistance_140E93E20(EngageNPC*, void*);
extern "C" bool Engage_CheckLOS_140CA1580(DifficultyWrapper*, void*);

// @decomp va=0x140ca3140 symbol=CAI_GetDifficultyFloat_140CA3140 linkage=internal caller=CAI_ShouldEngageTarget status=cleaned name=CAI_GetDifficultyFloat subsys=server_and_world
DECOMP_NOINLINE float CAI_GetDifficultyFloat_140CA3140(DifficultyWrapper* self)
{
    if (self->overrideVal < 0.0f)
    {
        DifficultyOwner* owner = self->owner;
        s32 diff = owner->m_iDifficulty;
        if (diff < 1)
            diff = 1;
        else if (diff > 3)
            diff = 3;

        s32 offset;
        switch (diff)
        {
        case 1:
            offset = 0xa1c;
            break;
        case 2:
            offset = 0xa20;
            break;
        case 3:
            offset = 0xa24;
            break;
        default:
            offset = 0xa1c;
            break;
        }

        u8* entry = g_pNpcTypeTable_165E4B850 + static_cast<s64>(owner->m_iType) * 0x1e10;
        return *reinterpret_cast<float*>(entry + offset);
    }
    return self->overrideVal;
}

// @decomp va=0x140e9a5e0 symbol=CAI_ShouldEngageTarget status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_ShouldEngageTarget(EngageNPC* self, void* target, const EngageInfo* info, bool cooldown)
{
    auto* difficulty = self->difficulty;
    const float distance = EnemyDistance_140E93E20(self, target);
    const float range = CAI_GetDifficultyFloat_140CA3140(difficulty);
    if (distance > range)
        return false;

    const auto* globals = g_globals_14D4EC368;
    return (cooldown && self->nextTime > globals->curtime)
        || (info->expireTime + 2.5f > globals->curtime && Engage_CheckLOS_140CA1580(self->difficulty, target));
}
