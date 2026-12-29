// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from an2_navigation_goal.cpp ---
namespace src_u0 {
// Server AI select navigation goal schedule.

namespace
{
struct Navigator
{
    byte pad[0x18];
    unsigned mode;
};
struct NavigationQuery
{
    byte pad[0x30];
    void* query;
};
struct NPC
{
    byte base[0x5a34];
    volatile unsigned conditions;
    byte navState[0x5c28 - 0x5a38];
    Navigator* navigator;
    byte pad[8];
    NavigationQuery* navigationQuery;
    byte goalState[0x5d70 - 0x5c40];
    void* goal;
    byte timedState[0x5db8 - 0x5d78];
    volatile float deadline;
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Globals* g_AI_NavigationGlobals;

// @decomp va=0x140edb090 symbol=SelectNavigationGoalSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectNavigationGoalSchedule(NPC* self)
{
    if (static_cast<byte>(self->conditions >> 27) & 1)
    {
        self->deadline = g_AI_NavigationGlobals->time + 10.0f;
        const unsigned conditions = self->conditions;
        if (!(static_cast<byte>(conditions >> 25) & 1) &&
            (static_cast<byte>(conditions >> 6) & 1) &&
            self->goal && self->navigationQuery->query && ((1u << self->navigator->mode) & 0xe1))
        {
            return 66;
        }
    }
    return 0;
}
} // namespace src_u0

// --- Merged from an2_navigation_group_schedule.cpp ---
namespace src_u1 {
// Server AI select navigation group schedule.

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
} // namespace src_u1

// --- Merged from an2_navigation_queries.cpp ---
namespace src_u2 {
// Server AI select and set schedule, select timed navigation schedule, and init navigation bounds.

namespace
{
struct Schedule
{
    byte pad[0xb8];
};
struct Navigator
{
    byte pad[0x158];
    byte flags;
};
struct NPC
{
    struct Methods
    {
        void* slots[400];
        int (*SelectSchedule)(NPC*);
    }* methods;
    byte base[0x59d4 - 8];
    float deadline;
    byte state[0x5a3c - 0x59d8];
    unsigned conditionWord;
    byte pad[0x5c28 - 0x5a40];
    Navigator* navigator;
};
struct Globals
{
    byte pad[0x10];
    float time;
};
struct Vector
{
    float x, y, z;
};
struct NavigationBounds
{
    unsigned entity;
    unsigned flags;
    Vector minimum;
};
}

extern "C" Globals* g_AI_Globals;
extern "C" Schedule g_AI_Schedules[];
extern "C" const Vector g_InvalidNavigationPoint;
extern "C" void SetSchedule_140EC7720(NPC*, Schedule*);

// @decomp va=0x140ec76e0 symbol=SelectAndSetSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SelectAndSetSchedule(NPC* self)
{
    Schedule* schedule = &g_AI_Schedules[self->methods->SelectSchedule(self)];
    if (schedule)
    {
        SetSchedule_140EC7720(self, schedule);
        return true;
    }
    return false;
}

// @decomp va=0x140edc560 symbol=SelectTimedNavigationSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectTimedNavigationSchedule(NPC* self)
{
    if (!(self->navigator->flags & 1) && (static_cast<byte>(self->conditionWord >> 7) & 1))
    {
        self->deadline = g_AI_Globals->time + 25.0f;
        return 102;
    }
    return 0;
}

// @decomp va=0x140ec12e0 symbol=InitNavigationBounds status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE NavigationBounds* InitNavigationBounds(NavigationBounds* self)
{
    self->entity = 0;
    self->flags = 0;
    self->minimum.x = g_InvalidNavigationPoint.x;
    self->minimum.y = g_InvalidNavigationPoint.y;
    self->minimum.z = g_InvalidNavigationPoint.z;
    return self;
}
} // namespace src_u2

// --- Merged from an2_navigation_transition.cpp ---
namespace src_u3 {
// Server AI can use navigation transition.

namespace
{
struct Schedule
{
    int identifier;
};
struct NPC
{
    byte base[0x5980];
    Schedule* schedule;
    byte state[0x5bfc - 0x5988];
    unsigned flags;
    byte transitionState[0x5f30 - 0x5c00];
    void* transition;
};
}

// @decomp va=0x140ec09c0 symbol=CanUseNavigationTransition status=cleaned name=CanUseNavigationTransition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanUseNavigationTransition(const NPC* self)
{
    if (!(self->flags & 0x2000000))
        return false;
    if (!self->transition)
        return false;
    if (self->schedule && self->schedule->identifier == 103)
        return false;
    return true;
}
} // namespace src_u3

// --- Merged from an2_next_schedule_large.cpp ---
namespace src_u4 {
// Server AI select next schedule.

namespace
{
struct Schedule
{
    int id;
};
struct NPC
{
    byte base[0x5980];
    Schedule* current;
    byte pad0[0x5a34 - 0x5988];
    unsigned conditions[2];
    byte pad1[0x5cd8 - 0x5a3c];
    byte flags[4];
    byte pad2[0x6a68 - 0x5cdc];
    int stage;
    int attempts, repeats;
    int attemptLimit, repeatLimit;

