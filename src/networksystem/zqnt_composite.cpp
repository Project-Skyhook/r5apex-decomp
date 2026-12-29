// Network: destroys a composite network server object.
#include "tier0/platform.h"

namespace {
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct CUtlMemoryRaw
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CUtlVectorRaw
{
    CUtlMemoryRaw m_Memory; // +0x00
    s32           m_Size;   // +0x18
    u32           m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};


struct Channel
{
    byte pad[8];
    int active;
    byte reserved[0x108ac0-12];
    int handle;
};
struct Slot { byte storage[0x4a4c0]; };
struct Frame
{
    CUtlMemoryRaw memory;
    byte reserved[0xf840-24];
};
struct Server
{
    void* vtable;
    byte pad[0x108];
    CUtlMemoryRaw memory;
    byte gap[0x400-0x128];
    Slot slots[128];
    void* deltas;
    byte gap2[8];
    CUtlVectorRaw first;
    byte gap3[0x90];
    CUtlVectorRaw second;
    byte gap4[0x25351a0-0x25264e0];
    Frame frames[130];
    byte gap5[0x2da3608-0x2d16220];
    Channel* channel;
    byte gap6[0x30];
    CUtlMemoryRaw tail;
    byte gap7[0x2da65a8-0x2da3658];
    byte lock[40];
};
extern "C" {
extern byte g_ServerTable_141348E40[], g_BaseTable_141344D50[];
void ReleaseHandle_14045BF20(int, int, s64);
void Shutdown_140339CE0(Channel*);
struct Pool
{
    void* reserved;
    void (*release)(Pool*, Channel*);
};
extern Pool g_Pool_14171C180;
void DestroySnapshotDeltaArray_14030CDA0(void*);
extern void (*DeleteLock_1412969A0)(void*);
void NetCompositeObj_Dtor(Slot*);
}
}

// @decomp va=0x14030ca70 symbol=DestroyServer_14030CA70 status=cleaned name=DestroyServer subsys=network
extern "C" DECOMP_NOINLINE void DestroyServer_14030CA70(Server* self)
{
    self->vtable = g_ServerTable_141348E40;
    Channel* channel = self->channel;
    if (channel->active > 0)
    {
        if (channel->handle)
        {
            ReleaseHandle_14045BF20(channel->handle, 0, -1);
            channel->handle = 0;
        }
        Shutdown_140339CE0(self->channel);
    }
    if (self->channel)
        g_Pool_14171C180.release(&g_Pool_14171C180, self->channel);
    self->channel = nullptr;
    if (self->deltas)
    {
        DestroySnapshotDeltaArray_14030CDA0(self->deltas);
        self->deltas = nullptr;
    }
    DeleteLock_1412969A0(self->lock);
    self->tail.Purge();
    for (size_t i = 130; i; )
        self->frames[--i].memory.Purge();
    self->second.ClearAndPurge();
    self->first.ClearAndPurge();
    for (size_t i = 128; i; )
        NetCompositeObj_Dtor(&self->slots[--i]);
    self->memory.Purge();
    self->vtable = g_BaseTable_141344D50;
}
