// VPhysics collision sets, object pair hashes, and IVP hash tables

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// External runtime / engine interfaces & symbols
// ---------------------------------------------------------------------------

class IMemAlloc
{
public:
    virtual void* Alloc_0(size_t nSize) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_2(void* pMem, size_t nSize) = 0;
    virtual void* Realloc_3(void* pMem, size_t nSize) = 0;
    virtual void  Free_4(void* pMem) = 0;
    virtual void  Free(void* pMem) = 0;
    virtual size_t GetSize(void* pMem) = 0;
};

extern "C" {
    IMemAlloc* g_pMemAlloc;
    IMemAlloc* CreateGlobalMemAlloc();

    void Physics_OperatorDelete(void* ptr, size_t size);
    const char* CUtlSymbolTable_String(void* table, const u16* sym);
    void* IVP_CFEP_Hash_FindElem(void* hash, const void* elem);
    void IVP_Collision_Filter_Exclusive_Pair_Disable(void* filter, void* obj0, void* obj1);
    void CObjectPairHash_AddObjectToHash(void* self, void* obj0, void* obj1);
    void IVP_VHash_Dtor(void* self);
    void IVP_VHash_Rehash(void* self, int new_size);
    void CPhysicsInterface_Dtor(void* self);
    void IVP_VHash_Store_Destroy(void* hash);
    void CObjectPairHash_PoolDtor(void* pool);

    extern void* g_IVP_Collision_Filter_vftable;
    extern void* g_CVoidPairHash_vftable;
    extern void* g_IPhysicsObjectPairHash_vftable;
    extern void* g_CObjectPairHash_vftable;
    extern void* g_IPhysicsCollisionSet_vftable;
}

// ---------------------------------------------------------------------------
// VPhysics / IVP classes
// ---------------------------------------------------------------------------

class IPhysicsCollisionSet
{
public:
    virtual ~IPhysicsCollisionSet() = 0;
};

struct CPhysicsCollisionSet
{
    void* vftable;
    u32 m_bits[32];
};

struct IVP_CFEP_Objectpair
{
    void* object0;
    void* object1;
};

struct IVP_VHash_Elem
{
    u32   hash_index;
    u32   _pad;
    void* elem;
};

class IVP_VHash
{
public:
    virtual s32 compare(void* elem0, void* elem1) const = 0;
    virtual ~IVP_VHash() = 0;

    s32 size_mm;
    u32 nelems : 24;
    u32 dont_free : 8;
    IVP_VHash_Elem* elems;
};

struct IVP_VHash_Store_Elem
{
    u32   hash_index;
    u32   _pad;
    void* key_elem;
    void* elem;
};

struct IVP_VHash_Store
{
    s32 size;
    s32 size_mm;
    s32 nelems;
    s32 _pad;
    IVP_VHash_Store_Elem* elems_store;
};

class IVP_Collision_Filter
{
public:
    virtual s32 check_objects_for_collision_detection(void* obj0, void* obj1) = 0;
};

struct IVP_Collision_Filter_Exclusive_Pair
{
    void* vftable;
    IVP_VHash* hash_table;
};

class IPhysicsObjectPairHash
{
public:
    virtual ~IPhysicsObjectPairHash() = 0;
    virtual void AddObjectPair(void* pObject0, void* pObject1) = 0;
    virtual void RemoveObjectPair(void* pObject0, void* pObject1) = 0;
    virtual bool IsObjectPairInHash(void* pObject0, void* pObject1) = 0;
};

struct CObjectPairHash
{
    void* vftable;
    IVP_Collision_Filter_Exclusive_Pair m_filter;
    IVP_VHash_Store* m_pObjectListHash;
    u8 m_pool[0x60];
};

struct CPhysicsSurfaceProps
{
    void* vftable;
    u8 m_SymbolTable[1];
};

struct CPhysicsInterface
{
    void* vftable;
    CPhysicsCollisionSet* m_pCollisionSetsMemory;
    s64 m_nCollisionSetsAllocCount;
    s64 m_nCollisionSetsGrowSize;
    s32 m_nCollisionSetsCount;
    s32 _pad24;
    IVP_VHash_Store* m_pCollisionSetHash;
};

