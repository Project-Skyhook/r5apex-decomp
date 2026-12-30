#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct UnlinkTarget
{
    byte reserved[0x8bc];
    u32 flags;
};
struct NodeLink
{
    void* key;
    void* payload;
    NodeLink* next;
    NodeLink* prev;
};
struct NodeOwner
{
    struct Methods
    {
        void* reserved;
        NodeLink* (*GetList)(NodeOwner*);
    }* methods;
};
extern "C" NodeOwner* g_NodeOwner_142322CF0;
extern "C" bool g_NodeFlag_141720778;
extern "C" void UnlinkNode_14084C690(UnlinkTarget*, NodeLink*);
extern "C" void UnlinkEmpty_14084C500(UnlinkTarget*, int);
}

// @decomp va=0x14084c5e0 symbol=NodeList_UnlinkIfFound_14084C5E0 status=cleaned name=NodeList_UnlinkIfFound subsys=client_entities
extern "C" DECOMP_NOINLINE void NodeList_UnlinkIfFound_14084C5E0(void* key, UnlinkTarget* target)
{
    if (!target)
        return;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(target), 0, &address);
    target = reinterpret_cast<UnlinkTarget*>(address);
    u32 active;
    _addcarry_u32(0, target->flags >> 1, 0, &active);
    if (!(active & 1) || !g_NodeOwner_142322CF0)
        return;
    NodeLink* head = g_NodeOwner_142322CF0->methods->GetList(g_NodeOwner_142322CF0);
    if (!head)
        return;
    for (NodeLink* cur = head->next; cur != head; cur = cur->next)
    {
        if (cur->key == key)
        {
            UnlinkNode_14084C690(target, cur);
            if (g_NodeFlag_141720778 && head->next == head && head->prev == head)
                UnlinkEmpty_14084C500(target, 1);
            return;
        }
    }
}
