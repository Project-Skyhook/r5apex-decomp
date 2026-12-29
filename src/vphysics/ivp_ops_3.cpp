// VPhysics, IVP, collision, surface properties, VTF, and client physics helpers (Unit 3).

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <math.h>
#include <stdarg.h>
#include <string.h>

#pragma intrinsic(strlen)
#pragma warning(disable: 4700)

// ============================================================================
// Interfaces & data structures
// ============================================================================

struct PhysEntSlot32P3
{
    void* m_pEntity;              // +0x00
    u32 m_nSerial;                // +0x08
    u32 m_nPad0C;
    u8 m_Pad10[0x10];
};
static_assert(sizeof(PhysEntSlot32P3) == 0x20, "PhysEntSlot32P3 size");

struct PhysCompactSurfP3
{
    u8 m_Pad00[0x08];
    Vector* m_pOffset08;          // +0x08
    u8 m_Pad10[0x28];
    Vector m_vecMassCenter38;     // +0x38

    DECOMP_NOINLINE Vector GetMassCenter();
    DECOMP_NOINLINE Vector GetOffsetScaled();
    DECOMP_NOINLINE Vector GetDefaultVec();
};

struct PhysEntHandle3DCP3
{
    u8 m_Pad00[0x3DC];
    u32 m_hEnt3DC;                // +0x3DC
};

struct PhysEntHandle1C0CP3
{
    u8 m_Pad00[0x1C0C];
    u32 m_hEnt1C0C;               // +0x1C0C
};

struct PhysEntHandle3140P3
{
    u8 m_Pad00[0x3140];
    u32 m_hEnt3140;               // +0x3140
};

struct PhysEntHandleA00P3
{
    u8 m_Pad00[0xA00];
    u32 m_hEntA00;                // +0xA00
};

struct IPhysParserCbP3
{
    virtual void V00() = 0;
    virtual void Init08() = 0;     // +0x08
};

struct PhysPackedParserP3
{
    void* m_pVTable00;
    u8 m_Pad08[0x28];
};

struct PhysParserDst20P3
{
    u64 q0;
    u64 q1;
    u32 d4;
};

struct PhysParserDst8P3
{
    s32 a;
    s32 b;
};

struct PhysParserDst658P3
{
    u8 m_Data[0x650];
    u8 m_bFlag650;
    u8 m_Pad651[7];
};

struct PhysParserDstB4P3
{
    u8 m_Pad00[0x78];
    u64 m_nVal78;
    u8 m_Pad80[0x32];
    u8 m_bFlagB2;
    u8 m_PadB3;
};

struct PhysParserWrap9P3
{
    void* m_pVTable00;
    u64 m_Pad08;
    void* m_pDst10;
    IPhysParserCbP3* m_pCb18;
};

struct PhysCVarListP3
{
    void* m_pVTable00;
    void** m_ppItems08;           // +0x08
    u8 m_Pad10[0x10];
    s32 m_nCount20;               // +0x20
};

struct PhysLinkNodeP3
{
    u8 m_Pad00[0x10];
    PhysLinkNodeP3* m_pPrev10;    // +0x10
    PhysLinkNodeP3* m_pNext18;    // +0x18
};

struct PhysLinkListP3
{
    u8 m_Pad00[0x18];
    PhysLinkNodeP3* m_pHead18;    // +0x18
    PhysLinkNodeP3* m_pTail20;    // +0x20
    u64 m_Pad28;
    u64 m_nCount30;               // +0x30
    u64 m_Pad38;
    u8 m_Filter40[8];             // +0x40
};

struct PhysTreeNodeP3
{
    s32 m_nChildOff00;            // +0x00
    s32 m_nLeafOff04;             // +0x04
    u8 m_Pad08[0x13];
    u8 m_bMark1B;                 // +0x1B
    u8 m_LeftChild1C[1];          // +0x1C
};

struct PhysLeafVecP3
{
    s32 m_nCap00;                 // +0x00
    s32 m_nCount04;               // +0x04
    void** m_ppData08;            // +0x08
};

struct PhysQhullSetArrP3
{
    u64 m_nPad00;
    void* m_pElems08[1];          // +0x08
};

struct IPhysSnd208P3
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0;
    virtual void StopSound208(const char* pName, s32 nZero) = 0; // +0x208
};

struct PhysEventSysDtorP3
{
    void* m_pVTable00;
    u8 m_Map08[0x0C];
    s32 m_nLeakCount14;           // +0x14
    u8 m_Pad18[0x20];
    u8 m_CS38[0x28];              // +0x38
};

