// Source Engine tier1: DestroyResource implementation.
#include "tier0/platform.h"

struct IMemAlloc_EC3
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_EC3* g_pMemAlloc;
extern "C" IMemAlloc_EC3* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_EC3* GetMemAlloc_EC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem_EC3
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
                GetMemAlloc_EC3()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_EC3
{
    UtlMem_EC3 m_Memory; // +0x00
    s32        m_Size;   // +0x18
    u32        m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVec32_EC3) == 0x20, "UtlVec32_EC3");

struct Resource
{
    void* vtable;
    byte pad08[0x28];
    void* name;
    byte pad38[8];
    void* subTable;
    byte pad48[0x10];
    void* data;
    byte pad60[0x20];
    UtlVec32_EC3 values;
};

extern "C" byte g_ResourceTable_14136BE00[];
extern "C" byte g_SubTable_14136BBB0[];
extern "C" byte g_BaseTable_14136BB38[];

// @decomp va=0x14046fbf0 symbol=DestroyResource_14046FBF0 status=cleaned name=DestroyResource subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyResource_14046FBF0(Resource* self)
{
    self->vtable = g_ResourceTable_14136BE00;
    self->subTable = g_SubTable_14136BBB0;
    void* data = self->data;
    if (data)
    {
        GetMemAlloc_EC3()->Free(data);
        self->data = nullptr;
    }
    self->values.ClearAndPurge();
    self->vtable = g_BaseTable_14136BB38;
    if (self->name)
    {
        GetMemAlloc_EC3()->Free(self->name);
        self->name = nullptr;
    }
}
