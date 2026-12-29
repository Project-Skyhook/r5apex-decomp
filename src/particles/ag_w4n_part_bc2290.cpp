// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine particles: RB-tree lookup on global tree_142384BA0.
#include "tier1/utl_tree_clear.h"
#include <intrin.h>

namespace AgW4nPartBC2290
{
using Index = unsigned short;

struct Pair
{
    void* key;
    int value;
    int pad;
};
static_assert(sizeof(Pair) == 16, "Pair size");

struct Links
{
    Index left, right, parent, color;
};

struct Node
{
    Links links;
    Pair data;
};
static_assert(sizeof(Node) == 24, "Node size");

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};

struct Tree
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    char gap[16];
    Index root;
};
} // namespace AgW4nPartBC2290

using namespace AgW4nPartBC2290;

extern Tree tree_142384BA0;

namespace
{
static DECOMP_NOINLINE Links* Links_140BCA810(Tree*, Index index)
{
    static InvalidLinks16 nil;
    return (index == 0xffffu) ? reinterpret_cast<Links*>(&nil) : &tree_142384BA0.nodes[index].links;
}
} // namespace

// @decomp va=0x140bc2290 size=184 status=cleaned symbol=FindParticleTree_140BC2290 name=sub_140bc2290 subsys=particles
extern "C" DECOMP_NOINLINE Index FindParticleTree_140BC2290(void*, void* const& key)
{
    Pair probe;
    probe.value = -1;
    probe.key = key;
    Index i = tree_142384BA0.root;
    while (i != 0xffff)
    {
        if (tree_142384BA0.less(probe, tree_142384BA0.nodes[i].data))
            i = Links_140BCA810(&tree_142384BA0, i)->left;
        else if (tree_142384BA0.less(tree_142384BA0.nodes[i].data, probe))
            i = Links_140BCA810(&tree_142384BA0, i)->right;
        else
            break;
    }
    return i;
}