    bool IsSchedule(int id) const
    {
        return current && current->id == id;
    }
};
}

// @decomp va=0x140ef3fa0 symbol=SelectNextSchedule_140EF3FA0 status=cleaned name=SelectNextSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectNextSchedule_140EF3FA0(NPC* npc)
{
    switch (npc->stage)
    {
    case 0:
        if (npc->IsSchedule(45))
        {
            static_cast<volatile NPC*>(npc)->stage = 1;
            npc->attempts = 0;
            npc->repeats = 0;
            return 41;
        }
        break;
    case 1:
        if (npc->IsSchedule(41) && !(npc->flags[0] & 64))
        {
            npc->stage = 2;
            return 42;
        }
        if (++npc->attempts < npc->attemptLimit)
            return 41;
        break;
    case 2:
        if (npc->IsSchedule(42))
        {
            npc->stage = 3;
            return 43;
        }
        break;
    case 3:
        if (!(reinterpret_cast<byte*>(npc->conditions)[6] & 1) && npc->IsSchedule(43))
        {
            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(npc->conditions[0] >> 20)) & 1)
            {
                npc->stage = 4;
                return 52;
            }
            return 43;
        }
        break;
    case 4:
        if (++npc->repeats < npc->repeatLimit && npc->IsSchedule(52))
        {
            npc->stage = 3;
            return 43;
        }
        break;
    }
    npc->stage = 0;
    return 0;
}
} // namespace src_u4

// --- Merged from an2_node_and_animation.cpp ---
namespace src_u5 {
// Server AI get navigation target node and select animation reset schedule.

namespace
{
struct Node
{
    byte pad[0x4c];
};
struct Tile
{
    byte base[0x58];
    Node* nodes;
    byte pad[0x20];
};
struct NavMesh
{
    byte base[16];
    Tile* tiles;
    byte pad[0x84 - 0x18];
    unsigned tileBits;
    unsigned nodeBits;
};
struct NavigationQuery
{
    byte base[0x30];
    NavMesh* mesh;
};
struct Navigator
{
    byte base[0x18];
    unsigned mode;
};
struct NPC
{
    byte base[0x5b8];
    float animationRate;
    byte animationState[0xdc0 - 0x5bc];
    bool holdAnimation;
    byte pad[0x5a38 - 0xdc1];
    unsigned conditions;
    byte scheduleState[0x5a6c - 0x5a3c];
    int state;
    byte navState[0x5c28 - 0x5a70];
    Navigator* navigator;
    byte queryState[8];
    NavigationQuery* query;
    byte targetState[0x5fd8 - 0x5c40];
    unsigned target;
};
}
extern "C" void UpdateAnimation_140BCF0E0(NPC*, int);

// @decomp va=0x140ec09f0 symbol=GetNavigationTargetNode status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Node* GetNavigationTargetNode(NPC* self)
{
    const unsigned target = self->target;
    if (target)
    {
        const NavMesh* mesh = self->query->mesh;
        if (mesh && ((1u << self->navigator->mode) & 0xe1))
        {
            const unsigned nodeBits = mesh->nodeBits;
            const u64 tile = (u64{target} >> static_cast<byte>(nodeBits)) & ((1u << mesh->tileBits) - 1);
            const u64 node = u64{target} & ((1u << nodeBits) - 1);
            return &mesh->tiles[tile].nodes[node];
        }
    }
    return nullptr;
}

// @decomp va=0x140ed6770 symbol=SelectAnimationResetSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectAnimationResetSchedule(NPC* self)
{
    if (!(static_cast<byte>(self->conditions >> 26) & 1))
        return 0;
    const int state = self->state;
    if (state == 7 || (state == 6 && self->holdAnimation) || state == 4)
        return 0;

    self->animationRate = 1.0f;
    UpdateAnimation_140BCF0E0(self, 0);
    return 75;
}
} // namespace src_u5
