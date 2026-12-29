// Source Tier1/Engine/Network: Composite object destructors and container teardown helpers.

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

struct EngineSubObject
{
    void*         m_pVtable00;  // +0x00
    void*         m_pVtable08;  // +0x08
    u8            m_pad10[0x10];
    u8            m_Sub20[0x66];// +0x20
    u16           m_wFlags86;   // +0x86
    u8            m_Lock88[0x58]; // +0x88
    CUtlVectorRaw m_VecE0;      // +0xE0
};

extern "C" {
extern void EngineSubObject_ReleaseInterface(void* p);
extern void __declspec(dllimport) __stdcall DeleteCriticalSection_Lock(void* pLock);
extern void EngineSubObject_DestroySub20(void* p);
extern void* g_vtable_SubBase08;
extern void* g_vtable_SubBase08Alt;
extern void* g_vtable_SubBase00;

// Purges the trailing vector, optionally releases the secondary interface if flag 0x2 is set,
// destroys the embedded lock and sub-object, and restores base vtables.
// @decomp va=0x1401f5f60 symbol=EngineSubObject_Dtor status=cleaned name=EngineSubObject::~EngineSubObject subsys=engine_core
void EngineSubObject_Dtor(EngineSubObject* self)
{
    self->m_VecE0.ClearAndPurge();
    self->m_pVtable08 = &g_vtable_SubBase08;
    if (self->m_wFlags86 & 2)
    {
        EngineSubObject_ReleaseInterface(&self->m_pVtable08);
        self->m_wFlags86 |= 1;
    }
    DeleteCriticalSection_Lock(self->m_Lock88);
    self->m_pVtable08 = &g_vtable_SubBase08Alt;
    EngineSubObject_DestroySub20(self->m_Sub20);
    self->m_pVtable00 = &g_vtable_SubBase00;
}

} // extern "C"

struct BikEntry
{
    CUtlMemoryRaw m_Mem00;  // +0x00
    u64           m_q18;    // +0x18
    CUtlMemoryRaw m_Mem20;  // +0x20
    u8            m_pad38[0x40];
};
static_assert(sizeof(BikEntry) == 0x78, "BikEntry");

struct CBik
{
    u8        m_pad00[0x68];
    BikEntry* m_pElems; // +0x68
    s64       m_nAlloc; // +0x70
    s64       m_nGrow;  // +0x78
    s32       m_Size;   // +0x80
};

struct CSOAContainer
{
    u8    m_pad00[0x18];
    void* m_pData18;         // +0x18
    u8    m_pad20[0x488];
    void* m_pData4A8;        // +0x4A8
    void* m_pStreams[32];    // +0x4B0
};

extern "C" {
extern void __declspec(dllimport) __stdcall DeleteCriticalSection_Ent(void* pLock);
extern u8            g_EntitlementsLock[0x28];
extern CUtlVectorRaw g_EntVec1;
extern CUtlVectorRaw g_EntVec2;
extern CUtlVectorRaw g_EntVec3;
extern CUtlVectorRaw g_EntVec4;
extern CUtlVectorRaw g_EntVec5;
extern CUtlVectorRaw g_EntVec6;
extern CUtlVectorRaw g_EntVec7;

// Destroys the entitlements lock and purges all 7 entitlement tracking vectors.
// @decomp va=0x14022f210 symbol=Entitlements_Destroy status=cleaned name=Entitlements_Destroy subsys=network
void Entitlements_Destroy()
{
    DeleteCriticalSection_Ent(g_EntitlementsLock);
    g_EntVec1.ClearAndPurge();
    g_EntVec2.ClearAndPurge();
    g_EntVec3.ClearAndPurge();
    g_EntVec4.ClearAndPurge();
    g_EntVec5.ClearAndPurge();
    g_EntVec6.ClearAndPurge();
    g_EntVec7.ClearAndPurge();
}

// Purges each BikEntry's embedded buffers in reverse order, then frees the backing array.
// @decomp va=0x1402b2820 symbol=CBik_PurgeEntries status=cleaned name=CBik::PurgeEntries subsys=engine_core
void CBik_PurgeEntries(CBik* self)
{
    for (s32 i = self->m_Size - 1; i >= 0; --i)
    {
        BikEntry& e = self->m_pElems[i];
        e.m_Mem20.Purge();
        e.m_q18 = 0;
        e.m_Mem00.Purge();
    }
    self->m_Size = 0;
    if (self->m_nGrow >= 0)
    {
        if (self->m_pElems)
        {
            GetMemAlloc()->Free(self->m_pElems);
            self->m_pElems = nullptr;
        }
        self->m_nAlloc = 0;
    }
}

static FORCEINLINE void AlignedFree(void*& ptr)
{
    if (ptr)
    {
        uintptr_t base = (uintptr_t)ptr & ~7ULL;
        void* pRaw = ((void**)base)[-1];
        GetMemAlloc()->Free(pRaw);
        ptr = nullptr;
    }
}

// Frees the aligned header/metadata buffers and all 32 stream buffers in a CSOAContainer.
// @decomp va=0x14047f570 symbol=CSOAContainer_PurgeData status=cleaned name=CSOAContainer::PurgeData subsys=engine_core
void CSOAContainer_PurgeData(CSOAContainer* self)
{
    AlignedFree(self->m_pData4A8);
    AlignedFree(self->m_pData18);
    for (s32 i = 0; i < 32; ++i)
        AlignedFree(self->m_pStreams[i]);
}

} // extern "C"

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

