// Source Engine: Combat target distance-ordering heap construction and push helpers.
#include "tier0/platform.h"
#include <algorithm>

namespace CombatOrder
{
struct Vec3
{
    float x, y, z;
    FORCEINLINE Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    FORCEINLINE float LengthSqr() const { return x * x + y * y + z * z; }
};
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

    static FORCEINLINE Target* Resolve(unsigned h)
    {
        if (h == ~0u) return nullptr;
        const Entry& item = g_EntityList_141F33F58[static_cast<unsigned short>(h)];
        if (item.serial == (h >> 16)) return item.entity;
        return nullptr;
    }
    FORCEINLINE Target* Parent() { return Resolve(parent); }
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

    FORCEINLINE float DistanceSquared(Target* target, Vec3* tmp) const
    {
        const Vec3& p = *target->vtable->Position(target, tmp);
        return (p - origin).LengthSqr();
    }

    FORCEINLINE bool operator()(Target* a, Target* b) const
    {
        Target* root = a;
        for (Target* n = root->Parent(); n; n = n->Parent()) root = n;
        if (root)
        {
            Target* rootB = b;
            for (Target* n = rootB->Parent(); n; n = rootB->Parent()) rootB = n;
            if (root == rootB)
            {
                Info* first = a->vtable->GetInfo(a);
                if (first && first->type == 2)
                    return true;
                Info* second = b->vtable->GetInfo(b);
                if (second && second->type == 2)
                    return false;
            }
        }

        Vec3 tmp[2];
        float firstDistance = DistanceSquared(a, &tmp[0]);
        float secondDistance = DistanceSquared(b, &tmp[1]);
        return firstDistance < secondDistance;
    }
};
}
using namespace CombatOrder;
using DistancePredicate = std::_Ref_fn<ByDistance>;

template void std::_Sort_unchecked(Target**, Target**, ptrdiff_t, DistancePredicate);

// @decomp va=0x140a20cb0 symbol=??$_Make_heap_unchecked@PEAPEAUTarget@CombatOrder@@U?$_Ref_fn@UByDistance@CombatOrder@@@std@@@std@@YAXPEAPEAUTarget@CombatOrder@@0U?$_Ref_fn@UByDistance@CombatOrder@@@0@@Z status=cleaned name=CombatOrder::MakeHeap subsys=weapons_and_combat
// @decomp va=0x140a22fe0 symbol=??$_Push_heap_by_index@PEAPEAUTarget@CombatOrder@@PEAU12@U?$_Ref_fn@UByDistance@CombatOrder@@@std@@@std@@YAXPEAPEAUTarget@CombatOrder@@_J1$$QEAPEAU12@U?$_Ref_fn@UByDistance@CombatOrder@@@0@@Z status=cleaned name=CombatOrder::PushHeap subsys=weapons_and_combat
