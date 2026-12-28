// Source Engine: CEngineTrace, CEngineTraceClient, CEntityListAlongRay, and CBrushSurface

#include "tier0/platform.h"
#include "mathlib/vector.h"

// ============================================================================
// External engine interfaces & types
// ============================================================================

struct ICollideable;

struct IHandleEntity
{
    virtual void          Slot00() = 0;         // +0x00
    virtual void          Slot01() = 0;         // +0x08
    virtual ICollideable* GetCollideable() = 0; // +0x10
};

struct CEntityListAlongRay
{
    void**         m_vtable;      // +0x00
    int            m_nCount;      // +0x08
    u32            m_pad0C;       // +0x0C
    IHandleEntity* m_pList[1024]; // +0x10
};

struct CBrushSurfaceData
{
    u64   m_pad00[2];
    void* m_pMaterial; // +0x10
};

struct CBrushSurface
{
    u64                m_pad00;
    CBrushSurfaceData* m_pData;              // +0x08
    float              m_texVecs[2][4];      // +0x10..0x2F
    float              m_lightmapVecs[2][4]; // +0x30..0x4F
};

struct CPhysicsQueryTable
{
    u8 data[72];
};

extern "C" {
extern u8                  g_ClientSpatialAccel[64];
extern CPhysicsQueryTable* g_pPhysicsQueryTable;
extern void                PhysicsCollisionQuery_Internal(CPhysicsQueryTable* pEntry, void* pQuery);
}

// ============================================================================
// CEngineTraceClient & CEngineTrace spatial helpers
// ============================================================================

// @decomp va=0x14021dee0 symbol=CEngineTraceClientDecals_SpatialPartitionMask status=cleaned name=CEngineTraceClientDecals::SpatialPartitionMask subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineTraceClientDecals_SpatialPartitionMask(void* /*self*/)
{
    return 5;
}

// @decomp va=0x14021df00 symbol=CEngineTraceClient_SpatialPartitionTriggerMask status=cleaned name=CEngineTraceClient::SpatialPartitionTriggerMask subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineTraceClient_SpatialPartitionTriggerMask(void* /*self*/)
{
    return 2;
}

// @decomp va=0x14021dec0 symbol=CEngineTraceClient_SpatialAccel status=cleaned name=CEngineTraceClient::SpatialAccel subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineTraceClient_SpatialAccel(void* /*self*/)
{
    return g_ClientSpatialAccel;
}

// @decomp va=0x140220d20 symbol=CEngineTraceClient_HandleEntityToCollideable status=cleaned name=CEngineTraceClient::HandleEntityToCollideable subsys=engine_core
extern "C" DECOMP_NOINLINE ICollideable* CEngineTraceClient_HandleEntityToCollideable(void* /*self*/, IHandleEntity* pHandle)
{
    if (pHandle)
        return pHandle->GetCollideable();
    return NULL;
}

// @decomp va=0x140220ba0 symbol=CEntityListAlongRay_EnumEntity status=cleaned name=CEntityListAlongRay::EnumEntity subsys=engine_core
extern "C" DECOMP_NOINLINE int CEntityListAlongRay_EnumEntity(CEntityListAlongRay* self, IHandleEntity* pHandle)
{
    if (self->m_nCount < 1024)
    {
        self->m_pList[self->m_nCount] = pHandle;
        self->m_nCount++;
    }
    return 0;
}

// @decomp va=0x14021df10 symbol=CEngineTrace_PhysicsCollisionQuery status=cleaned name=CEngineTrace::PhysicsCollisionQuery subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineTrace_PhysicsCollisionQuery(void* /*self*/, int index, void* pQuery)
{
    PhysicsCollisionQuery_Internal(&g_pPhysicsQueryTable[index], pQuery);
}

// ============================================================================
// CBrushSurface
// ============================================================================

// @decomp va=0x14022eba0 symbol=CBrushSurface_GetMaterial status=cleaned name=CBrushSurface::GetMaterial subsys=engine_core
extern "C" DECOMP_NOINLINE void* CBrushSurface_GetMaterial(const CBrushSurface* self)
{
    return self->m_pData->m_pMaterial;
}

#pragma float_control(precise, on, push)
// @decomp va=0x14022eae0 symbol=CBrushSurface_ComputeTextureCoordinate status=cleaned name=CBrushSurface::ComputeTextureCoordinate subsys=engine_core
extern "C" DECOMP_NOINLINE void CBrushSurface_ComputeTextureCoordinate(
    const CBrushSurface* self,
    const Vector& worldPos,
    Vector2D& texCoord)
{
    texCoord.x = (self->m_texVecs[0][1] * worldPos.y
               + self->m_texVecs[0][0] * worldPos.x
               + self->m_texVecs[0][2] * worldPos.z)
               + self->m_texVecs[0][3];
    texCoord.y = (self->m_texVecs[1][1] * worldPos.y
               + self->m_texVecs[1][0] * worldPos.x
               + self->m_texVecs[1][2] * worldPos.z)
               + self->m_texVecs[1][3];
}

// @decomp va=0x14022eb40 symbol=CBrushSurface_ComputeLightmapCoordinate status=cleaned name=CBrushSurface::ComputeLightmapCoordinate subsys=engine_core
extern "C" DECOMP_NOINLINE void CBrushSurface_ComputeLightmapCoordinate(
    const CBrushSurface* self,
    const Vector& worldPos,
    Vector2D& lightmapCoord)
{
    lightmapCoord.x = (self->m_lightmapVecs[0][1] * worldPos.y
                    + self->m_lightmapVecs[0][0] * worldPos.x
                    + self->m_lightmapVecs[0][2] * worldPos.z)
                    + self->m_lightmapVecs[0][3];
    lightmapCoord.y = (self->m_lightmapVecs[1][1] * worldPos.y
                    + self->m_lightmapVecs[1][0] * worldPos.x
                    + self->m_lightmapVecs[1][2] * worldPos.z)
                    + self->m_lightmapVecs[1][3];
}
#pragma float_control(pop)