static_assert(sizeof(CUtlVectorRaw) == 0x20, "CUtlVectorRaw");

struct HandleBackedObject
{
    void*         m_pVtable;  // +0x00
    u8            m_pad08[0x90];
    CUtlVectorRaw m_VecData;  // +0x98
    u8            m_padB8[0x08];
    u8            m_Lock[0x30]; // +0xC0
    void*         m_hEvent;   // +0xF0
    u8            m_bOwnsHandle; // +0xF8
};

struct PtrTableEntry
{
    u64   m_q00;  // +0x00
    void* m_pBuf; // +0x08
    u64   m_q10;  // +0x10
};
static_assert(sizeof(PtrTableEntry) == 0x18, "PtrTableEntry");

struct OuterVector
{
    CUtlVectorRaw* m_pMemory;          // +0x00
    s64            m_nAllocationCount; // +0x08
    s64            m_nGrowSize;        // +0x10
    s32            m_Size;             // +0x18
    u32            m_pad1C;            // +0x1C

    FORCEINLINE void PurgeMemory()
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

struct NetTableContainer
{
    PtrTableEntry* m_pEntries; // +0x00
    u32            m_nCount;   // +0x08
    u32            m_pad0C;    // +0x0C
    OuterVector    m_Outer;    // +0x10
};

extern "C" {

extern void* g_vtable_HandleBackedObject;
extern void HandleBackedObject_Shutdown(void* pObj);
extern void __declspec(dllimport) __stdcall CloseHandle(void* hObj);
extern void __declspec(dllimport) __stdcall DeleteCriticalSection(void* pLock);
extern void HandleBackedObject_BaseDtor(void* pObj);
extern void OuterVector_PurgeElements(void* pVec);

// Destroys a HandleBackedObject: restores vtable, shuts down, optionally closes
// the owned OS handle, deletes the critical section, and purges its data vector.
// @decomp va=0x140268390 symbol=HandleBackedObject_Dtor status=cleaned name=HandleBackedObject::~HandleBackedObject subsys=engine_core
void HandleBackedObject_Dtor(HandleBackedObject* self)
{
    self->m_pVtable = &g_vtable_HandleBackedObject;
    HandleBackedObject_Shutdown(self);
    if (self->m_hEvent && self->m_bOwnsHandle)
        CloseHandle(self->m_hEvent);
    DeleteCriticalSection(self->m_Lock);
    self->m_VecData.ClearAndPurge();
    HandleBackedObject_BaseDtor(self);
}

static FORCEINLINE void FreeMem(void* p)
{
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    alloc->Free(p);
}

// Frees all entry buffers and the entry array, then purges every inner vector
// and the backing array of m_Outer.
// @decomp va=0x14033e2a0 symbol=NetTableContainer_Destroy status=cleaned name=NetTableContainer::~NetTableContainer subsys=network
void NetTableContainer_Destroy(NetTableContainer* self)
{
    if (self->m_pEntries)
    {
        for (u32 i = 0; i < self->m_nCount; ++i)
        {
            void* p = self->m_pEntries[i].m_pBuf;
            if (p)
                FreeMem(p);
        }
        FreeMem(self->m_pEntries);
        self->m_pEntries = nullptr;
    }

    s64 nCount = self->m_Outer.m_Size;
    for (s64 i = 0; i < nCount; ++i)
    {
        CUtlVectorRaw* elem = &self->m_Outer.m_pMemory[i];
        elem->m_Size = 0;
        elem->m_Memory.Purge();
    }

    OuterVector_PurgeElements(&self->m_Outer);
    self->m_Outer.PurgeMemory();
    self->m_Outer.PurgeMemory();
}

} // extern "C"
