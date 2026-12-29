// Physics container, collision set, cache, and resource teardown destructors.

#include "tier0/platform.h"

// Physics container teardown helpers


namespace PhysContainerTeardownImpl
{
    extern "C" void FreeSized_14117fcf0(void* p, u64 sz);
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!PhysContainerTeardownImpl::g_pMemAlloc)
            PhysContainerTeardownImpl::g_pMemAlloc = PhysContainerTeardownImpl::CreateGlobalMemAlloc();
        return reinterpret_cast<IMemAlloc*>(PhysContainerTeardownImpl::g_pMemAlloc);
    }

    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;
        s64 m_nAllocationCount;
        s64 m_nGrowSize;

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    MemAlloc()->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    extern "C" void FreeSized_14117fcf0(void* p, u64 sz);
    struct Obj5a81d0
    {
        u8 pad00[0x10];
        UtlMem<void*> m_mem; // +0x10
        s32 m_size;          // +0x28
    };

    extern "C" void Fn_14059a120(void* p, u8 flag);
    extern "C" void Fn_14059a460(void* p);
    extern "C" void Fn_1402da030(void* p);
    struct Obj59a070
    {
        UtlMem<u8> m_mem; // +0x00
        s32 m_size;       // +0x18
        s32 pad1c;
        u8 sub20[1];      // +0x20
    };
}

namespace PhysContainerTeardownImpl {

// @decomp va=0x1405a81d0 symbol=PhysPtrVector_Dtor status=cleaned name=sub_1405a81d0 subsys=physics
extern "C" DECOMP_NOINLINE void PhysPtrVector_Dtor(Obj5a81d0* __restrict self)
{
    for (s32 i = 0; i < self->m_size; ++i)
        FreeSized_14117fcf0(self->m_mem.m_pMemory[i], 1);
    self->m_size = 0;
    self->m_mem.Purge();
    self->m_mem.Purge();
}

// @decomp va=0x14059a070 symbol=PhysContainer_Dtor status=cleaned name=sub_14059a070 subsys=physics
extern "C" DECOMP_NOINLINE void PhysContainer_Dtor(Obj59a070* __restrict self)
{
    Fn_14059a120(self, 0);
    Fn_14059a460(self->sub20);
    Fn_1402da030(self->sub20);
    self->m_size = 0;
    self->m_mem.Purge();
    self->m_mem.Purge();
}
} // namespace PhysContainerTeardownImpl

// ---------------------------------------------------------------------------

// Physics container teardown, texture release, and surface cache helpers


