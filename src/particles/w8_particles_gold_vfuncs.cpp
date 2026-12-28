// Physics, player, viewmodel, trace-filter, and particle operator virtual methods.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct Vec3GV
{
    f32 x, y, z;
};

struct Mat3x4GV
{
    f32 m[3][4];
};

struct EntInfoGV
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // size 0x30

struct IMemAllocGV
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct PhysSaveNodeGV
{
    void* m_pObj;            // +0x00
    u8 _pad08[0x10];
    PhysSaveNodeGV* m_pNext; // +0x18
};

struct PhysBlockHandlerGV
{
    u8 _pad00[0x18];
    void* m_pMem;            // +0x18
    u64 m_nCap;              // +0x20
    s64 m_nFlags;            // +0x28
    u32 m_nCount;            // +0x30
};

struct SweepNodeGV
{
    u8 _pad00[0x14];
    s32 m_nIdx;              // +0x14
    u8 _pad18[0x08];
    SweepNodeGV* m_pNext;    // +0x20
    SweepNodeGV* m_pPrev;    // +0x28
    void* m_p30;             // +0x30
};

struct SweepSpaceGV
{
    u8 _pad00[0x2e90];
    s32 m_nCount;            // +0x2e90
    u8 _pad2e94[0x14];
    void* m_pCached;         // +0x2ea8
};

extern "C" {
extern EntInfoGV g_EntList_14241f1a8[];
extern const f32 g_flHalf_1415bb59c;
extern const f32 g_flMinX_1415bbe88;
extern const f32 g_flMinY_1415bbdb8;
extern const f32 g_flMinZ_1415bbb70;
extern const f32 g_flMaxX_1415bc5b8;
extern const f32 g_flMaxY_1415bc5a0;
extern const f32 g_flMaxZ_1415bc558;
extern PhysSaveNodeGV* g_pPhysSaveHead_14271f1a8;
extern IMemAllocGV* g_pMemAlloc_14d40b538;
extern u8* g_pPhysSentinel_14172c018;
extern u8 g_szPhysName_141725900[];

void PhysGetMat_140f63450(void* pPhys, Mat3x4GV* pMat);
void EntUpdateBounds_140d00790(void* pEnt);
void* PlayerGetActiveWeapon_140b54880(void* pPlayer);
void BullseyeBase_140e87580(void* pSelf, void* pInfo, void* p2, void* p3);
void SetCollisionBounds_140b73330(void* pCol, const Vec3GV* pMin, const Vec3GV* pMax);
void MarkDirtyBounds_140b72690(void* pCol, u32 nUnused);
bool TraceCheckEnt_140babc00(void* pFilterEnt, void* pEnt);
bool TraceFilterBase_140c41580(void* pFilter, void* pEnt, u32 nMask);
bool IsIgnoreEnt_140b3d690(void* pEnt);
void SweepRemoveIdx_140f6af20(void* pSpace, s32* pIdx);
void SweepPostRemove_140a816d0(void* pSpace);
void PhysSaveWrite_140bd4d30(void* pCtx, void* pObj, void* pData, void* pType, s32 nCount);
IMemAllocGV* CreateGlobalMemAlloc_140462930();
bool TraceTunnelBase_140c412d0(void* pEnt, void* p10, void* p18, u32 nMask, u32 n20);
void AngleVectors_14042cfc0(const Vec3GV* pAng, Vec3GV* pOut);
}

static __forceinline void* ResolveEntGV(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfoGV* pInfo = &g_EntList_14241f1a8[h & 0xffffu];
    if (pInfo->m_nSerial != (h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}














// @decomp va=0x140f68920 symbol=TraceTunnel_ShouldHitGV status=cleaned name=CTraceFilterPhysicsTunnel::vfunc_1 subsys=particles
extern "C" bool TraceTunnel_ShouldHitGV(u8* pSelf, u8* pEnt, u32 nMask)
{
    u8* pPhys = *reinterpret_cast<u8**>(pEnt + 0x3b8);
    if (!pPhys)
        return false;
    u8* pOwner = *reinterpret_cast<u8**>(pPhys + 8);
    if (*reinterpret_cast<void**>(pOwner) != *reinterpret_cast<void**>(g_pPhysSentinel_14172c018 + 0x10))
        return false;
    if (*reinterpret_cast<s32*>(pEnt + 0x3a4) == 0x13)
        return false;
    return TraceTunnelBase_140c412d0(pEnt, *reinterpret_cast<void**>(pSelf + 0x10), *reinterpret_cast<void**>(pSelf + 0x18), nMask, *reinterpret_cast<u32*>(pSelf + 0x20));
}





// @decomp va=0x140b5f4a0 symbol=Ent_SetByte639GV status=cleaned name=sub_140b5f4a0 subsys=particles
extern "C" void Ent_SetByte639GV(u8* pSelf, u8 bVal)
{
    pSelf[0x639] = bVal;
}


// @decomp va=0x140b71e90 symbol=ColProp_GetByte2CGV status=cleaned name=sub_140b71e90 subsys=particles
extern "C" void ColProp_GetByte2CGV(void* pUnused, u8* pSrc, void* p3, u32* pOut)
{
    (void)pUnused; (void)p3;
    *pOut = pSrc[0x2c];
}

// @decomp va=0x140b71ea0 symbol=ColProp_GetDword28GV status=cleaned name=sub_140b71ea0 subsys=particles
extern "C" void ColProp_GetDword28GV(void* pUnused, u8* pSrc, void* p3, u32* pOut)
{
    (void)pUnused; (void)p3;
    *pOut = *reinterpret_cast<u32*>(pSrc + 0x28);
}

// @decomp va=0x140b1fb40 symbol=SQ_ArrayAppendNeg2GV status=cleaned name=sub_140b1fb40 subsys=particles
extern "C" void SQ_ArrayAppendNeg2GV(void* v)
{
    extern void sq_arrayappend_1410621f0(void*, s32);
    sq_arrayappend_1410621f0(v, -2);
}

