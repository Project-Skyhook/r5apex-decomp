// Source Engine: Frees all queued network packets and clears the list head.
#include "tier0/platform.h"

namespace
{
struct Packet
{
    byte pad[0x28];
    void* data;
    byte pad30[0x50];
    Packet* next;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1402647b0 symbol=ClearPackets_1402647B0 status=cleaned name=ClearPackets subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearPackets_1402647B0(Packet** head)
{
    Packet* packet = *head;
    while (packet)
    {
        Packet* next = packet->next;
        void* data = packet->data;
        if (data)
        {
            Memory()->Free(data);
            packet->data = nullptr;
        }
        Delete_14117FCF0(packet, sizeof(Packet));
        packet = next;
    }
    *head = nullptr;
}
