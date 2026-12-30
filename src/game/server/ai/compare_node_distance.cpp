// @decomp-flags /d2SSAOptimizer-
#include "mathlib/vector.h"

namespace
{
struct Node
{
    byte reserved[8];
    Vector origin;
};
extern "C" Node** g_nodes_165DAD7F0;
extern "C" Vector g_reference_165DB1778;
}

// @decomp va=0x140f26e70 symbol=CompareNodeDistance_140F26E70 status=cleaned name=CompareNodeDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CompareNodeDistance_140F26E70(const int* left, const int* right)
{
    Vector a = g_nodes_165DAD7F0[*left]->origin.Sub(g_reference_165DB1778);
    Vector b = g_nodes_165DAD7F0[*right]->origin.Sub(g_reference_165DB1778);
    float leftDistance = a.x * a.x + a.y * a.y + a.z * a.z;
    float rightDistance = b.x * b.x + b.y * b.y + b.z * b.z;
    return leftDistance > rightDistance;
}
