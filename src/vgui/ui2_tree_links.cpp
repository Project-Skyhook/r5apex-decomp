// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine vgui: GetTreeLinks implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Links
{
    s32 left;
    s32 right;
    s32 parent;
    s32 tag;

    Links()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

struct Tree
{
    void* comparator;
    byte* nodes;
};
}

// @decomp va=0x14052e050 symbol=GetTreeLinks_14052E050 status=cleaned name=GetTreeLinks subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Links* GetTreeLinks_14052E050(Tree* tree, s32 index)
{
    static Links sentinel;
    if (index != -1)
        return reinterpret_cast<Links*>(tree->nodes + static_cast<s64>(index) * 88);
    return &sentinel;
}
