// @decomp-ltcg
// VGUI linked-list RemoveAll and iterator-checked unlink helpers.
#include "tier0/platform.h"

namespace
{
struct Node_28_20_vgui
{
    u8  pad00[0x20];
    u16 m_Prev;
    u16 m_Next;
    u32 pad24;
};
static_assert(sizeof(Node_28_20_vgui) == 0x28, "Node_28_20_vgui size");

struct UtlList_vgui
{
    Node_28_20_vgui* m_pMemory;
    s64              m_nAllocCount;
    s64              m_nGrowSize;
    u16              m_Head;
    u16              m_Tail;
    u16              m_FirstFree;
    u16              m_Count;
    u16              m_w20;
    u16              m_w22;

    void RemoveAll()
    {
        if (m_w22 != 0xFFFFu)
        {
            u16 i = m_Head;
            while (i != 0xFFFFu)
            {
                u16 next = m_pMemory[i].m_Next;
                Node_28_20_vgui& elem = m_pMemory[i];
                elem.m_Prev = i;
                elem.m_Next = (next == 0xFFFFu) ? m_FirstFree : next;
                i = next;
            }
            if (m_Head != 0xFFFFu)
                m_FirstFree = m_Head;
            m_Head = 0xFFFFu;
            m_Tail = 0xFFFFu;
            m_Count = 0;
        }
    }
};

struct VguiRec32 { u8 data[32]; };

struct VguiBlk32
{
    VguiBlk32* next;
    ptrdiff_t  count;
    VguiRec32  recs[1];
};

struct VguiIter32
{
    VguiBlk32* block;
    ptrdiff_t  index;
};

struct VguiNode20
{
    u8          pad00[0x20];
    VguiNode20* next;
    VguiNode20* prev;
};

struct VguiList20
{
    u8          pad00[0x18];
    VguiNode20* head;
    VguiNode20* tail;
    u8          pad28[8];
    s64         count;
    u8          pad38[8];
    VguiIter32  it;
};

static DECOMP_NOINLINE bool IsAfter32_482070(void*, const VguiRec32* r, const VguiIter32& it)
{
    VguiBlk32* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count)
        return false;
    const VguiRec32* first = b->recs;
    if (r >= first && r < first + b->count)
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    for (b = b->next; b; b = b->next)
    {
        const VguiRec32* bf = b->recs;
        if (r >= bf && r < bf + b->count)
            return true;
    }
    return false;
}
} // namespace

// @decomp va=0x14052d760 size=117 symbol=UtlList_RemoveAll_14052D760 status=cleaned name=sub_14052d760 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_14052D760(UtlList_vgui* self)
{
    self->RemoveAll();
}

// @decomp va=0x1404813c0 size=111 symbol=VguiList_Unlink_1404813C0 status=cleaned name=sub_1404813c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VguiList_Unlink_1404813C0(VguiList20* self, VguiNode20* node)
{
    if (!node || IsAfter32_482070(self, reinterpret_cast<VguiRec32*>(node), self->it))
        return;
    if (node->next == node)
        return;
    if (node->next)
        node->next->prev = node->prev;
    else
        self->head = node->prev;
    if (node->prev)
        node->prev->next = node->next;
    else
        self->tail = node->next;
    node->prev = node;
    node->next = node;
    --self->count;
}
