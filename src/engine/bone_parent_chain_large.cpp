// Source Engine: Evaluates studio bone parent-chain transforms into output matrices.
#include "tier0/platform.h"

namespace
{
struct StudioBones
{
    byte pad[0x448];
    int parent[1];
};

struct BoneSetup
{
    byte pad[0x1508];
    StudioBones* bones;
    byte reserved[0x40];
    byte transform[48];
};
}

extern "C" void BuildChain_1401D22B0(StudioBones*, void*, void*, void*, void*, int, void*, unsigned*, int);

// @decomp va=0x1401d05f0 symbol=SolveParentChain_1401D05F0 status=cleaned name=SolveParentChain subsys=engine_core
extern "C" DECOMP_NOINLINE void SolveParentChain_1401D05F0(BoneSetup* setup, void* positions, void* rotations, void* matrices,
    int bone, int stop, void* context, unsigned* computed)
{
    int parent = setup->bones->parent[bone];
    if (parent == stop)
        return;

    while (bone >= 0 && bone != stop)
    {
        ptrdiff_t index = bone;
        auto* word = computed + (index >> 5);
        unsigned mask = 1 << (bone & 31);
        *word &= ~mask;
        bone = setup->bones->parent[bone];
    }

    BuildChain_1401D22B0(setup->bones, setup->transform, positions, rotations, matrices, parent, context, computed, -1);
}
