#include "mathlib/vector.h"
#include <cstring>

namespace
{
struct Hull
{
    u8 data[0x38];
    int meshIndex;
    u8 pad[4];
};
struct Query
{
    float costs[32];
    u32 options;
    u32 mask;
};

extern "C" Hull g_Hulls_1427C2860[];
extern "C" void* g_Meshes_14D4ECF00[];
extern "C" void* g_ActiveMesh_165DB0120;
extern "C" unsigned FindNavigationArea_140EF9380(void*, Query*, int, unsigned, const Vector*, Vector*, unsigned*);
}

// @decomp va=0x140ef95c0 symbol=FindHullNavigationArea_EF95C0 status=cleaned name=FindHullNavigationArea subsys=ai_and_nav
extern "C" DECOMP_NOINLINE unsigned FindHullNavigationArea_EF95C0(int index, unsigned preferred, const Vector* start, Vector* end)
{
    unsigned result = 0;
    void* mesh = g_Meshes_14D4ECF00[g_Hulls_1427C2860[index].meshIndex];
    if (!mesh)
        return 0;

    g_ActiveMesh_165DB0120 = mesh;
    Query query;
    query.options = 0x100FFFF;
    memset(query.costs, 0, sizeof(query.costs));
    query.mask = ~0u;
    const unsigned status = FindNavigationArea_140EF9380(&g_ActiveMesh_165DB0120, &query, index, preferred, start, end, &result);
    if (status != 0x40000000)
        return 0;
    return result;
}
