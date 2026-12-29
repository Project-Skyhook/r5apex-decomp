// Source Engine: Sorts combat target pointers by distance comparator.
#include "tier0/platform.h"
#include <algorithm>

namespace CombatOrder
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

    FORCEINLINE Target* Parent()
    {
        if (parent == ~0u)
            return nullptr;
        const Entry& item = g_EntityList_141F33F58[parent & 0xffff];
        return item.serial == (parent >> 16) ? item.entity : nullptr;
    }
    FORCEINLINE Target* Root()
    {
        Target* root = this;
        while (Target* next = root->Parent())
            root = next;
        return root;
    }
};

struct ByDistance
{
    Vec3 origin;

    FORCEINLINE float DistanceSquared(Target* target) const
    {
        Vec3 tmp;
        const Vec3& p = *target->vtable->Position(target, &tmp);
        float x = p.x - origin.x;
        float y = p.y - origin.y;
        float z = p.z - origin.z;
        return x*x + y*y + z*z;
    }

    bool operator()(Target* a, Target* b) const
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

        float firstDistance = DistanceSquared(a);
        float secondDistance = DistanceSquared(b);
        return firstDistance < secondDistance;
    }
};
}
using namespace CombatOrder;
using DistancePredicate = std::_Ref_fn<ByDistance>;

// @decomp va=0x140a1dd20 symbol=??$_Sort_unchecked@PEAPEAUTarget@CombatOrder@@U?$_Ref_fn@UByDistance@CombatOrder@@@std@@@std@@YAXPEAPEAUTarget@CombatOrder@@0_JU?$_Ref_fn@UByDistance@CombatOrder@@@0@@Z status=cleaned name=CombatOrder::SortTargetsByDistance subsys=weapons_and_combat
template void std::_Sort_unchecked(Target**, Target**, ptrdiff_t, DistancePredicate);
