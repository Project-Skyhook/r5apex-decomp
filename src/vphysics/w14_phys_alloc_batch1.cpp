// Physics container teardown, texture release, and surface cache helpers

#include "tier0/platform.h"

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

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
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
                    IMemAlloc* a = g_pMemAlloc;
                    if (!a)
                    {
                        a = CreateGlobalMemAlloc();
                        g_pMemAlloc = a;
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
    extern "C" void FreeSized_14117fcf0(void* p, u64 sz);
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

using namespace PhysTeardownCacheImpl;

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
        FreeSized_14117fcf0(self, 0x40);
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
