#include <cstring>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Goal { byte prefix[0xf8]; int type; };
struct Navigator { byte prefix[0x40]; Goal* goal; };
struct Actor;
struct Entry { Actor* actor; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Actor* get() const
    {
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(value)) == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? entry.actor : nullptr;
    }
};
struct Squad
{
    byte prefix[0x10];
    Handle members[16];
    s64 count;
};
struct Actor
{
    struct Methods
    {
        void* prefix[0x3f8 / 8];
        Actor* (*Enemy)(Actor*);
        void* beforeGoal[(0xd50-0x400)/8];
        const Vector& (*GoalPosition)(Actor*);
        void* beforeActive[(0xdf8-0xd58)/8];
        bool (*Active)(Actor*);
    }* methods;
    byte prefix[0x230-8];
    unsigned flags;
    byte beforePosition[0x450-0x234];
    Vector position;
    byte beforeNav[0x5c28-0x45c];
    Navigator* nav;
    byte beforeSquad[0x5dd0-0x5c30];
    Squad* squad;
    byte beforeAssignment[0x5de4-0x5dd8];
    int assignment;
};
extern "C" void Update_140D00790(Actor*);
extern "C" float GoalDistance_140F0FAE0(Navigator*, int);

static FORCEINLINE float Distance(const Vector& a, const Vector& b)
{
    float x = a.x-b.x, y = a.y-b.y, z = a.z-b.z;
    return y*y + x*x + z*z;
}
}

static FORCEINLINE Actor* NextMember(Squad* squad, int& index)
{
    s64 old = index;
    index = int(_mm_cvtsi128_si64(_mm_cvtsi64_si128(old))) + 1;
    if (old + 1 >= squad->count)
        return nullptr;
    return (&squad->members[1])[_mm_cvtsi128_si64(_mm_cvtsi64_si128(old))].get();
}

// @decomp va=0x140ef36b0 symbol=CheckSquadDistance_140EF36B0 status=cleaned name=CheckSquadDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckSquadDistance_140EF36B0(Actor* actor)
{
    Squad* squad = actor->squad;
    Actor* enemy = actor->methods->Enemy(actor);
    const Vector& goal = actor->methods->GoalPosition(actor);
    if (byte(actor->flags >> 11) & 1)
        Update_140D00790(actor);
    float distance = Distance(goal, actor->position);
    float limit;
    if (distance > 250000.f)
        limit = distance;
    else
    {
        _ReadBarrier();
        limit = 250000.f;
    }

    struct { int current, reserved; } index;
    const s64 initial = 0;
    memcpy(&index, &initial, sizeof(index));
    if (squad->count <= initial)
        goto success;
    {
        Actor* member = squad->members[0].get();
        _ReadBarrier();
        for (; member; member = NextMember(squad, index.current))
        {
            if (member == actor || member->methods->Enemy(member) != enemy)
                continue;
            if (member->assignment != 1 && !member->methods->Active(member))
                continue;
            float value;
            if (member->nav->goal->type)
            {
                float range = GoalDistance_140F0FAE0(member->nav, 0);
                value = range*range;
            }
            else
            {
                if (byte(member->flags >> 11) & 1)
                    Update_140D00790(member);
                value = Distance(member->methods->GoalPosition(member), member->position);
            }
            if (value < limit * 4.f)
                return false;
        }
    }
success:
    return true;
}