namespace PhysTeardownCacheImpl
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };


    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!PhysContainerTeardownImpl::g_pMemAlloc)
            PhysContainerTeardownImpl::g_pMemAlloc = PhysContainerTeardownImpl::CreateGlobalMemAlloc();
        return reinterpret_cast<IMemAlloc*>(PhysContainerTeardownImpl::g_pMemAlloc);
    }

    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;           // +0x00
        s64 m_nAllocationCount; // +0x08
        s64 m_nGrowSize;        // +0x10

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    IMemAlloc* a = reinterpret_cast<IMemAlloc*>(PhysContainerTeardownImpl::g_pMemAlloc);
                    if (!a)
                    {
                        a = reinterpret_cast<IMemAlloc*>(PhysContainerTeardownImpl::CreateGlobalMemAlloc());
                        PhysContainerTeardownImpl::g_pMemAlloc = reinterpret_cast<PhysContainerTeardownImpl::IMemAlloc*>(a);
                    }
                    a->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    // 0x1405ad620 - CPickupList::LevelShutdownPostEntity
    extern "C" void Fn_1406b3190(void* p);
    struct RbTreeHeader
    {
        UtlMem<u8> m_mem;  // +0x00
        s32 m_size;        // +0x18
        u16 m_root;        // +0x1C
        u16 m_numElems;    // +0x1E
        u16 m_firstFree;   // +0x20
        u16 m_lastAlloc;   // +0x22
        u32 pad24;
        u8* m_pElems;      // +0x28

        FORCEINLINE void RemoveAll()
        {
            Fn_1406b3190(this);
            m_mem.Purge();
            m_firstFree = 0;
            m_lastAlloc = 0xFFFF;
            m_root = 0xFFFF;
            m_pElems = m_mem.m_pMemory;
        }
    };
    struct PickupListObj
    {
        u8 pad00[0x18];
        RbTreeHeader m_tree; // +0x18
    };

    // 0x1405a1670 - CVTFTexture::vfunc_58
    struct VTFObj
    {
        u8 pad00[0x2C];
        s32 m_nSize;     // +0x2C
        u8 pad30[0x08];
        void* m_pData;   // +0x38
    };
    extern "C" void VTF_ReleaseSlotTables_1405a1570(void* self);

    // 0x1405b4750 - CAnimateSpecificTexture::vfunc_5
    extern "C" const char g_vtbl_5b4750[];
    struct AnimTexObj
    {
        const char* vtbl; // +0x00
        u64 f08;          // +0x08
        s32 f10;          // +0x10
        u8 pad14[0x0C];
        UtlMem<u8> m_mem; // +0x20
        u64 f38;          // +0x38
    };

    // 0x14058f600 / 0x14058f070 - CPhysicsInterface collision sets
    struct CollisionSetElem
    {
        virtual void Destroy(s32 flags) = 0; // +0x00
        u8 pad08[0x80];
    };
    static_assert(sizeof(CollisionSetElem) == 0x88, "size");

    extern "C" void FreeHash_14058e7c0(void* p);
    extern "C" const char g_vtbl_58f070[];
    struct PhysCollisionSetMgr
    {
        const char* vtbl;               // +0x00
        UtlMem<CollisionSetElem> m_mem; // +0x08
        s32 m_size;                     // +0x20
        u32 pad24;
        void* m_pHash;                  // +0x28
    };

    // 0x1405442a0 - CMatSystemSurface::vfunc_153
    extern "C" UtlMem<u8> g_surfMem_5442a0;
    extern "C" s32 g_surfSize_5442a0;
    struct SurfEntry
    {
        u64 pad00;
        void* pSub; // +0x08
    };
    extern "C" SurfEntry** g_surfPtrs_5442a0;
    extern "C" s32 g_surfPtrCount_5442a0;
    extern "C" void FreeSurfSub_140001b90(void* p);
}

