#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
namespace
{
struct Entity { byte reserved[0x22c]; u32 flags; };
struct Slot { void* entity; u32 serial; byte pad[36]; };
extern "C" Slot g_EntityList_14241F1A8[];
struct Node
{
    u32 handle;
    byte pad[12];
    Node* next;
    Node* prev;
    FORCEINLINE void* Get() const
    {
        if (handle == ~0u)
            return nullptr;
        const auto& slot = g_EntityList_14241F1A8[u16(handle)];
        return slot.serial == (handle >> 16) ? slot.entity : nullptr;
    }
};
struct Manager
{
    struct Methods { void* pad; Node* (*Head)(Manager*); }* methods;
};
extern "C" Manager* g_ListManager_14238DC90;
extern "C" bool g_CleanupOnEmpty_14172077B;
extern "C" void Ent_UnlinkCb_140BCC5A0(Entity*, Node*);
extern "C" void Ent_CleanupCb_140BCC1D0(Entity*, int);
}

// @decomp va=0x140bcc4c0 symbol=EntList_FindAndUnlink_140BCC4C0 status=cleaned name=sub_140bcc4c0 subsys=particles
extern "C" DECOMP_NOINLINE void EntList_FindAndUnlink_140BCC4C0(void* self, Entity* ent)
{
    if (!ent)
        return;
    if (!(u8(ent->flags >> 1) & 1))
        return;
    auto* manager = g_ListManager_14238DC90;
    if (!manager)
        return;
    Node* head = manager->methods->Head(manager);
    if (!head)
        return;
    for (Node* node = head->next; node != head; node = PointerOps::ThroughSimd(node->next))
    {
        if (node->Get() == self)
        {
            Ent_UnlinkCb_140BCC5A0(ent, node);
            if (g_CleanupOnEmpty_14172077B && head->next == head && head->prev == head)
                Ent_CleanupCb_140BCC1D0(ent, 1);
            return;
        }
    }
}
