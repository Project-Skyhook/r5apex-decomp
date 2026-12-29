// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct NPC;
struct Group
{
    byte base[0x10];
    unsigned leader;
    byte memberState[0x50 - 0x14];
    union
    {
        int memberCount;
        int64 memberCountWide;
    };
};
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        NPC* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x5a34 - 8];
    unsigned conditions;
    byte flagState[0x5bfc - 0x5a38];
    byte flags;
    byte enemyState[0x5cd0 - 0x5bfd];
    void* enemyMemory;
    byte groupState[0x5dd0 - 0x5cd8];
    Group* group;
    byte modeState[0x6a88 - 0x5dd8];
    int combatMode;
};
struct EntityInfo
{
    NPC* entity;
    unsigned serial;
    byte pad[0x24];
};
struct FrameState
{
    byte base[0x10];
    float time;
};
}

extern "C" EntityInfo g_Entities_14241F1A8[];
extern FrameState* gpGlobals_14D4EC368;
extern "C" int SelectNewEnemySignal_140EDB920(NPC*);
extern "C" __declspec(noalias) bool AI_GetContactTime_140F031B0(void*, NPC*, float*);
extern "C" bool TrySetBehaviorEvent_140EDD150(NPC*, int, int);
extern "C" int SelectCombatantCombatSchedule_140EF38E0(NPC*);

static FORCEINLINE NPC* ResolveTarget(unsigned handle)
{
    if (handle != 0xffffffffu)
    {
        const unsigned index = static_cast<unsigned short>(handle);
        const EntityInfo& entry = g_Entities_14241F1A8[index];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

static DECOMP_NOINLINE NPC* Server_GetFirstHandleEntity(const Group* group)
{
    return group->memberCountWide > 0 ? ResolveTarget(group->leader) : nullptr;
}

static FORCEINLINE bool TrySetGroupCondition(NPC* self)
{
    const int event = 1;
    return TrySetBehaviorEvent_140EDD150(self, event, event + 2);
}

// @decomp va=0x140ef3b50 symbol=SelectCombatantGroupSignal status=cleaned name=SelectCombatantGroupSignal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectCombatantGroupSignal(NPC* self)
{
    NPC* enemy = self->methods->GetEnemy(self);
    if (!(static_cast<byte>(self->conditions >> 30) & 1) || !enemy)
        return 0;
    if (!self->group)
        return 0;

    if (const int selected = SelectNewEnemySignal_140EDB920(self))
        return selected;

    float seenTime;
    bool recent = false;
    if (AI_GetContactTime_140F031B0(self->enemyMemory, enemy, &seenTime))
        recent = 3.0f > gpGlobals_14D4EC368->time - seenTime;

    Group* group = self->group;
    if ((group->memberCountWide > 0 ? ResolveTarget(group->leader) : nullptr) != self)
    {
        if (!Server_GetFirstHandleEntity(group) || [&]()
        {
            NPC* first = Server_GetFirstHandleEntity(group);
            return first->methods->GetEnemy(first) == enemy;
        }())
        {
            if (self->combatMode == 3)
            {
                if ((static_cast<byte>(self->conditions >> 20) & 1) && !recent && TrySetGroupCondition(self))
                    return 52;
                return SelectCombatantCombatSchedule_140EF38E0(self);
            }
            if (!recent && TrySetGroupCondition(self))
                return SelectCombatantCombatSchedule_140EF38E0(self);
            if ((self->flags & 0x10) && self->group && self->group->memberCount > 1)
                return 12;
            return 0;
        }
    }
    if ((static_cast<byte>(self->conditions >> 20) & 1) && TrySetGroupCondition(self))
        return 52;
    return 0;
}


