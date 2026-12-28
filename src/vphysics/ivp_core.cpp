// IVP physics core, collision surfaces, compact surface helpers, and point hash comparison

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// External runtime / engine symbols
// ---------------------------------------------------------------------------

struct Vector
{
    f32 x;
    f32 y;
    f32 z;
};

struct IVP_Compact_Surface
{
    Vector mass_center;
    Vector rotation_inertia;
    f32 upper_limit_radius;
    u32 byte_size;
    s32 offset_ledgetree_root;
};

struct CPhysCollideCompactSurface
{
    void** vftable;
    IVP_Compact_Surface* m_pCompactSurface;
    IVP_Compact_Surface* m_pTreeSurface;
    u8 _pad18[0x20];
    Vector m_orthoAreas;
};

struct CPhysCollideBoxEntry
{
    u8 _pad00[0x18];
    void* pCollide;
};

struct CPhysicsCollision
{
    void** vftable;
    u8 _pad08[0x08];
    CPhysCollideBoxEntry* m_pBoxCache;
    u8 _pad18[0x10];
    s32 m_nBoxCacheCount;
};

struct vcollide_t
{
    u16 solidCount : 15;
    u16 isPacked : 1;
    u16 descSize;
    u32 _pad04;
    class CPhysCollideObj** solids;
    char* pKeyValues;
};

class IPhysCollideVTable
{
public:
    virtual void* ScalarDtor(u32 flags) = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual s32 CollideSize() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual Vector* GetMassCenter(Vector* pOut) = 0;
};

class CPhysCollideObj
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Destroy() = 0;
};

struct IVP_PointKey
{
    u64 xy;
    u32 z;
};

extern "C" {
    void Physics_OperatorDelete(void* ptr, size_t size);
    void* IVP_Compact_Ledge_GetRoot(void* ledgeTreeRoot);
    void* VPhysicsKeyParserCreate(const char* pKeyData, bool isPacked);

    f32 g_flIVPToHL;

    extern void* g_IVP_BetterDebugmanager_vftable;
    extern void* g_IVP_Material_vftable;
    extern void* g_IVP_Material_Manager_vftable;
    extern void* g_IVP_SurfaceManager_vftable;
    extern void* g_IPhysicsCollision_vftable;
    extern void* g_IPhysCollide_vftable;
}

// ---------------------------------------------------------------------------
// IVP interface scalar deleting destructors & point hash
// ---------------------------------------------------------------------------

// @decomp va=0x14054e7b0 symbol=IVP_point_hash_compare status=cleaned name=IVP_point_hash::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE s32 IVP_point_hash_compare(void* self, const IVP_PointKey* elem0, const IVP_PointKey* elem1)
{
    (void)self;
    s64 diff = static_cast<s64>(elem0->xy - elem1->xy);
    if (diff == 0)
    {
        diff = static_cast<s64>(elem0->z) - static_cast<s64>(elem1->z);
    }
    return diff == 0;
}

// @decomp va=0x140589580 symbol=IVP_BetterDebugmanager_ScalarDtor status=cleaned name=IVP_BetterDebugmanager::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_BetterDebugmanager_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_BetterDebugmanager_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x2010);
    }
    return self;
}

// @decomp va=0x1405895b0 symbol=IVP_Material_ScalarDtor status=cleaned name=IVP_Material::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_Material_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_Material_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x10);
    }
    return self;
}

// @decomp va=0x1405895f0 symbol=IVP_Material_Manager_ScalarDtor status=cleaned name=IVP_Material_Manager::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_Material_Manager_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_Material_Manager_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x10);
    }
    return self;
}

// @decomp va=0x1405896d0 symbol=IVP_Material_Simple_ScalarDtor status=cleaned name=IVP_Material_Simple::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_Material_Simple_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_Material_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x28);
    }
    return self;
}

// @decomp va=0x140589740 symbol=IVP_SurfaceManager_ScalarDtor status=cleaned name=IVP_SurfaceManager::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_SurfaceManager_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_SurfaceManager_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x140589770 symbol=IVP_SurfaceManager_Polygon_ScalarDtor status=cleaned name=IVP_SurfaceManager_Polygon::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IVP_SurfaceManager_Polygon_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_SurfaceManager_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x10);
    }
    return self;
}

