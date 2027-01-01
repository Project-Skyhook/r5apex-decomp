#include <algorithm>
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace CombatInsertionOrder
{
struct Vec3 { float x, y, z; };
struct Target;
struct Entry
{
    Target* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_EntityList_141F33F58[];

struct Info
{
    byte pad[0x1764];
    int type;
};

struct VTable
{
    void* reserved[78];
    const Vec3* (*Position)(Target*, Vec3*);
    void* slots[90];
    Info* (*GetInfo)(Target*);
};

struct Target
{
    VTable* vtable;
    byte pad[0x110];
    unsigned parent;

    static FORCEINLINE Target* LookupValid(unsigned handle)
    {
        const Entry& entry = g_EntityList_141F33F58[static_cast<u16>(handle)];
        return PointerOps::ThroughCarry((entry.serial == (handle >> 16) ? entry.entity : nullptr));
    }

    FORCEINLINE Target* Root()
    {
        Target* root = this;
        unsigned handle = root->parent;
        if (handle != ~0u)
        {
            for (Target* next = LookupValid(handle); next; next = LookupValid(handle))
            {
                handle = next->parent;
                root = next;
                if (handle == ~0u)
                    break;
            }
        }
        return root;
    }
};

struct ByDistance
{
    Vec3 origin;

    FORCEINLINE Vec3 Delta(Target* target, Vec3* tmp) const
    {
        const Vec3& p = *target->vtable->Position(target, tmp);
        float x = p.x - origin.x;
        float y = p.y - origin.y;
        float z = p.z - origin.z;
        return {x, y, z};
    }

    FORCEINLINE bool Before(Target* a, Target* b, Vec3* firstPosition, Vec3* secondPosition) const
    {
        Target* root = a->Root();
        if (root && root == b->Root())
        {
            Info* first = a->vtable->GetInfo(a);
            if (first && first->type == 2)
                return true;
            Info* second = b->vtable->GetInfo(b);
            if (second && second->type == 2)
                return false;
        }

        const Vec3 av = Delta(a, firstPosition);
        const Vec3 bv = Delta(b, secondPosition);
        const float aDistance = av.x * av.x + av.y * av.y + av.z * av.z;
        const float bDistance = bv.x * bv.x + bv.y * bv.y + bv.z * bv.z;
        return aDistance < bDistance;
    }
};

struct Predicate { ByDistance& order; };
static_assert(sizeof(Entry) == 0x20, "Entity entry stride");
static_assert(offsetof(Target, parent) == 0x118, "Parent handle offset");
static_assert(offsetof(VTable, Position) == 0x270, "Position accessor offset");
static_assert(offsetof(VTable, GetInfo) == 0x548, "Information accessor offset");

// @decomp va=0x140a20fd0 symbol=SortCombatTargets_140A20FD0 status=cleaned name=SortCombatTargets subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SortCombatTargets_140A20FD0(Target** first, Target** last, Predicate predicate)
{
    // The caller supplies live targets with stable parent chains during the sort.
    Vec3 positions[4];
    if (first == last)
        return;
    for (Target** next = first; ++next != last; )
    {
        Target** hole = next;
        Target* candidate = *next;
        if (predicate.order.Before(candidate, *first, &positions[0], &positions[1]))
        {
            std::move_backward(first, next, next + 1);
            *first = candidate;
        }
        else
        {
            // The first target stops the scan for this candidate.
            for (Target** scan = PointerOps::ThroughCarry(hole);
                 predicate.order.Before(candidate, *--scan, &positions[2], &positions[3]);
                 hole = scan)
                *hole = *scan;
            *hole = candidate;
        }
    }
}
}
