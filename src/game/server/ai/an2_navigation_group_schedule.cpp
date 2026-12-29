// Server AI select navigation group schedule.
#include "tier0/platform.h"

struct AN2FrameState
{
    byte base[0x10];
    float time;
};

namespace
{
struct NPC;
struct Position
{
    float x, y, z;
};
struct Behavior
{
    byte base[0x4c];
    int active;
};
struct Navigator
{
    byte base[0x158];
    byte flags;
};
struct Group
{
    byte base[0x10];
    unsigned leader;
    byte members[0x50 - 0x14];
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
        void* (*GetEnemy)(NPC*);
        void* more[(0xc80 - 0x400) / 8];
        int (*TranslateSchedule)(NPC*, int);
    }* methods;
    byte base[0x59c0 - 8];
    int alternateSchedule;
    byte cooldown[0x59d4 - 0x59c4];
    float navigationTime;
    byte behaviorState[0x5a08 - 0x59d8];
    Behavior* behavior;
    byte conditions[0x5a34 - 0x5a10];
    unsigned primaryConditions;
    unsigned secondaryConditions;
    unsigned extraConditions;
    byte flagsState[0x5bfc - 0x5a40];
    byte flags;
    byte navigationState[0x5c28 - 0x5bfd];
    Navigator* navigator;
    byte groupState[0x5dd0 - 0x5c30];
    Group* group;
};
struct EntityInfo
{
    NPC* entity;
    unsigned serial;
    byte pad[0x24];
};
struct Settings
{
    byte base[0x68];
    float groupDistance;
};
}
extern "C" EntityInfo g_AI_EntityList[];
extern Settings* g_navigationGroupSettings;
extern AN2FrameState* g_navigationGroupFrame;
extern "C" bool FindGroupPosition_140EDD6D0(NPC*, Position*);
extern "C" const Position* GetPosition_140B38600(NPC*);
extern "C" bool CAI_CanUseBehaviorMove_AT(byte*);

static FORCEINLINE NPC* ResolveTarget(unsigned id)
{
    if (id != 0xffffffffu)
    {
        const unsigned index = static_cast<unsigned short>(id);
        const EntityInfo& entry = g_AI_EntityList[index];
        if (entry.serial == id >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x140edc780 symbol=SelectNavigationGroupSchedule status=cleaned name=SelectNavigationGroupSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectNavigationGroupSchedule(NPC* self, int requestedSchedule)
{
    int alternate = self->alternateSchedule;
    if (alternate)
        return alternate;

    if (requestedSchedule == 40 && self->methods->GetEnemy(self))
    {
        Group* group;
        if ((self->flags & 0x10) && (group = self->group) && group->memberCount > 1 && (group->memberCountWide > 0 ? ResolveTarget(group->leader) : nullptr) != self)
        {
            Position goal;
            if (FindGroupPosition_140EDD6D0(self, &goal))
            {
                const float range = g_navigationGroupSettings->groupDistance;
                const Position* position = GetPosition_140B38600(self);
                const float x = position->x - goal.x;
                const float y = position->y - goal.y;
                const float z = position->z - goal.z;
                if (y * y + x * x + z * z > range * range)
                    return 38;
            }
        }
        else if (self->behavior && self->behavior->active)
        {
            if (static_cast<byte>(self->primaryConditions >> 6) & 1)
                alternate = self->methods->TranslateSchedule(self, 29);
            else if (CAI_CanUseBehaviorMove_AT(reinterpret_cast<byte*>(self)))
                alternate = self->methods->TranslateSchedule(self, 73);
            if (alternate)
                return alternate;
        }
    }

    if (!(self->navigator->flags & 1) && (static_cast<byte>(self->extraConditions >> 7) & 1))
    {
        self->navigationTime = g_navigationGroupFrame->time + 25.0f;
        return 102;
    }
    return 0;
}






