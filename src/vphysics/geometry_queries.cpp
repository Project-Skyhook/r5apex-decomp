// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct PlaneGeom
{
    byte pad00[0x3c];
    float bounds[6];
};
}

// @decomp va=0x140a81ba0 symbol=Plane_ComputeBounds_140A81BA0 status=cleaned name=dxPlane::computeAABB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Plane_ComputeBounds_140A81BA0(PlaneGeom* self)
{
    constexpr float limit = 999999.0f;
    self->bounds[0] = -limit;
    self->bounds[1] = limit;
    self->bounds[2] = -limit;
    self->bounds[3] = limit;
    self->bounds[4] = -limit;
    self->bounds[5] = limit;
}

// @decomp va=0x1405736e0 symbol=Hull_CompareAngles_1405736E0 status=cleaned name=Hull_CompareAngles subsys=physics
extern "C" DECOMP_NOINLINE s32 Hull_CompareAngles_1405736E0(const double* const* a, const double* const* b)
{
    return **a > **b ? 1 : -1;
}

namespace
{
struct HullItem
{
    byte pad00[0x18];
    s32 key18;
    byte pad1C[4];
    s32 key20;
};

struct PhysicsEntry
{
    void* key;
    void* value;
};
struct PhysicsTable
{
    void* methods;
    PhysicsEntry* entries;
};
extern "C" byte g_PhysicsData_141F10CA0[];
}

// @decomp va=0x140573700 symbol=Hull_CompareKey18_140573700 status=cleaned name=Hull_CompareKey18 subsys=physics
extern "C" DECOMP_NOINLINE s32 Hull_CompareKey18_140573700(const HullItem* const* a, const HullItem* const* b)
{
    return (*a)->key18 - (*b)->key18;
}

// @decomp va=0x140573710 symbol=Hull_CompareKey20_140573710 status=cleaned name=Hull_CompareKey20 subsys=physics
extern "C" DECOMP_NOINLINE s32 Hull_CompareKey20_140573710(const HullItem* const* a, const HullItem* const* b)
{
    return (*a)->key20 - (*b)->key20;
}

// @decomp va=0x1405b93e0 symbol=Physics_GetEntry_1405B93E0 status=cleaned name=Physics_GetEntry subsys=physics
extern "C" DECOMP_NOINLINE void* Physics_GetEntry_1405B93E0(const PhysicsTable* table, int index)
{
    return table->entries[index].value;
}

// @decomp va=0x1405b9400 symbol=Physics_GetData_1405B9400 status=cleaned name=Physics_GetData subsys=physics
extern "C" DECOMP_NOINLINE void* Physics_GetData_1405B9400()
{
    return g_PhysicsData_141F10CA0;
}
