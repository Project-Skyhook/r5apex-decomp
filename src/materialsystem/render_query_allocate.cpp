// @decomp-ltcg
#include "render_query_list.h"

using namespace RenderQueryList;

namespace
{
struct QueryData
{
    void* queries[4];
    s64 frame;
    u64 flags;
};
static_assert(sizeof(QueryData) == offsetof(RendNode_w3e_rl, next), "query data size");

extern "C" {
    extern u8 g_QueryLock_1635A7108[];
    RendNode_w3e_rl* AllocRecord_1403DDF30();
    __declspec(dllimport) void EnterCriticalSection(void*);
    __declspec(dllimport) void LeaveCriticalSection(void*);
}
}

// @decomp va=0x1403ddc70 symbol=RenderQuery_Allocate status=cleaned name=RenderQuery_Allocate subsys=rendering
extern "C" DECOMP_NOINLINE RendNode_w3e_rl* RenderQuery_Allocate()
{
    EnterCriticalSection(g_QueryLock_1635A7108);
    auto* node = AllocRecord_1403DDF30();
    RendNode_w3e_rl* result;
    if (!node)
        result = nullptr;
    else
    {
        auto& list = g_RendList_w3e_rl;
        RendList_Unlink_3ddeb0_w3e(&list, node);
        node->prev = nullptr;
        auto tail = list.tail;
        node->next = tail;
        list.tail = node;
        if (!tail)
            list.head = node;
        else
            tail->prev = node;
        ++list.count;
        auto& data = *reinterpret_cast<QueryData*>(node->pad00);
        data.queries[0] = nullptr;
        data.flags = 0;
        data.queries[1] = nullptr;
        data.queries[2] = nullptr;
        data.queries[3] = nullptr;
        data.frame = -1;
        result = node;
    }
    LeaveCriticalSection(g_QueryLock_1635A7108);
    return result;
}
