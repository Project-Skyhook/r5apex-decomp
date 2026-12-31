#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct LeafEntry
{
    byte pad[12];
    u32 flags;
};

struct LeafBounds
{
    Vector minimum;
    float minW;
    Vector maximum;
    float maxW;
};

struct LeafManager
{
    byte pad[0xe2c40];
    u16 ids[8192];
    LeafBounds output[8192];
    volatile long count;
    byte gap[0x84];
    u16 input[8192];
};

static_assert(offsetof(LeafManager, count) == 0x126c40, "Leaf bounds counter offset");
static_assert(offsetof(LeafManager, input) == 0x126cc8, "Leaf input offset");

inline void SetPosition(Vector& pos, float x, float y, float z)
{
    pos.x = x;
    pos.y = y;
    pos.z = z;
}

extern "C" LeafManager g_LeafManager_16434FF20;
extern "C" LeafEntry g_LeafEntries_164352B58[];
extern "C" int g_LeafStart_167F50930, g_LeafCount_167F50934, g_LeafEnd_167F506E4;
extern "C" bool GetLeafBounds_1405C7240(LeafManager*, u16, LeafEntry*, Vector*, Vector*);
}

// @decomp va=0x1405c7810 symbol=CollectLeafBounds_1405C7810 status=cleaned name=CollectLeafBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void CollectLeafBounds_1405C7810(int offset)
{
    int begin = g_LeafStart_167F50930 + offset;
    int end = begin + g_LeafCount_167F50934;
    if (g_LeafEnd_167F506E4 < end)
        end = g_LeafEnd_167F506E4;

    LeafManager& mgr = g_LeafManager_16434FF20;
    for (long long i = begin; i < end; ++i)
    {
        u16 id = mgr.input[i];
        LeafEntry& entry = g_LeafEntries_164352B58[id];
        if (entry.flags & (1u << 21))
        {
            entry.flags &= ~(1u << 21);
            Vector low, high;
            if (!(entry.flags & (1u << 22)) &&
                GetLeafBounds_1405C7240(&mgr, id, &entry,
                    PointerOps::ThroughSimd(&low), PointerOps::ThroughSimd(&high)))
            {
                int index = _InterlockedExchangeAdd(&mgr.count, 1);
                mgr.ids[index] = id;
                SetPosition(mgr.output[index].minimum, low.x, low.y, low.z);
                mgr.output[index].minW = 0;
                SetPosition(mgr.output[index].maximum, high.x, high.y, high.z);
                mgr.output[index].maxW = 0;
            }
        }
    }
}
