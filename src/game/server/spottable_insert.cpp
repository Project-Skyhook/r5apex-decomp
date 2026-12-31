// @decomp-flags /fp:precise
// @decomp-ltcg
#include "game/server/entity_link_list.h"
#include <intrin.h>

namespace
{
using namespace ServerEntityLinks;
struct NPC;
extern "C" s64 AllocSpottable_140D28A50(LinkListMgr*);

static DECOMP_NOINLINE void Unlink_140D29920(void*, s64 index)
{
    UnlinkNode(index);
}
}

// @decomp va=0x140d27850 size=189 symbol=InsertSpottable_140D27850 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE s64 InsertSpottable_140D27850(LinkListMgr* list, s64 before, NPC* const* value)
{
    u64 index = AllocSpottable_140D28A50(list);
    if (index == -1)
        return index;
    auto& items = g_LinkMgr_1423A2A50;
    Unlink_140D29920(&items, index);
    _WriteBarrier();
    LinkNode24& node = items.m_pMemory[index];
    node.m_next = before;
    s64 previous;
    if (before == -1)
    {
        previous = items.m_nTail;
        node.m_prev = previous;
        items.m_nTail = index;
    }
    else
    {
        LinkNode24& nearby = items.m_pMemory[before];
        previous = nearby.m_prev;
        node.m_prev = previous;
        nearby.m_prev = index;
    }
    if (previous == -1)
        items.m_nHead = index;
    else
        items.m_pMemory[previous].m_next = index;
    ++items.m_nCount;
    items.m_pMemory[index].m_data = reinterpret_cast<u64>(*value);
    return index;
}