namespace PhysTeardownCacheImpl {

// @decomp va=0x1405ad620 symbol=CPickupList_LevelShutdownPostEntity status=cleaned name=CPickupList::LevelShutdownPostEntity subsys=physics
extern "C" DECOMP_NOINLINE void CPickupList_LevelShutdownPostEntity(PickupListObj* __restrict self)
{
    self->m_tree.RemoveAll();
}

// @decomp va=0x1405a1670 symbol=CVTFTexture_FreeData status=cleaned name=CVTFTexture::FreeData subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_FreeData(VTFObj* self, bool releaseTables)
{
    if (self->m_nSize)
    {
        void* p = self->m_pData;
        MemAlloc()->Free(p);
        self->m_nSize = 0;
    }
    self->m_pData = nullptr;
    if (releaseTables)
        VTF_ReleaseSlotTables_1405a1570(self);
}

// @decomp va=0x1405b4750 symbol=CAnimateSpecificTexture_ScalarDtor status=cleaned name=CAnimateSpecificTexture::ScalarDeletingDtor subsys=physics
extern "C" DECOMP_NOINLINE AnimTexObj* CAnimateSpecificTexture_ScalarDtor(AnimTexObj* __restrict self, u32 flags)
{
    self->f38 = 0;
    self->m_mem.Purge();
    self->f08 = 0;
    self->vtbl = g_vtbl_5b4750;
    self->f10 = -1;
    if (flags & 1)
        PhysContainerTeardownImpl::FreeSized_14117fcf0(self, 0x40);
    return self;
}

// @decomp va=0x14058f600 symbol=CPhysicsInterface_DestroyAllCollisionSets status=cleaned name=CPhysicsInterface::DestroyAllCollisionSets subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsInterface_DestroyAllCollisionSets(PhysCollisionSetMgr* __restrict self)
{
    for (s64 i = self->m_size - 1; i >= 0; --i)
        self->m_mem.m_pMemory[i].Destroy(0);
    self->m_size = 0;
    self->m_mem.Purge();
    if (self->m_pHash)
        FreeHash_14058e7c0(self->m_pHash);
    self->m_pHash = nullptr;
}

// @decomp va=0x14058f070 symbol=CPhysicsCollisionSetMgr_Dtor status=cleaned name=CPhysicsCollisionSetMgr::~CPhysicsCollisionSetMgr subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsCollisionSetMgr_Dtor(PhysCollisionSetMgr* __restrict self)
{
    for (s64 i = self->m_size - 1; i >= 0; --i)
        self->m_mem.m_pMemory[i].Destroy(0);
    self->m_size = 0;
    self->m_mem.Purge();
    self->m_mem.Purge();
    self->vtbl = g_vtbl_58f070;
}

// @decomp va=0x1405442a0 symbol=CMatSystemSurface_ClearCache status=cleaned name=CMatSystemSurface::ClearCache subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_ClearCache()
{
    g_surfSize_5442a0 = 0;
    g_surfMem_5442a0.Purge();
    for (s32 i = 0; i < g_surfPtrCount_5442a0; ++i)
    {
        SurfEntry* e = g_surfPtrs_5442a0[i];
        if (e->pSub)
        {
            FreeSurfSub_140001b90(e->pSub);
            e->pSub = nullptr;
        }
    }
}
} // namespace PhysTeardownCacheImpl

// ---------------------------------------------------------------------------

// Physics multi-container destructors and process release


namespace PhysDtorsImpl
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };


    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;           // +0x00
        s64 m_nAllocationCount; // +0x08
        s64 m_nGrowSize;        // +0x10

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    IMemAlloc* a = reinterpret_cast<IMemAlloc*>(PhysContainerTeardownImpl::g_pMemAlloc);
                    if (!a)
                    {
                        a = reinterpret_cast<IMemAlloc*>(PhysContainerTeardownImpl::CreateGlobalMemAlloc());
                        PhysContainerTeardownImpl::g_pMemAlloc = reinterpret_cast<PhysContainerTeardownImpl::IMemAlloc*>(a);
                    }
                    a->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    // 0x1405aa490 (525 B)
    extern "C" const char g_vtbl_5aa490[];
    extern "C" void Fn_14083b410(void* p);
    struct Obj5aa490
    {
        const char* vtbl;   // +0x00
        u8 pad08[0x228];
        UtlMem<u8> m_mem1;  // +0x230
        s32 m_size1;        // +0x248
        u32 pad24c;
        UtlMem<u8> m_mem2;  // +0x250
        s32 m_size2;        // +0x268
        u32 pad26c;
        UtlMem<u8> m_mem3;  // +0x270
        s32 m_size3;        // +0x288
    };

    // 0x140597c80 (512 B)
    extern "C" void Fn_14059a7b0(void* p);
    extern "C" void Fn_14059a070(void* p);
    extern "C" const char g_vtbl_597c80[];
    struct Obj597c80
    {
        const char* vtbl;    // +0x00
        UtlMem<u8> m_mem08;  // +0x08
        s32 m_size20;        // +0x20
        u32 pad24;
        UtlMem<u8> m_mem28;  // +0x28
        s32 m_size40;        // +0x40
        u8 pad44[0x14];
        u8 sub58[0x78];      // +0x58
        UtlMem<u8> m_memD0;  // +0xD0
        u8 padE8[0x48];
        UtlMem<u8> m_mem130; // +0x130
    };

    // 0x14059ee70 (375 B) - CProcess::Release
    struct ProcessPool
    {
        u8 pad00[0x08];
        u8 m_list[0x28];   // +0x08
        void* m_pFreeHead; // +0x30
    };
    struct ProcessFreeNode
    {
        u8 pad00[0x10];
        void* m_pNext; // +0x10
    };
    extern "C" void (__stdcall *g_pfnCloseHandle)(void*);
    extern "C" void ListRemove_14059fb30(void* list, void* node);
    struct ProcessObj
    {
        virtual void v0() = 0;
        virtual void Stop() = 0;  // +0x08
        void* h08;                // +0x08
        void* h10;                // +0x10
        void* h18;                // +0x18
        void* h20;                // +0x20
        void* h28;                // +0x28
        void* h30;                // +0x30
        u8 pad38[0x08];
        UtlMem<u8> m_buf40;       // +0x40
        s64 m_len58;              // +0x58
        u32 m_flags;              // +0x60
        u8 pad64[0x1C];
        UtlMem<u8> m_buf80;       // +0x80
        u8 pad98[0x58];
        UtlMem<u8> m_bufF0;       // +0xF0
        u8 pad108[0x40];
        ProcessPool* m_pPool;     // +0x148
        ProcessFreeNode* m_pNode; // +0x150
    };
}

