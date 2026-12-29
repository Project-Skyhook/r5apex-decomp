// Source Engine particles: unlink and free entity handle list entries.
#include "tier0/platform.h"

namespace AgW4nPartFreeList
{
struct Node
{
    union
    {
        u32 handle;
        Node* freeNext;
    };
    Node* next;
};

struct HandleEntry
{
    void* ent;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(HandleEntry) == 0x30, "HandleEntry size");

struct Registry
{
    void** vtbl;
};

extern "C"
{
    extern Registry* g_Registry_14238DC88;
    extern HandleEntry g_EntityList_14241F1A8[];
    extern Node* g_FreeHead_14238D580;
    extern s32 g_ActiveCount_14238D56C;
    extern s32 g_TotalCount_14D4EB6A8;
    void Unlink_140BCC980(u8* self, void* target);
    void Clear_140BCC1D0(u8* self, s32 arg);
}

static FORCEINLINE void* Resolve(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        HandleEntry& e = g_EntityList_14241F1A8[static_cast<u16>(h)];
        if (e.serial == (h >> 16))
            return e.ent;
    }
    return nullptr;
}
} // namespace AgW4nPartFreeList

using namespace AgW4nPartFreeList;

// @decomp va=0x140bccb00 size=221 status=cleaned symbol=Particle_ClearLinkedList_140BCCB00 name=sub_140bccb00 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_ClearLinkedList_140BCCB00(u8* self)
{
    if (!(self[0x22C] & 1))
        return;
    if (!g_Registry_14238DC88)
        return;
    Node* sentinel = reinterpret_cast<Node* (*)(Registry*, u8*)>(g_Registry_14238DC88->vtbl[0x08 / 8])(g_Registry_14238DC88, self);
    if (!sentinel)
        return;
    Node* cur = sentinel->next;
    while (cur && cur != sentinel)
    {
        Node* next = cur->next;
        void* ent = Resolve(cur->handle);
        Unlink_140BCC980(self, ent);
        --g_ActiveCount_14238D56C;
        --g_TotalCount_14D4EB6A8;
        cur->freeNext = g_FreeHead_14238D580;
        g_FreeHead_14238D580 = cur;
        cur = next;
    }
    Clear_140BCC1D0(self, 0);
}
