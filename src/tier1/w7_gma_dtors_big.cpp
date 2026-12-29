// Source Engine/Network: Composite object destructors and global container teardown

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
static_assert(sizeof(CUtlVectorRaw) == 0x20, "CUtlVectorRaw");

#pragma pack(push, 8)
struct MultiVecRecord
{
    u64           m_q00;
    CUtlVectorRaw m_Vec08; // +0x08
    CUtlVectorRaw m_Vec28; // +0x28
    CUtlVectorRaw m_Vec48; // +0x48
    CUtlVectorRaw m_Vec68; // +0x68 (array of 0xF0-byte elements)
    CUtlVectorRaw m_Vec88; // +0x88
    CUtlVectorRaw m_VecA8; // +0xA8
    CUtlVectorRaw m_VecC8; // +0xC8
    CUtlVectorRaw m_VecE8; // +0xE8
};
#pragma pack(pop)

struct NetCompositeObj
{
    void*         m_pVtable00; // +0x00
    void*         m_pVtable08; // +0x08
    u8            m_pad10[0x186A8 - 0x10];
    CUtlMemoryRaw m_Mem186A8;  // +0x186A8
    u8            m_pad186C0[0x48720 - 0x186C0];
    CUtlVectorRaw m_Vec48720;  // +0x48720
    u8            m_pad48740[0x48760 - 0x48740];
    CUtlVectorRaw m_Vec48760;  // +0x48760
    u8            m_pad48780[0x487C0 - 0x48780];
    u8            m_Sub487C0[0x10];
};

extern "C" {
extern void SevenVecRecord_Purge(void* pElem);
extern void OuterVec_PurgeElem(void* pVec);
extern void GlobalEntry40_Purge(void* pObj);
extern void NetCompositeSub_Dtor(void* pObj);

extern CUtlVectorRaw g_GlobalContainerVec0;
extern CUtlVectorRaw g_GlobalContainerVec1;
extern CUtlVectorRaw g_GlobalContainerVec2;
extern CUtlVectorRaw g_GlobalContainerVec3;
extern CUtlVectorRaw g_GlobalContainerVec4;
extern CUtlVectorRaw g_GlobalContainerVec5;
extern CUtlVectorRaw g_GlobalContainerVec6;
extern CUtlVectorRaw g_GlobalContainerVec7;
extern CUtlVectorRaw g_GlobalContainerVec8;
extern CUtlVectorRaw g_GlobalContainerVec9;
extern void*         g_vtable_NetComposite08;
extern void*         g_vtable_NetComposite00;

// Destroys a MultiVecRecord: purges all 8 vectors and destroys each 0xF0-byte element in m_Vec68.
// @decomp va=0x1401e6790 symbol=MultiVecRecord_Dtor status=cleaned name=MultiVecRecord::~MultiVecRecord subsys=engine_core
void MultiVecRecord_Dtor(MultiVecRecord* self)
{
    self->m_VecE8.ClearAndPurge();
    self->m_VecC8.ClearAndPurge();
    self->m_VecA8.ClearAndPurge();
    self->m_Vec88.ClearAndPurge();
    for (s32 i = self->m_Vec68.m_Size - 1; i >= 0; --i)
        SevenVecRecord_Purge((u8*)self->m_Vec68.m_Memory.m_pMemory + (s64)i * 0xF0);
    self->m_Vec68.ClearAndPurge();
    self->m_Vec48.ClearAndPurge();
    self->m_Vec28.ClearAndPurge();
    self->m_Vec08.ClearAndPurge();
}

// Tears down the 10 global container vectors in reverse order.
// @decomp va=0x14044d8e0 symbol=GlobalContainers_Teardown status=cleaned name=GlobalContainers_Teardown subsys=engine_core
void GlobalContainers_Teardown()
{
    OuterVec_PurgeElem(&g_GlobalContainerVec0);
    g_GlobalContainerVec0.m_Memory.Purge();
    g_GlobalContainerVec0.m_Memory.Purge();
    for (s32 i = g_GlobalContainerVec1.m_Size - 1; i >= 0; --i)
        GlobalEntry40_Purge((u8*)g_GlobalContainerVec1.m_Memory.m_pMemory + (s64)i * 0x40);
    g_GlobalContainerVec1.ClearAndPurge();
    *(u64*)&g_GlobalContainerVec2.m_Size = 0; g_GlobalContainerVec2.m_Memory.Purge();
    *(u64*)&g_GlobalContainerVec3.m_Size = 0; g_GlobalContainerVec3.m_Memory.Purge();
    *(u64*)&g_GlobalContainerVec4.m_Size = 0; g_GlobalContainerVec4.m_Memory.Purge();
    *(u64*)&g_GlobalContainerVec5.m_Size = 0; g_GlobalContainerVec5.m_Memory.Purge();
    *(u64*)&g_GlobalContainerVec6.m_Size = 0; g_GlobalContainerVec6.m_Memory.Purge();
    *(u64*)&g_GlobalContainerVec7.m_Size = 0; g_GlobalContainerVec7.m_Memory.Purge();
    *(u64*)&g_GlobalContainerVec8.m_Size = 0; g_GlobalContainerVec8.m_Memory.Purge();
    *(u64*)&g_GlobalContainerVec9.m_Size = 0; g_GlobalContainerVec9.m_Memory.Purge();
}

// Destroys a NetCompositeObj: tears down its tail sub-object, vectors, buffer, and base vtables.
// @decomp va=0x14030c840 symbol=NetCompositeObj_Dtor status=cleaned name=NetCompositeObj::~NetCompositeObj subsys=network
void NetCompositeObj_Dtor(NetCompositeObj* self)
{
    NetCompositeSub_Dtor(self->m_Sub487C0);
    self->m_Vec48760.ClearAndPurge();
    self->m_Vec48720.ClearAndPurge();
    self->m_Mem186A8.Purge();
    self->m_pVtable08 = &g_vtable_NetComposite08;
    self->m_pVtable00 = &g_vtable_NetComposite00;
}

} // extern "C"