namespace PhysDtorsImpl {

// @decomp va=0x1405aa490 symbol=PhysMultiBuf_Dtor status=cleaned name=sub_1405aa490 subsys=physics
extern "C" DECOMP_NOINLINE void PhysMultiBuf_Dtor(Obj5aa490* __restrict self)
{
    self->m_size3 = 0;
    self->m_mem3.Purge();
    self->m_mem3.Purge();
    self->m_size2 = 0;
    self->m_mem2.Purge();
    self->m_mem2.Purge();
    self->m_size1 = 0;
    self->m_mem1.Purge();
    self->m_mem1.Purge();
    self->vtbl = g_vtbl_5aa490;
    Fn_14083b410(self);
}

// @decomp va=0x140597c80 symbol=PhysContainerSet_Dtor status=cleaned name=sub_140597c80 subsys=physics
extern "C" DECOMP_NOINLINE void PhysContainerSet_Dtor(Obj597c80* __restrict self)
{
    Fn_14059a7b0(&self->m_mem130);
    self->m_mem130.Purge();
    self->m_mem130.Purge();
    self->m_memD0.Purge();
    Fn_14059a070(self->sub58);
    self->m_size40 = 0;
    self->m_mem28.Purge();
    self->m_mem28.Purge();
    self->m_size20 = 0;
    self->m_mem08.Purge();
    self->m_mem08.Purge();
    self->vtbl = g_vtbl_597c80;
}

// @decomp va=0x14059ee70 symbol=CProcess_Release status=cleaned name=CProcess::Release subsys=physics
extern "C" DECOMP_NOINLINE void CProcess_Release(ProcessObj* __restrict self)
{
    if ((self->m_flags & 8) == 0)
        self->Stop();
    g_pfnCloseHandle(self->h28);
    g_pfnCloseHandle(self->h30);
    g_pfnCloseHandle(self->h08);
    g_pfnCloseHandle(self->h10);
    g_pfnCloseHandle(self->h18);
    g_pfnCloseHandle(self->h20);
    ProcessFreeNode* node = self->m_pNode;
    ProcessPool* pool = self->m_pPool;
    ListRemove_14059fb30(pool->m_list, node);
    node->m_pNext = pool->m_pFreeHead;
    pool->m_pFreeHead = node;
    self->m_bufF0.Purge();
    self->m_buf80.Purge();
    self->m_len58 = 0;
    self->m_buf40.Purge();
    PhysContainerTeardownImpl::FreeSized_14117fcf0(self, 0x158);
}
} // namespace PhysDtorsImpl