// ---------------------------------------------------------------------------
// CPhysicsCollisionSet
// ---------------------------------------------------------------------------

// @decomp va=0x14058eff0 symbol=CPhysicsCollisionSet_ShouldCollide status=cleaned name=CPhysicsCollisionSet::ShouldCollide subsys=physics
extern "C" DECOMP_NOINLINE bool CPhysicsCollisionSet_ShouldCollide(CPhysicsCollisionSet* self, int index0, int index1)
{
    return (self->m_bits[index0] & (1u << index1)) != 0;
}

// @decomp va=0x14058ef90 symbol=CPhysicsCollisionSet_EnableCollisions status=cleaned name=CPhysicsCollisionSet::EnableCollisions subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsCollisionSet_EnableCollisions(CPhysicsCollisionSet* self, int index0, int index1)
{
    self->m_bits[index0] |= (1 << index1);
    self->m_bits[index1] |= (1 << index0);
}

// @decomp va=0x14058efc0 symbol=CPhysicsCollisionSet_DisableCollisions status=cleaned name=CPhysicsCollisionSet::DisableCollisions subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsCollisionSet_DisableCollisions(CPhysicsCollisionSet* self, int index0, int index1)
{
    self->m_bits[index0] &= ~(1 << index1);
    self->m_bits[index1] &= ~(1 << index0);
}

// @decomp va=0x14058ef60 symbol=IPhysicsCollisionSet_ScalarDtor status=cleaned name=IPhysicsCollisionSet::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IPhysicsCollisionSet_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IPhysicsCollisionSet_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x14058f000 symbol=CPhysicsCollisionSet_ScalarDtor status=cleaned name=CPhysicsCollisionSet::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysicsCollisionSet_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IPhysicsCollisionSet_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, sizeof(CPhysicsCollisionSet));
    }
    return self;
}

// ---------------------------------------------------------------------------
// IVP_Collision_Filter / IVP_CFEP_Hash / CVoidPairHash
// ---------------------------------------------------------------------------

// @decomp va=0x140588810 symbol=IVP_Collision_Filter_ScalarDtor status=cleaned name=IVP_Collision_Filter::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_Collision_Filter_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_Collision_Filter_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x140588840 symbol=IVP_CFEP_Hash_compare status=cleaned name=IVP_CFEP_Hash::compare subsys=physics
extern "C" DECOMP_NOINLINE s32 IVP_CFEP_Hash_compare(void* self, const IVP_CFEP_Objectpair* elem0, const IVP_CFEP_Objectpair* elem1)
{
    (void)self;
    if (elem0->object0 != elem1->object0)
        return 0;
    return elem0->object1 == elem1->object1;
}

// @decomp va=0x140588bb0 symbol=IVP_CFEP_check_objects status=cleaned name=IVP_Collision_Filter_Exclusive_Pair::check_objects_for_collision_detection subsys=physics
extern "C" DECOMP_NOINLINE s32 IVP_CFEP_check_objects(IVP_Collision_Filter_Exclusive_Pair* self, void* obj0, void* obj1)
{
    IVP_CFEP_Objectpair pair;
    if (obj1 > obj0)
    {
        pair.object0 = obj0;
        pair.object1 = obj1;
    }
    else
    {
        pair.object0 = obj1;
        pair.object1 = obj0;
    }
    return IVP_CFEP_Hash_FindElem(self->hash_table, &pair) == nullptr;
}

// @decomp va=0x140588bf0 symbol=CVoidPairHash_VectorDtor status=cleaned name=CVoidPairHash::VectorDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* CVoidPairHash_VectorDtor(IVP_Collision_Filter_Exclusive_Pair* self, u32 flags)
{
    self->vftable = &g_CVoidPairHash_vftable;
    if (self->hash_table)
    {
        delete self->hash_table;
    }
    self->hash_table = nullptr;
    self->vftable = &g_IVP_Collision_Filter_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, sizeof(IVP_Collision_Filter_Exclusive_Pair));
    }
    return self;
}

