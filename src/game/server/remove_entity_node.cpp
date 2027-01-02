#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntHandleEntry
{
    void* entity;
    u32   serial;
    u32   pad_0c;
    u8    pad_10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

struct EntVtbl
{
    void* pad_00[0x418 / 8];
    void(__fastcall* OnRemove)(void* self, void* target);
};

struct BaseEnt
{
    EntVtbl* vtable;
};

struct ListNode
{
    u32       handle;
    u32       pad_04;
    u8        flags08;
    u8        pad_09[0x07];
    ListNode* next;
    ListNode* prev;
};

extern "C" EntHandleEntry g_EntList_14241f1a8[];
extern "C" void ReleaseNode_140bcc240(ListNode* node);

}

static FORCEINLINE void* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntHandleEntry& slot = g_EntList_14241f1a8[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

// @decomp va=0x140bcc5a0 symbol=RemoveEntityNode_140bcc5a0 status=cleaned name=RemoveEntityNode_140bcc5a0 subsys=particles
extern "C" DECOMP_NOINLINE void RemoveEntityNode_140bcc5a0(BaseEnt* self, ListNode* node)
{
    if (node->flags08 & 1)
    {
        u32 handle = node->handle;
        if (Resolve(handle) && self)
            self->vtable->OnRemove(self, Resolve(handle));
    }
    node->next->prev = node->prev;
    node->prev->next = node->next;
    ReleaseNode_140bcc240(node);
}
