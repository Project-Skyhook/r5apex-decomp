// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Position { float x, y, z; };
struct Frame { byte prefix[0x10]; float time; };
struct Range { byte prefix[0x68]; float distance; };
struct Squad
{
    byte prefix[0x50];
    int count;
    byte beforeTime[0xcc - 0x54];
    float time;
};
struct Actor
{
    struct Methods
    {
        void* prefix[0xcd8 / 8];
        int (*FindSlot)(Actor*, void*);
    }* methods;
    byte beforeConditions[0x5a34 - 8];
    unsigned conditions, extra, flags;
    byte beforeState[0x5a6c - 0x5a40];
    int state;
    byte beforeMovement[0x5bfc - 0x5a70];
    byte movement;
    byte beforeSquad[0x5dd0 - 0x5bfd];
    Squad* squad;
};
struct Behavior
{
    void* methods;
    Actor* owner;
    byte beforeActive[0xb2 - 16];
    bool active;
};
extern "C" Frame* g_Frame_14D4EC368;
extern "C" Range* g_AssaultRange_1423A35C8;
extern "C" bool CheckAssaultNavigationWindow(Behavior*);
extern "C" const Position& Center_140CA4600(Squad*);
extern "C" const Position& Entity_AbsOrigin(Actor*);
extern "C" void AI_ReleaseSlot_140EC8D90(Actor*, float);
extern "C" void* Target_140EE0210(Behavior*);
extern "C" bool AcquireSlot_140EDB3F0(Actor*, void*, int);
extern "C" bool Blocked_140EE12F0(Behavior*);
extern "C" bool Ready_140EE0060(Behavior*);
}

// @decomp va=0x140ee14d0 symbol=SelectAssaultSchedule_140EE14D0 status=cleaned name=SelectAssaultSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectAssaultSchedule_140EE14D0(Behavior* behavior)
{
    bool inRange = CheckAssaultNavigationWindow(behavior);
    if (inRange && (byte(behavior->owner->extra >> 28) & 1))
        return 129;
    Actor* actor = behavior->owner;
    if (byte(actor->conditions >> 22) & 1)
        return 47;
    if (byte(actor->conditions >> 23) & 1)
        return 48;
    if (byte(actor->conditions >> 4) & 1)
        return 59;
    if ((actor->flags & 1) && actor->state == 3)
        return 0;
    if ((byte(actor->extra >> 6) & 1) || behavior->active)
        return 0;

    if (inRange && (actor->movement & 16))
    {
        Squad* squad = actor->squad;
        if (squad && squad->count > 1 && g_Frame_14D4EC368->time - squad->time < 5.0f)
        {
            const Position& center = Center_140CA4600(squad);
            const float distance = g_AssaultRange_1423A35C8->distance;
            const Position& pos = Entity_AbsOrigin(actor);
            float dx = pos.x - center.x, dy = pos.y - center.y, dz = pos.z - center.z;
            if (dy * dy + dx * dx + dz * dz < distance * distance)
                return 0;
        }
    }
    AI_ReleaseSlot_140EC8D90(actor, 0.0f);
    void* target = Target_140EE0210(behavior);
    int slot = actor->methods->FindSlot(actor, target);
    if (!slot || !AcquireSlot_140EDB3F0(actor, target, slot) || Blocked_140EE12F0(behavior))
        return 0;
    if (Ready_140EE0060(behavior))
        return 128;
    return actor->state == 1 ? 127 : 126;
}