// ---------------------------------------------------------------------------
// CObjectPairHash / IPhysicsObjectPairHash
// ---------------------------------------------------------------------------

// @decomp va=0x14058d560 symbol=IPhysicsObjectPairHash_ScalarDtor status=cleaned name=IPhysicsObjectPairHash::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IPhysicsObjectPairHash_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IPhysicsObjectPairHash_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x14058dea0 symbol=CObjectPairHash_IsObjectPairInHash status=cleaned name=CObjectPairHash::IsObjectPairInHash subsys=physics
extern "C" DECOMP_NOINLINE bool CObjectPairHash_IsObjectPairInHash(CObjectPairHash* self, void* pObject0, void* pObject1)
{
    IVP_Collision_Filter* filter = reinterpret_cast<IVP_Collision_Filter*>(&self->m_filter);
    return filter->check_objects_for_collision_detection(pObject0, pObject1) == 0;
}

// @decomp va=0x14058dcd0 symbol=CObjectPairHash_AddObjectPair status=cleaned name=CObjectPairHash::AddObjectPair subsys=physics
extern "C" DECOMP_NOINLINE void CObjectPairHash_AddObjectPair(CObjectPairHash* self, void* pObject0, void* pObject1)
{
    IPhysicsObjectPairHash* iface = reinterpret_cast<IPhysicsObjectPairHash*>(self);
    if (!iface->IsObjectPairInHash(pObject0, pObject1))
    {
        IVP_Collision_Filter_Exclusive_Pair_Disable(&self->m_filter, pObject0, pObject1);
        CObjectPairHash_AddObjectToHash(self, pObject0, pObject1);
        CObjectPairHash_AddObjectToHash(self, pObject1, pObject0);
    }
}

// @decomp va=0x14058e730 symbol=CObjectPairHash_VectorDtor status=cleaned name=CObjectPairHash::VectorDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* CObjectPairHash_VectorDtor(CObjectPairHash* self, u32 flags)
{
    self->vftable = &g_CObjectPairHash_vftable;
    if (self->m_pObjectListHash)
    {
        IVP_VHash_Store_Destroy(self->m_pObjectListHash);
    }
    CObjectPairHash_PoolDtor(self->m_pool);
    self->m_filter.vftable = &g_CVoidPairHash_vftable;
    if (self->m_filter.hash_table)
    {
        delete self->m_filter.hash_table;
    }
    self->m_filter.hash_table = nullptr;
    self->m_filter.vftable = &g_IVP_Collision_Filter_vftable;
    self->vftable = &g_IPhysicsObjectPairHash_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, sizeof(CObjectPairHash));
    }
    return self;
}

// ---------------------------------------------------------------------------
// IVP_VHash
// ---------------------------------------------------------------------------

// @decomp va=0x14058a7b0 symbol=IVP_VHash_find_elem status=cleaned name=IVP_VHash::find_elem subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_VHash_find_elem(IVP_VHash* self, void* elem, u32 hash_index)
{
    int pos = static_cast<int>(hash_index) & self->size_mm;
    for (;; pos = (pos + 1) & self->size_mm)
    {
        IVP_VHash_Elem* e = &self->elems[pos];
        void* e_elem = e->elem;
        if (!e_elem)
            return nullptr;
        if ((e->hash_index | 0x80000000u) == hash_index)
        {
            if (self->compare(e_elem, elem))
                return e->elem;
        }
    }
}

// ---------------------------------------------------------------------------
// CPhysicsSurfaceProps / CPhysicsInterface
// ---------------------------------------------------------------------------

// @decomp va=0x14058ffb0 symbol=CPhysicsSurfaceProps_GetString status=cleaned name=CPhysicsSurfaceProps::GetString subsys=physics
extern "C" DECOMP_NOINLINE const char* CPhysicsSurfaceProps_GetString(CPhysicsSurfaceProps* self, u16 sym)
{
    u16 local = sym;
    return CUtlSymbolTable_String(self->m_SymbolTable, &local);
}
