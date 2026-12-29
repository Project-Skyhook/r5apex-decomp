// Source Engine/Network: Container purge and destructor helpers

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct CUtlMemoryRaw
{
    void* m_pMemory; // +0x00
    s64   m_nAlloc;  // +0x08
    s64   m_nGrow;   // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAlloc = 0;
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
static_assert(sizeof(CUtlVectorRaw) == 0x20, "CUtlVectorRaw");

struct OuterVectorRaw
{
    CUtlVectorRaw* m_pElems; // +0x00
    s64            m_nAlloc; // +0x08
    s64            m_nGrow;  // +0x10
    s32            m_Size;   // +0x18
};

struct NetDualBufObj
{
    u8            m_pad00[0x488];
    CUtlMemoryRaw m_Buf488;
    u8            m_pad4A0[0x18E8 - 0x4A0];
    CUtlMemoryRaw m_Buf18E8;
};

struct VecOwnerLink
{
    u8  m_pad00[0x4C0];
    u64 m_nOwnerPtr;
};

struct TailSubObj
{
    void*         m_pVtable;  // +0x00
    u8            m_pad08[0x40];
    VecOwnerLink* m_pOwner;   // +0x48
    u64           m_pad50;    // +0x50
    CUtlVectorRaw m_VecData;  // +0x58
};

extern "C" {
extern void* g_vtable_TailSubObj;

// Purges both backing buffers of a NetDualBufObj in reverse offset order.
// @decomp va=0x14032c7b0 symbol=NetDualBufObj_Purge status=cleaned name=NetDualBufObj::Purge subsys=network
void NetDualBufObj_Purge(NetDualBufObj* self)
{
    self->m_Buf18E8.Purge();
    self->m_Buf488.Purge();
}

// Restores the TailSubObj vtable, clears its back-pointer in the owner, and purges its vector.
// @decomp va=0x140214780 symbol=TailSubObj_Dtor status=cleaned name=TailSubObj::~TailSubObj subsys=engine_core
void TailSubObj_Dtor(TailSubObj* self)
{
    self->m_pVtable = &g_vtable_TailSubObj;
    if (self->m_pOwner)
        self->m_pOwner->m_nOwnerPtr = 0;
    self->m_VecData.ClearAndPurge();
}

// Clears the element count and purges the backing buffer of a CUtlVectorRaw.
// @decomp va=0x1401e93d0 symbol=CUtlVectorRaw_ClearAndPurge status=cleaned name=CUtlVectorRaw::ClearAndPurge subsys=engine_core
void CUtlVectorRaw_ClearAndPurge(CUtlVectorRaw* self)
{
    self->ClearAndPurge();
}

// Clears and purges every inner vector element in reverse order, then zeroes m_Size.
// @decomp va=0x1401d1990 symbol=OuterVectorRaw_ClearElements status=cleaned name=OuterVectorRaw::ClearElements subsys=engine_core
void OuterVectorRaw_ClearElements(OuterVectorRaw* self)
{
    for (s32 i = self->m_Size - 1; i >= 0; --i)
        self->m_pElems[i].ClearAndPurge();
    self->m_Size = 0;
}

} // extern "C"
