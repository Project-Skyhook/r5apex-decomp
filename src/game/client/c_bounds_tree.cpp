// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Node
{
    float low[4], high[4];
};
struct Query
{
    byte pad[0x8540];
    u64* marks;
};
extern "C" Node* g_Nodes_1693B4C08;
extern "C" int TestBox_140917D30(Query*, int, const __m128&, const __m128&);
extern "C" void MarkSubtree_140912DF0(u64*, u32);
}

// @decomp va=0x1409182d0 symbol=QueryBoundsTree_1409182D0 status=cleaned name=QueryBoundsTree subsys=client_entities
extern "C" DECOMP_NOINLINE void QueryBoundsTree_1409182D0(Query* self, int context, u32 index)
{
    auto& node = g_Nodes_1693B4C08[index];
    const auto mask = _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0));
    auto high = _mm_and_ps(_mm_loadu_ps(node.high), mask);
    auto low = _mm_and_ps(_mm_loadu_ps(node.low), mask);
    int result = TestBox_140917D30(self, context, low, high);
    if (!result)
        return;
    if (result == 1)
    {
        u32 children;
        memcpy(&children, &node.low[3], sizeof(children));
        u32 count = children & 0xff;
        u32 first = (children >> 8) & 0x3fffff;
        for (u32 i = 0; i < count; ++i)
            QueryBoundsTree_1409182D0(self, context, first + i);
        auto* marks = self->marks;
        marks[index >> 6] |= u64(1) << (index & 63);
    }
    else
        MarkSubtree_140912DF0(self->marks, index);
}
