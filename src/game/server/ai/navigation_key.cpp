#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

namespace
{
struct Network;
struct Entity
{
    void** methods;
    byte pad08[0x230 - 8];
    u32 flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45c[0x1798 - 0x45c];
    int node;
};
static_assert(offsetof(Entity, node) == 0x1798, "Navigation node offset");

extern "C" Network* g_Network_14D4ECF30;
extern "C" int GetCachedNode_140CDE450(Entity*);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" int FindNode_140F1B700(Network*, Entity*, const Vector*, bool, void*);
extern "C" void SetCachedNode_140CDE780(Entity*, int);
}

// @decomp va=0x140cde3d0 symbol=GetNavigationKey_140CDE3D0 status=cleaned name=GetNavigationKey subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetNavigationKey_140CDE3D0(Entity* self)
{
    const int cached = GetCachedNode_140CDE450(self);
    if (cached != -1)
        return cached;

    if (static_cast<byte>(self->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(self);

    using Test = bool (*)(Entity*);
    const bool useEntity = reinterpret_cast<Test>(self->methods[0x230 / 8])(self);
    auto* entity = PointerOps::ThroughCarry(self);
    unsigned include;
    _addcarry_u32(0, static_cast<unsigned>(useEntity), 0, &include);
    const int node = FindNode_140F1B700(g_Network_14D4ECF30, include ? self : nullptr, &self->origin, true, nullptr);
    SetCachedNode_140CDE780(self, node);
    return entity->node;
}
