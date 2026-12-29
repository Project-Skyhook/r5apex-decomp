// Source Engine/Network: Channel, message, tree, and nested vector destructors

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

struct CNetChan
{
    u8            m_pad00[0x48];
    CUtlMemoryRaw m_SendStreamBuf; // +0x48
    u8            m_pad60[0x20];
    CUtlMemoryRaw m_RecvStreamBuf; // +0x80
    u8            m_pad98[0x20];
    CUtlMemoryRaw m_UnrelBuf;      // +0xB8
    u8            m_padD0[0x28];
    CUtlVectorRaw m_WaitList;      // +0xF8
    u8            m_pad118[0x60];
    CUtlVectorRaw m_NetMsgList;    // +0x178
    u8            m_pad198[0x20];
    void*         m_pSubChannel;   // +0x1B8
};

struct NestedVecOwner
{
    u8            m_pad00[0x1500];
    u64           m_nTag;       // +0x1500
    u8            m_pad1508[0x08];
    CUtlVectorRaw m_Outer;      // +0x1510
    CUtlVectorRaw m_Inner;      // +0x1530
};

struct DualVecBase
{
    void*         m_pVtable; // +0x00
    CUtlVectorRaw m_VecA;    // +0x08
    CUtlVectorRaw m_VecB;    // +0x28
};

struct CLC_SetClientEntitlements
{
    void*         m_pVtable; // +0x00
    u8            m_pad08[0x20];
    CUtlVectorRaw m_VecData; // +0x28
};

struct UtlRBTree16
{
    u64           m_q00;
    CUtlMemoryRaw m_Memory;  // +0x08
    u16           m_Head;    // +0x20
    u16           m_Root;    // +0x22
    u16           m_w24;     // +0x24
    u16           m_w26;     // +0x26
};

extern "C" {
extern void CNetChan_Shutdown(void* self, const char* reason, u8 bBad, u8 bUnused);
extern void DeleteSized(void* p, u32 flags);
extern void CNetChan_PurgeStreams(void* self);
extern void OuterVec_PurgeElements(void* p);
extern void DualVecBase_Cleanup(void* p);
extern void FreeSized(void* p, size_t sz);

extern void* g_vtable_DualVecBase;
extern void* g_vtable_CLC_SetClientEntitlements;

extern CUtlVectorRaw g_GlobalVecA;
extern CUtlVectorRaw g_GlobalVecB;
extern s32           g_GlobalLeakCount;
extern void        (*g_pfnLeakWarn)(const char*, s32);
extern const char    g_szLeakFmt[];
extern u8            g_GlobalPool[0x30];
extern UtlRBTree16   g_GlobalTree;
extern void          Pool_Free(void* p);
extern void          RBTree_PurgeNodes(void* p);

// Tears down global engine vectors, logs any non-zero leak count, frees the pool,
// and purges the global RB-tree.
// @decomp va=0x14024c000 symbol=EngineGlobals_Teardown status=cleaned name=EngineGlobals_Teardown subsys=engine_core
void EngineGlobals_Teardown()
{
    g_GlobalVecA.ClearAndPurge();
    g_GlobalVecB.ClearAndPurge();
    if (g_GlobalLeakCount > 0 && g_pfnLeakWarn)
        g_pfnLeakWarn(g_szLeakFmt, g_GlobalLeakCount);
    Pool_Free(g_GlobalPool);
    RBTree_PurgeNodes(&g_GlobalTree);
    g_GlobalTree.m_Root = 0xFFFF;
    g_GlobalTree.m_Memory.Purge();
    g_GlobalTree.m_w26 = 0xFFFF;
    g_GlobalTree.m_Memory.Purge();
}

// Shuts down a CNetChan, deletes its optional sub-object, and purges its queues and buffers.
// @decomp va=0x14025f5d0 symbol=CNetChan_Dtor status=cleaned name=CNetChan::~CNetChan subsys=engine_core
void CNetChan_Dtor(CNetChan* self)
{
    CNetChan_Shutdown(self, "NetChannel removed.", 1, 0);
    if (self->m_pSubChannel)
        DeleteSized(self->m_pSubChannel, 1);
    CNetChan_PurgeStreams(self);
    self->m_NetMsgList.ClearAndPurge();
    self->m_WaitList.ClearAndPurge();
    self->m_UnrelBuf.Purge();
    self->m_RecvStreamBuf.Purge();
    self->m_SendStreamBuf.Purge();
}

// Purges both the inner and nested outer vectors and clears the tag field.
// @decomp va=0x1401dae20 symbol=NestedVecOwner_Dtor status=cleaned name=NestedVecOwner::~NestedVecOwner subsys=engine_core
void NestedVecOwner_Dtor(NestedVecOwner* self)
{
    self->m_Inner.ClearAndPurge();
    OuterVec_PurgeElements(&self->m_Outer);
    self->m_Outer.m_Memory.Purge();
    self->m_Outer.m_Memory.Purge();
    self->m_nTag = 0;
}

// Purges each inner CUtlVectorRaw element, purges the outer buffer, and frees 0x28 bytes.
// @decomp va=0x14032cbf0 symbol=OuterVec_DestroyAndFree status=cleaned name=OuterVec_DestroyAndFree subsys=network
CUtlVectorRaw* OuterVec_DestroyAndFree(CUtlVectorRaw* self)
{
    s64 nCount = self->m_Size;
    for (s64 i = 0; i < nCount; ++i)
    {
        CUtlVectorRaw* pElem = (CUtlVectorRaw*)((u8*)self->m_Memory.m_pMemory + i * 0x20);
        pElem->m_Size = 0;
        pElem->m_Memory.Purge();
    }
    OuterVec_PurgeElements(self);
    self->m_Memory.Purge();
    self->m_Memory.Purge();
    DeleteSized(self, 0x28);
    return self;
}

// Restores DualVecBase vtable, runs cleanup, and purges both embedded vectors.
// @decomp va=0x14047c010 symbol=DualVecBase_Dtor status=cleaned name=DualVecBase::~DualVecBase subsys=engine_core
void DualVecBase_Dtor(DualVecBase* self)
{
    self->m_pVtable = &g_vtable_DualVecBase;
    DualVecBase_Cleanup(self);
    self->m_VecB.ClearAndPurge();
    self->m_VecA.ClearAndPurge();
}

// Scalar deleting destructor for CLC_SetClientEntitlements (0x48 bytes).
// @decomp va=0x140302740 symbol=CLC_SetClientEntitlements_ScalarDtor status=cleaned name=CLC_SetClientEntitlements::ScalarDeletingDtor subsys=network
CLC_SetClientEntitlements* CLC_SetClientEntitlements_ScalarDtor(CLC_SetClientEntitlements* self, u32 flags)
{
    self->m_VecData.ClearAndPurge();
    self->m_pVtable = &g_vtable_CLC_SetClientEntitlements;
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc()->Free(self);
        else
            FreeSized(self, 0x48);
    }
    return self;
}

} // extern "C"