extern "C"
{
    extern PhysEntSlot32P3 g_PhysEntList_P3[65536];
    extern Vector g_vecPhysDefault_P3;
    extern f32 g_flIVPToHLScale_P3;
    extern void* g_pParserWrap9Vt_P3;
    extern s32 (*g_pfnMultiByteToWideChar_P3)(u32 cp, u32 flags, const char* src, s32 cbSrc, u16* dst, s32 cchDst);
    extern s32 (*g_pfnWideCharToMultiByte_P3)(u32 cp, u32 flags, const u16* src, s32 cchSrc, char* dst, s32 cbDst, const char* defCh, s32* usedDef);
    extern s32 g_nQhullNumPts_P3;
    extern s32 g_nQhullDim_P3;
    extern f64* g_pQhullFirstPt_P3;
    extern PhysQhullSetArrP3* g_pQhullOtherPts_P3;
    extern u8 g_SoundSetMap_P3[8];
    extern IPhysSnd208P3* g_pPhysSnd208_P3;
    extern void* g_pEventSysVtA_P3;
    extern void* g_pEventSysVtB_P3;
    extern void (*g_pfnDeleteCS_P3)(void*);
    extern void (*g_pfnLeakWarn_P3)(const char*, s32);
    extern const char g_szLeakFmt_P3[];

    extern void PhysPacked_ParseSection_P3(PhysPackedParserP3* pThis, void* pDst, u64 u1, u64 u2, void* pCb);
    extern void* PanelReg_GetMgr_P3();
    extern void* PanelReg_Find_P3(void* pMgr, const char* pszName);
    extern bool PhysList_ShouldSkip_P3(PhysLinkListP3* pList, PhysLinkNodeP3* pNode, u8* pFilter);
    extern s32 QHull_SetSize_P3(PhysQhullSetArrP3* pSet);
    extern u16* SoundMap_Find_P3(void* pMap, void* pOut, const char* pszName);
    extern void SoundMap_Insert_P3(void* pMap, void* pOut, const char* pszName);
    extern void PhysLeafVec_Grow_P3(PhysLeafVecP3* pVec);
    extern void EventSys_ClearMap_P3(void* pMap);
    extern void EventSys_FreeMap_P3(void* pMap);
}

static inline void* Phys_ResolveHandle_P3(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_PhysEntList_P3[(u16)h].m_nSerial == (h >> 16))
            return g_PhysEntList_P3[(u16)h].m_pEntity;
    }
    return 0;
}

// ============================================================================
// Confirmed exact matches
// ============================================================================

// @decomp va=0x14058b560 symbol=?GetMassCenter@PhysCompactSurfP3@@QEAA?AUVector@@XZ status=cleaned name=CPhysCollideCompactSurface::vfunc_8 subsys=physics
DECOMP_NOINLINE Vector PhysCompactSurfP3::GetMassCenter()
{
    return m_vecMassCenter38;
}

// @decomp va=0x14058b4d0 symbol=?GetOffsetScaled@PhysCompactSurfP3@@QEAA?AUVector@@XZ status=cleaned name=CPhysCollideCompactSurface::vfunc_6 subsys=physics
DECOMP_NOINLINE Vector PhysCompactSurfP3::GetOffsetScaled()
{
    Vector* pSrc = m_pOffset08;
    f32 s = g_flIVPToHLScale_P3;
    Vector out;
    out.z = -(s * pSrc->y);
    out.y = s * pSrc->z;
    out.x = s * pSrc->x;
    return out;
}

// @decomp va=0x1405a9f00 symbol=?GetDefaultVec@PhysCompactSurfP3@@QEAA?AUVector@@XZ status=cleaned name=PhysCompactSurfP3::GetDefaultVec subsys=physics
DECOMP_NOINLINE Vector PhysCompactSurfP3::GetDefaultVec()
{
    return g_vecPhysDefault_P3;
}

// @decomp va=0x1405a9520 symbol=PhysEnt_GetHandle3DC_P3 status=cleaned name=PhysEnt_GetHandle3DC_P3 subsys=physics
extern "C" DECOMP_NOINLINE void* PhysEnt_GetHandle3DC_P3(PhysEntHandle3DCP3* pThis)
{
    return Phys_ResolveHandle_P3(pThis->m_hEnt3DC);
}

// @decomp va=0x1405aa180 symbol=PhysEnt_GetHandle1C0C_P3 status=cleaned name=PhysEnt_GetHandle1C0C_P3 subsys=physics
extern "C" DECOMP_NOINLINE void* PhysEnt_GetHandle1C0C_P3(PhysEntHandle1C0CP3* pThis)
{
    return Phys_ResolveHandle_P3(pThis->m_hEnt1C0C);
}

// @decomp va=0x1405aa280 symbol=C_Player_GetHandle3140_P3 status=cleaned name=C_Player::vfunc_273 subsys=physics
extern "C" DECOMP_NOINLINE void* C_Player_GetHandle3140_P3(PhysEntHandle3140P3* pThis)
{
    return Phys_ResolveHandle_P3(pThis->m_hEnt3140);
}

// @decomp va=0x1405acde0 symbol=C_TitanSoul_GetHandleA00_P3 status=cleaned name=C_TitanSoul::vfunc_119 subsys=physics
extern "C" DECOMP_NOINLINE void* C_TitanSoul_GetHandleA00_P3(PhysEntHandleA00P3* pThis)
{
    return Phys_ResolveHandle_P3(pThis->m_hEntA00);
}

// @decomp va=0x1405a8050 symbol=Phys_VectorLerp_P3 status=cleaned name=Phys_VectorLerp_P3 subsys=physics
extern "C" DECOMP_NOINLINE Vector* Phys_VectorLerp_P3(Vector* __restrict pOut, const Vector* __restrict pA, const Vector* __restrict pB, f32 flT)
{
    f32 dx = pB->x - pA->x;
    f32 dy = pB->y - pA->y;
    f32 dz = pB->z - pA->z;
    pOut->x = dx * flT + pA->x;
    pOut->y = dy * flT + pA->y;
    pOut->z = dz * flT + pA->z;
    return pOut;
}

// ============================================================================
// Batch 3: CVPhysicsPackedParser, switch, static-local panels, IVP/QHull/CCvar
// ============================================================================

#define DEFINE_PANEL_STATIC_GETTER_P3(sym, name_str) \
    extern "C" DECOMP_NOINLINE void* sym() \
    { \
        static void* s_pPanel = PanelReg_Find_P3(PanelReg_GetMgr_P3(), name_str); \
        return s_pPanel; \
    }