// @decomp va=0x14058acc0 symbol=IPhysicsCollision_ScalarDtor status=cleaned name=IPhysicsCollision::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IPhysicsCollision_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IPhysicsCollision_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x14058acf0 symbol=IPhysCollide_ScalarDtor status=cleaned name=IPhysCollide::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IPhysCollide_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IPhysCollide_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// ---------------------------------------------------------------------------
// CPhysCollideCompactSurface
// ---------------------------------------------------------------------------

// @decomp va=0x14058ae20 symbol=CPhysCollideCompactSurface_GetRadius status=cleaned name=CPhysCollideCompactSurface::vfunc_10 subsys=physics
extern "C" DECOMP_NOINLINE f32 CPhysCollideCompactSurface_GetRadius(CPhysCollideCompactSurface* self)
{
    return g_flIVPToHL * self->m_pTreeSurface->upper_limit_radius;
}

// @decomp va=0x14058b400 symbol=CPhysCollideCompactSurface_GetRoot status=cleaned name=CPhysCollideCompactSurface::vfunc_2 subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysCollideCompactSurface_GetRoot(CPhysCollideCompactSurface* self)
{
    IVP_Compact_Surface* surf = self->m_pCompactSurface;
    return IVP_Compact_Ledge_GetRoot(reinterpret_cast<u8*>(surf) + surf->offset_ledgetree_root);
}

// @decomp va=0x14058b580 symbol=CPhysCollideCompactSurface_SetOrthographicAreas status=cleaned name=CPhysCollideCompactSurface::vfunc_9 subsys=physics
extern "C" DECOMP_NOINLINE void CPhysCollideCompactSurface_SetOrthographicAreas(CPhysCollideCompactSurface* self, const Vector* pAreas)
{
    self->m_orthoAreas.x = pAreas->x;
    self->m_orthoAreas.y = pAreas->y;
    self->m_orthoAreas.z = pAreas->z;
}

// ---------------------------------------------------------------------------
// CPhysicsCollision
// ---------------------------------------------------------------------------

// @decomp va=0x14058cd80 symbol=CPhysicsCollision_DestroyCollide status=cleaned name=CPhysicsCollision::vfunc_3 subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsCollision_DestroyCollide(CPhysicsCollision* self, IPhysCollideVTable* pCollide)
{
    for (s32 i = self->m_nBoxCacheCount - 1; i >= 0; --i)
    {
        if (self->m_pBoxCache[i].pCollide == pCollide)
            return;
    }
    if (pCollide)
    {
        pCollide->ScalarDtor(1);
    }
}

// @decomp va=0x14058d2e0 symbol=CPhysicsCollision_VCollideUnload status=cleaned name=CPhysicsCollision::vfunc_24 subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsCollision_VCollideUnload(CPhysicsCollision* self, vcollide_t* pVCollide)
{
    (void)self;
    for (s32 i = 0; i < pVCollide->solidCount; ++i)
    {
        pVCollide->solids[i]->Destroy();
    }
}

// @decomp va=0x14058d3c0 symbol=CPhysicsCollision_VCollideGetKeyValues status=cleaned name=CPhysicsCollision::vfunc_15 subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysicsCollision_VCollideGetKeyValues(CPhysicsCollision* self, vcollide_t* pVCollide)
{
    (void)self;
    return VPhysicsKeyParserCreate(pVCollide->pKeyValues, pVCollide->isPacked != 0);
}

// @decomp va=0x14058d3d0 symbol=CPhysicsCollision_CollideGetMassCenter status=cleaned name=CPhysicsCollision::vfunc_9 subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsCollision_CollideGetMassCenter(CPhysicsCollision* self, IPhysCollideVTable* pCollide, Vector* pOutMassCenter)
{
    (void)self;
    Vector tmp;
    Vector* pRes = pCollide->GetMassCenter(&tmp);
    *reinterpret_cast<u32*>(&pOutMassCenter->x) = *reinterpret_cast<u32*>(&pRes->x);
    *reinterpret_cast<u32*>(&pOutMassCenter->y) = *reinterpret_cast<u32*>(&pRes->y);
    *reinterpret_cast<u32*>(&pOutMassCenter->z) = *reinterpret_cast<u32*>(&pRes->z);
}
