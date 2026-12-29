// Scalar particle collection, control point, state, studio, and container helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

// --- particles_scalar1 ---
namespace detail_particles_scalar1
{
// Scalar particle collection, control point, state, geometry, and Squirrel type helpers.


struct CControlPointS1
{
    f32 m_flPos[3];     // +0x00
    u8 _pad0c[0x0c];
    f32 m_flFwd[3];     // +0x18
    f32 m_flRight[3];   // +0x24
    f32 m_flUp[3];      // +0x30
    u8 _pad3c[0x34];
}; // size 0x70

struct CParticleCollS1
{
    u8 _pad00[0x14c];
    s32 m_nHighestCP;                // +0x14c
    CControlPointS1* m_pCPs;         // +0x150
    u8 _pad158[0xc8];
    u32 m_nInitAttrMask;             // +0x220
    u32 _pad224;
    u32* m_pFloatAttrs[25];          // +0x228
    size_t m_nFloatStrides[25];      // +0x2f0
    u32* m_pInitFloatAttrs[25];      // +0x3b8
    size_t m_nInitFloatStrides[25];  // +0x480
};

static FORCEINLINE s32 ClampCPIndexS1(s32 nCP, s32 nMax)
{
    s32 nClamped = (nCP < nMax) ? nCP : nMax;
    if (nClamped < 0) return 0;
    return (nCP < nMax) ? nCP : nMax;
}


// @decomp va=0x140b2bd50 symbol=SQ_IdType2NameS1 status=cleaned name=sub_140b2bd50 subsys=particles
extern "C" DECOMP_NOINLINE const char* SQ_IdType2NameS1(s32 nType)
{
    switch (nType)
    {
    case 0x00000000: return "var";
    case 0x00040000: return "vector";
    case 0x01000001: return "null";
    case 0x01000008: return "bool";
    case 0x04000000: return "float or int";
    case 0x05000002: return "int";
    case 0x05000004: return "float";
    case 0x08000010: return "string";
    case 0x08000040: return "array";
    case 0x08000100: return "function";
    case 0x08000200: return "function";
    case 0x08000400: return "asset";
    case 0x08001000: return "thread";
    case 0x08002000: return "function";
    case 0x08004000: return "class";
    case 0x08010000: return "weakref";
    case 0x08080000: return "unimplemented function";
    case 0x08100000: return "structdef";
    case 0x08200000: return "struct instance";
    case 0x0a000020: return "table";
    case 0x0a000080: return "userdata";
    case 0x00000800: return "userdata";
    case 0x0a008000: return "instance";
    case 0x0a400000: return "entity";
    default: return nullptr;
    }
}

struct COBBBoxS1
{
    f32 m_vecAxes[3][4]; // +0x00: xyz + half-extent
    f32 m_vecCenter[3];  // +0x30
};

// @decomp va=0x140f59480 symbol=GetOBBCornerS1 status=cleaned name=sub_140f59480 subsys=particles
extern "C" DECOMP_NOINLINE void GetOBBCornerS1(f32* pOutX, f32* pOutY, f32* pOutZ, const COBBBoxS1* pBox, s32 nCorner)
{
    *pOutX = pBox->m_vecCenter[0];
    *pOutY = pBox->m_vecCenter[1];
    *pOutZ = pBox->m_vecCenter[2];

    if (nCorner & 1)
    {
        *pOutX += pBox->m_vecAxes[0][0] * pBox->m_vecAxes[0][3];
        *pOutY += pBox->m_vecAxes[0][1] * pBox->m_vecAxes[0][3];
        *pOutZ += pBox->m_vecAxes[0][2] * pBox->m_vecAxes[0][3];
    }
    else
    {
        *pOutX -= pBox->m_vecAxes[0][0] * pBox->m_vecAxes[0][3];
        *pOutY -= pBox->m_vecAxes[0][1] * pBox->m_vecAxes[0][3];
        *pOutZ -= pBox->m_vecAxes[0][2] * pBox->m_vecAxes[0][3];
    }

    if (nCorner & 2)
    {
        *pOutX += pBox->m_vecAxes[1][0] * pBox->m_vecAxes[1][3];
        *pOutY += pBox->m_vecAxes[1][1] * pBox->m_vecAxes[1][3];
        *pOutZ += pBox->m_vecAxes[1][2] * pBox->m_vecAxes[1][3];
    }
    else
    {
        *pOutX -= pBox->m_vecAxes[1][0] * pBox->m_vecAxes[1][3];
        *pOutY -= pBox->m_vecAxes[1][1] * pBox->m_vecAxes[1][3];
        *pOutZ -= pBox->m_vecAxes[1][2] * pBox->m_vecAxes[1][3];
    }

    if (nCorner & 4)
    {
        *pOutX += pBox->m_vecAxes[2][0] * pBox->m_vecAxes[2][3];
        *pOutY += pBox->m_vecAxes[2][1] * pBox->m_vecAxes[2][3];
        *pOutZ += pBox->m_vecAxes[2][2] * pBox->m_vecAxes[2][3];
    }
    else
    {
        *pOutX -= pBox->m_vecAxes[2][0] * pBox->m_vecAxes[2][3];
        *pOutY -= pBox->m_vecAxes[2][1] * pBox->m_vecAxes[2][3];
        *pOutZ -= pBox->m_vecAxes[2][2] * pBox->m_vecAxes[2][3];
    }
}

struct CParticleSystemDefS1
{
    u8 _pad00[0x3d9];
    u8 m_byte3d9; // +0x3d9
};

struct CDefList16 { u64 a, b; };
struct CDefSlot32
{
    void* p0;
    void* p1;
    void* p2;
    s32 nCount;
    s32 _pad;
};

#pragma pack(push, 4)
struct CParticleSysDefInit
{
    void* m_p0;                   // +0x00
    u32 m_n08;                    // +0x08
    u64 m_q0c;                    // +0x0c
    u64 m_q14;                    // +0x14
    u32 m_n1c;                    // +0x1c
    u64 m_q20;                    // +0x20
    u64 m_q28;                    // +0x28
    u64 m_q30;                    // +0x30
    u8 _pad38[0x08];
    u64 m_q40;                    // +0x40
    u8 _pad48[0x08];
    f32 m_fl50[4];                // +0x50
    u64 m_q60;                    // +0x60
    u64 m_q68;                    // +0x68
    u64 m_q70;                    // +0x70
    u64 m_q78;                    // +0x78
    u64 m_q80;                    // +0x80
    u64 m_q88;                    // +0x88
    u32 m_n90;                    // +0x90
    u8 m_b94;                     // +0x94
    u8 _pad95[0x03];
    u64 m_q98;                    // +0x98
    u64 m_qa0;                    // +0xa0
    u64 m_qa8;                    // +0xa8
    u64 m_qb0;                    // +0xb0
    u8 m_bb8;                     // +0xb8
    u8 _padb9;
    u16 m_wba;                    // +0xba
    u8 _padbc[0x04];
    u64 m_qc0;                    // +0xc0
    u8 _padc8[0x20];
    u64 m_qe8;                    // +0xe8
    u64 m_qf0;                    // +0xf0
    u64 m_qf8;                    // +0xf8
    u64 m_q100;                   // +0x100
    u8 _pad108[0x18];
    u32 m_n120;                   // +0x120
    u8 _pad124[0x04];
    u64 m_q128;                   // +0x128
    u64 m_q130;                   // +0x130
    u64 m_q138;                   // +0x138
    u64 m_q140;                   // +0x140
    u8 _pad148[0x08];
    u32 m_n150;                   // +0x150
    u8 _pad154[0x50];
    s32 m_n1a4;                   // +0x1a4
    u8 m_b1a8;                    // +0x1a8
    u8 m_b1a9;                    // +0x1a9
    u8 m_b1aa;                    // +0x1aa
    u8 _pad1ab;
    s32 m_n1ac;                   // +0x1ac
    u8 _pad1b0[0x08];
    u32 m_n1b8;                   // +0x1b8
    u8 _pad1bc[0x0c];
    u32 m_n1c8;                   // +0x1c8
    u8 m_b1cc;                    // +0x1cc
    u8 _pad1cd;
    u8 m_b1ce;                    // +0x1ce
    u8 m_b1cf[4];                 // +0x1cf
    u8 _pad1d3;
    u32 m_n1d4;                   // +0x1d4
    u8 m_b1d8;                    // +0x1d8
    u8 _pad1d9[0x0f];
    u64 m_q1e8;                   // +0x1e8
    u64 m_q1f0;                   // +0x1f0
    u64 m_q1f8;                   // +0x1f8
    u64 m_q200;                   // +0x200
    u64 m_q208;                   // +0x208
    u64 m_q210;                   // +0x210
    u64 m_q218;                   // +0x218
    u32 m_n220;                   // +0x220
    u8 _pad224[0x04];
    CDefSlot32 m_arr[13];         // +0x228..+0x3c8 (13 * 0x20 = 0x1a0)
    u32 m_n3c8;                   // +0x3c8
    volatile long m_n3cc;         // +0x3cc
    volatile long m_n3d0;         // +0x3d0
    u32 m_n3d4;                   // +0x3d4
    u8 m_nBit0 : 1;               // +0x3d8 bit 0
    u8 m_nBits1_4 : 4;            // +0x3d8 bits 1..4
    u8 m_nBits5_7 : 3;            // +0x3d8 bits 5..7
    u8 m_b3d9;                    // +0x3d9
};
#pragma pack(pop)

// @decomp va=0x140b0c370 symbol=CParticleSystemDef_CtorS1 status=cleaned name=sub_140b0c370 subsys=particles
extern "C" DECOMP_NOINLINE CParticleSysDefInit* CParticleSystemDef_CtorS1(CParticleSysDefInit* pSelf)
{
    pSelf->m_p0 = nullptr;
    pSelf->m_q30 = 0;
    pSelf->m_q40 = 0;
    pSelf->m_q68 = 0;
    pSelf->m_q70 = 0;
    pSelf->m_q78 = 0;
    pSelf->m_q80 = 0;
    pSelf->m_qa8 = 0;
    pSelf->m_qa0 = 0;
    pSelf->m_qb0 = 0;
    pSelf->m_wba = 0xffff;
    pSelf->m_qe8 = 0;
    pSelf->m_qf0 = 0;
    pSelf->m_qf8 = 0;
    pSelf->m_q100 = 0;
    pSelf->m_q128 = 0;
    pSelf->m_q130 = 0;
    pSelf->m_q138 = 0;
    pSelf->m_q140 = 0;
    pSelf->m_n150 = 0;
    pSelf->m_q1e8 = 0;
    pSelf->m_q1f0 = 0;
    pSelf->m_q1f8 = 0;
    pSelf->m_q200 = 0;
    pSelf->m_q208 = 0;
    pSelf->m_q210 = 0;
    pSelf->m_q218 = 0;
    pSelf->m_n220 = 0;
    for (s32 i = 0; i < 13; ++i)
    {
        pSelf->m_arr[i].p0 = nullptr;
        pSelf->m_arr[i].p1 = nullptr;
        pSelf->m_arr[i].p2 = nullptr;
        pSelf->m_arr[i].nCount = 0;
    }
    pSelf->m_n3cc = 0;
    pSelf->m_n3d0 = 0;
    pSelf->m_fl50[0] = 1.0f;
    pSelf->m_fl50[1] = 1.0f;
    pSelf->m_fl50[2] = 1.0f;
    pSelf->m_fl50[3] = 1.0f;
    pSelf->m_wba = 0xffff;
    pSelf->m_bb8 = 0;
    pSelf->m_q20 = 0;
    pSelf->m_q28 = 0;
    pSelf->m_q0c = 0;
    pSelf->m_n08 = 0;
    pSelf->m_q14 = 0;
    pSelf->m_n1c = 0;
    _InterlockedExchange(&pSelf->m_n3cc, 0);
    (void)pSelf->m_n3cc;
    _InterlockedExchange(&pSelf->m_n3d0, 0);
    (void)pSelf->m_n3d0;
    pSelf->m_nBit0 = 1;
    pSelf->m_n3d4 = 0;
    pSelf->m_nBits1_4 = 0;
    pSelf->m_n90 = 0;
    pSelf->m_n1a4 = 1;
    pSelf->m_q60 = 0;
    pSelf->m_n120 = 0;
    pSelf->m_n1ac = 8;
    pSelf->m_q98 = 0;
    pSelf->m_b1a9 = 1;
    pSelf->m_b1aa = 1;
    pSelf->m_q88 = 0;
    pSelf->m_b94 = 0;
    pSelf->m_n1b8 = 0;
    pSelf->m_n1c8 = 0;
    pSelf->m_b1cc = 0;
    pSelf->m_n3c8 = 0;
    pSelf->m_b1a8 = 0;
    *reinterpret_cast<u32*>(pSelf->m_b1cf) = 0;
    pSelf->m_b1ce = 0;
    pSelf->m_n1d4 = 0;
    pSelf->m_b1d8 = 0;
    pSelf->m_b3d9 = 0;
    pSelf->m_qc0 = 0;
    return pSelf;
}

struct CDirtyFlagTableS1
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CStateGlobalS1
{
    u8 _pad00[0x10];
    f32 m_flCurTime;                // +0x10
    u8 _pad14[0x64];
    CDirtyFlagTableS1* m_pDirtyTbl; // +0x78
};

struct CStateEntS1
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;       // +0x58
    u8 _pad5a[0x1d6];
    f32 m_vecDelta[3];     // +0x130? (wait: separate struct below)
};

struct CStateEntMainS1
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;       // +0x58
    u8 _pad5a[0x5eae];
    u8* m_pData5F08;       // +0x5f08
    u8 _pad5f10[0xa34];
    u8 m_bActive1;         // +0x6944
    u8 m_bActive2;         // +0x6945
    u8 _pad6946[0x02];
    f32 m_flGraceTime;     // +0x6948
};

struct CStateEntSubS1
{
    u8 _pad00[0x130];
    f32 m_vecDelta[3];     // +0x130
};

struct CStateOwnerS1
{
    u8 _pad00[0x08];
    CStateEntMainS1* m_pEnt;   // +0x08
    CStateEntSubS1* m_pSub;    // +0x10
    u8* m_pExtra;              // +0x18
};

extern "C" {
extern CStateGlobalS1* g_pStateGlobal_14d4ec368;
extern u32 g_nOffTime1_1423869f8;
extern u32 g_nOffDist_142386b18;
extern u32 g_nOffTime2_142387278;
}

static FORCEINLINE void MarkDirtyS1(CStateEntMainS1* pEnt)
{
    if (pEnt->m_nNetIndex != -1)
    {
        _InterlockedOr16(&g_pStateGlobal_14d4ec368->m_pDirtyTbl->m_Flags[pEnt->m_nNetIndex], 0x200);
    }
}
} // namespace detail_particles_scalar1

// --- particles_small1 ---
namespace detail_particles_small1
{
// Small scalar entity, handle, studio, Squirrel, and container helpers.


struct EntHandleEntryS1
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 _pad0c[0x24];
}; // size 0x30

struct CDirtyFlagTableS1
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CNetGlobalsS1
{
    u8 _pad00[0x78];
    CDirtyFlagTableS1* m_pDirtyTbl; // +0x78
};

struct CEngineIfS1
{
    void** vtable;
};

struct CConVarIntS1
{
    u8 _pad00[0x6c];
    s32 m_nValue; // +0x6c
};

struct CStudioPartS1
{
    u8 _pad00[0x68];
    f32 m_fl68; // +0x68
    f32 m_fl6c; // +0x6c
    u8 _pad70[0x60];
}; // size 0xd0

struct CStudioHdrRawS1
{
    u8 _pad00[0xc0];
    u32 m_nCount;     // +0xc0
    s32 m_nOffset;    // +0xc4
    u8 _padc8[0x28];
    s32 m_nOffsetF0;  // +0xf0
    s32 m_nCountF4;   // +0xf4
    s32 m_nOffsetF8;  // +0xf8
};

struct CStudioNodeS1
{
    void* _p0;             // +0x00
    CStudioHdrRawS1* m_pRaw; // +0x08
    u8 _pad10[0x08];
}; // size 0x18

struct CStudioHolderS1
{
    u8 _pad00[0x08];
    CStudioNodeS1* m_pNodes; // +0x08
};

struct CStudioOwnerS1
{
    u8 _pad00[0x08];
    CStudioHdrRawS1* m_pRaw;   // +0x08
    CStudioHolderS1* m_pHolder; // +0x10
};

struct Vec3S1
{
    f32 x;
    f32 y;
    f32 z;
};

struct CEntBe9
{
    u8 _pad00[0x3c4];
    u32 m_h3C4;        // +0x3c4
    u8 _pad3c8[0x63b9];
    u8 m_b6781;        // +0x6781
    u8 _pad6782[0x36];
    u8 m_b67B8;        // +0x67b8
    u8 _pad67b9[0x1b];
    u32 m_h67D4;       // +0x67d4
};

struct CGrenadeS1
{
    void** vtable;          // +0x00
    u8 _pad08[0x228];
    u32 _bf0 : 12;          // +0x230
    u32 m_bDirtyVel : 1;
    u32 _bf1 : 19;
    u8 _pad234[0x184];
    void* m_pChild3B8;      // +0x3b8
    u8 _pad3c0[0x1c];
    Vec3S1 m_vec3DC;        // +0x3dc
};

struct CEntB5D
{
    void** vtable;          // +0x00
    u8 _pad08[0x50];
    s16 m_nNetIndex;        // +0x58
    u8 _pad5a[0x1d6];
    u32 m_bBit0 : 1;        // +0x230
    u32 _bf5d0 : 10;
    u32 m_bDirtyPos : 1;
    u32 _bf5d1 : 20;
    u8 _pad234[0x184];
    void* m_pChild3B8;      // +0x3b8
    u8 _pad3c0[0x90];
    Vec3S1 m_vec450;        // +0x450
    Vec3S1 m_vec45C;        // +0x45c
};

struct CEntB52
{
    void** vtable;         // +0x00
    u8 _pad08[0x5f00];
    const char** m_ppStrs; // +0x5f08
};

struct CEntB52Sub
{
    u8 _pad00[0x25a];
    u16 m_nOff25A; // +0x25a
};

struct CEntB52Arg
{
    u8 _pad00[0x15a8];
    CEntB52Sub* m_pSub; // +0x15a8
};

struct CEntBf8
{
    u8 _pad00[0x6738];
    void (**m_pNotify)(void*, void*); // +0x6738
    u8 _pad6740[0x60];
    u32 m_hTarget;                     // +0x67a0
    u8 _pad67a4[0x14];
    u8 m_bActive;                      // +0x67b8
};

struct CEntWithHandleS1
{
    u8 _pad00[0x08];
    u32 m_hSelf; // +0x08
};

struct CEntBf9
{
    void (**m_pNotify)(void*, void*); // +0x00
    u32 m_nMask;                      // +0x08
    u8 _pad0c[0x08];
    s32 m_nArr[2];                    // +0x14
};

struct SQRefObjS1
{
    void** vtable;   // +0x00
    s32 m_nRefCount; // +0x08
};

struct SQObjS1
{
    u32 m_nType;     // +0x00
    u32 _pad04;      // +0x04
    SQRefObjS1* m_pRef; // +0x08
}; // size 0x10

struct SQVM_S1
{
    u8 _pad00[0x58];
    SQObjS1* m_pStackBase; // +0x58
    u8 _pad60[0x18];
    s32 m_nTop;            // +0x78
    u8 _pad7c[0x0c];
    SQObjS1* m_pStack;     // +0x88
};

struct CEntB52d
{
    u8 _pad00[0x08];
    u32 m_hArr[1]; // +0x08
};

struct CLeafB74
{
    u8 _pad00[0x2f];
    u8 m_bEnabled;  // +0x2f
    u8 _pad30[0x02];
    s16 m_nSlot;    // +0x32
};

struct CLeafB74Globals
{
    u8 _pad00[0x10400];
    u16 m_nSlotMasks[1]; // +0x10400
};

struct CAvoidFilterS1
{
    void** vtable;  // +0x00
    u8 _pad08[0x08];
    void* m_pArg10; // +0x10
    void* m_pArg18; // +0x18
    s32 m_nArg20;   // +0x20
    u32 _pad24;
    void* m_pArg28; // +0x28
    s32 m_nArg30;   // +0x30
    u32 _pad34;
    void* m_pArg38; // +0x38
};

struct CEntB3d
{
    void** vtable;    // +0x00
    u8 _pad08[0x50];
    s16 m_nNetIndex;  // +0x58
    u8 _pad5a[0x5ae6];
    s32 m_nIndex5B40; // +0x5b40
};

struct CAISettingEntryS1
{
    u8 _pad00[0x1e08];
    void* m_pKV; // +0x1e08
}; // size 0x1e10

struct CEntB3f
{
    u8 _pad00[0xb10];
    u32 m_hTarget; // +0xb10
};

struct CGlobalVecS1
{
    void** m_pMemory; // +0x00
    u8 _pad08[0x10];
    s32 m_nSize;      // +0x18
};

struct CEntB55
{
    void** vtable;     // +0x00
    u8 _pad08[0x16fc];
    s32 m_nFlag1704;   // +0x1704
    u8 _pad1708[0x04];
    u8 m_nBits170C;    // +0x170c
};

struct CEntB55Sub
{
    u8 _pad00[0x44];
    u32 m_hArr[3]; // +0x44
};

struct CEntB55Child
{
    u8 _pad00[0x1244];
    s32 m_n1244;   // +0x1244
    u8 _pad1248[0x0c];
    u32 m_nFlags;  // +0x1254
};

struct CEntB15Item
{
    Vec3S1 m_v0;     // +0x00
    Vec3S1 m_vC;     // +0x0c
    u8 _pad18[0x58];
}; // size 0x70

struct CEntB15
{
    u8 _pad00[0x6c];
    s32 m_nDirty6C;       // +0x6c
    u8 _pad70[0xdc];
    s32 m_nItemCount;     // +0x14c
    CEntB15Item* m_pItems; // +0x150
    u8 _pad158[0x90];
    s32 m_nLastIdx;       // +0x1e8
    u8 _pad1ec[0x504];
    u32 m_nFlags6F0;      // +0x6f0
};

struct CActEntryS1
{
    s32 m_nIndex;   // +0x00
    u16 m_nSym;     // +0x04
    u16 _pad06;
}; // size 0x08

struct CSymTableS1
{
    u8 _pad00[0x08];
    CStudioNodeS1* m_pNodes; // +0x08
    u16 m_nCount;            // +0x10
    u8 _pad12[0x14];
    u16 m_nInvalid;          // +0x26
};

struct CEntB5cEntry
{
    u8 _pad00[0x10];
    const char* m_pszName; // +0x10
    u8 _pad18[0x08];
}; // size 0x20

struct CEntB5c
{
    u8 _pad00[0x98];
    CEntB5cEntry* m_pEntries; // +0x98
    u8 _pad9c[0x10];
    s32 m_nCount;             // +0xb0
};

struct CEntB4d
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
    u8 _pad0e0[0xef8];
    CStudioNodeS1* m_pHdr;  // +0xfd8
};

struct CEntB6c
{
    void** vtable;     // +0x00
    u8 _pad08[0x50];
    s16 m_nNetIndex;   // +0x58
    u8 _pad5a[0x2ce];
    u8 m_Sub328[0x28]; // +0x328
    u32 m_nFlags350;   // +0x350
    u8 _pad354[0x260];
    u32 m_bBit0 : 1;   // +0x5b4
    u32 m_bBit1 : 1;
    u32 _bf6c : 30;
};

struct CEntB61
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;   // +0x58
    u8 _pad5a[0x54e];
    s32 m_nVal5A8;     // +0x5a8
};

extern "C" {
extern EntHandleEntryS1 g_EntList_14241f1a8[];
extern CNetGlobalsS1* g_pNetGlobals_14d4ec368;
extern CEngineIfS1* g_pEngine_14d4ec388;
extern CConVarIntS1* g_pCvarInt_14236eb08;
extern const char g_szGetPlaylistVarInt_14143f9b8[];
extern const char g_szPlaylistErrFmt_14143f3a8[];
extern u32 g_nOffStr_142386118;
extern const char g_szGrappleNotActive_14145ac38[];
extern CLeafB74Globals g_B74Globals_14234c4a0;
extern volatile s16 g_nB74Mask_142364ad0;
extern s32 g_nB74Count_142364ad4;
extern CAISettingEntryS1* g_pAISettings_165e4b850;
extern const char g_szAISettingFmt_141431e90[];
extern CGlobalVecS1 g_VecF63_165db2540;
extern CActEntryS1* g_pActArr_1657892e8;
extern s32 g_nActCount_165789300;
extern CSymTableS1* g_pSymTbl_1657895e0;
extern const char g_szInvalidAct_14142bcb0[];
extern const char g_szEmptyStr_141324120[];
extern CEngineIfS1* g_pModelInfo_14d4ec360;
extern const char g_szNegErr_141434ba0[];

void* GetChild_140fd89f0(void* pEnt);
s32 strtol_1411ade3c(const char* pStr, char** ppEnd, s32 nBase);
void Msg_1408ddb70(const char* pFmt, ...);
void B68Sync_140d00f10(CGrenadeS1* pSelf);
void B5dSync_140d00790(CEntB5D* pSelf);
void* B5dFind_140f64230(CEntB5D* pSelf, Vec3S1* p1, Vec3S1* p2);
void B5dApply_140b5d5e0(CEntB5D* pSelf, void* pArg);
s32 sq_popcheck_1410638a0(SQVM_S1* v);
bool B52dCheck_140b52d20(CEntB52d* pSelf, void* pChild);
bool Bcf9Check_140c412d0(void* pEnt, void* p1, void* p2, s32 n3, s32 n4);
const char* B3dName_140b61e30(CEntB3d* pSelf);
void* KeyValues_FindKey_1404744e0(void* pKV, const char* pName, bool bCreate);
void* B3dParse_140c47290(void* pKey, void* pOut);
const char* B3fName_1407bee60(CEntB3f* pSelf);
s32 B3fLookup_140c18a70(void* pArg, const char* pName, s32 n1, s32 n2, u64 a5);
void B3fEval_140c18f50(void* pEnt, void* pArg, s32 nIdx, f32* pOut);
void* memmove_14119e100(void* pDst, const void* pSrc, size_t nBytes);
u16* B38Lookup_1401b5460(CSymTableS1* pTbl, u16 nSym);
void B4dLockStudio_140b4f170(CEntB4d* pSelf);
void B6cBase_140cfa810(CEntB6c* pSelf);
void B6cSub1_140b72690(void* pSub, s32 nArg);
void B6cPost_140d649b0(CEntB6c* pSelf);
void B6cSub2_140b72a90(void* pSub, u32 nFlags);
}

static FORCEINLINE void* ResolveHandleS1(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntryS1* pE = &g_EntList_14241f1a8[h & 0xffffu];
    return (pE->m_nSerial == (h >> 16)) ? pE->m_pEntity : nullptr;
}

static FORCEINLINE void MarkDirtyS1(void* pObj, s16 nBit)
{
    s16 nIdx = *reinterpret_cast<s16*>(reinterpret_cast<u8*>(pObj) + 0x58);
    if (nIdx != -1)
    {
        _InterlockedOr16(&g_pNetGlobals_14d4ec368->m_pDirtyTbl->m_Flags[nIdx], nBit);
    }
}


// @decomp va=0x140bb5ce0 symbol=GetPlaylistVarInt status=cleaned name=sub_140bb5ce0 subsys=particles
extern "C" DECOMP_NOINLINE s32 GetPlaylistVarInt(const char* pPlaylist, const char* pVar, s32 nDefault)
{
    typedef const char* (*GetFn)(CEngineIfS1*, const char*, const char*);
    const char* pStr = reinterpret_cast<GetFn>(g_pEngine_14d4ec388->vtable[0x278 / 8])(
        g_pEngine_14d4ec388, pPlaylist, pVar);
    if (!pStr)
        return nDefault;
    char* pEnd;
    s32 nVal = strtol_1411ade3c(pStr, &pEnd, 10);
    if (g_pCvarInt_14236eb08->m_nValue != 0 && *pEnd != '\0')
    {
        Msg_1408ddb70(g_szPlaylistErrFmt_14143f3a8, g_szGetPlaylistVarInt_14143f9b8, pVar, nDefault, pStr);
        return nDefault;
    }
    return nVal;
}










// @decomp va=0x140b3d9b0 symbol=EntB3d_GetAISetting status=cleaned name=sub_140b3d9b0 subsys=particles
extern "C" DECOMP_NOINLINE void* EntB3d_GetAISetting(CEntB3d* pSelf, u32* pOut, const char* pName)
{
    CAISettingEntryS1* pEntry = &g_pAISettings_165e4b850[pSelf->m_nIndex5B40];
    pOut[3] = 0;
    *reinterpret_cast<u64*>(pOut) = 0;
    void* pKV = pEntry->m_pKV;
    if (!pKV)
    {
        s32 nIdx = (pSelf->m_nNetIndex != -1) ? pSelf->m_nNetIndex : 0;
        Msg_1408ddb70(g_szAISettingFmt_141431e90, B3dName_140b61e30(pSelf), nIdx);
        return pOut;
    }
    void* pKey = KeyValues_FindKey_1404744e0(pKV, pName, false);
    if (pKey)
        B3dParse_140c47290(pKey, pOut);
    return pOut;
}


struct DeletableF63
{
    void** vtable;
};






struct StudioSeqElem3C
{
    s32 m_nNameOff;
    u8 _pad[0x38];
}; // size 0x3c

// @decomp va=0x140b4dcd0 symbol=EntB4d_GetSeqName status=cleaned name=sub_140b4dcd0 subsys=particles
extern "C" DECOMP_NOINLINE const char* EntB4d_GetSeqName(CEntB4d* pSelf, s32 nIdx)
{
    if (!pSelf->m_pHdr)
    {
        typedef void* (*GetMdlFn)(CEngineIfS1*, s32);
        s32 nModel = pSelf->m_nModelIdx;
        if (reinterpret_cast<GetMdlFn>(g_pModelInfo_14d4ec360->vtable[1])(g_pModelInfo_14d4ec360, nModel))
            B4dLockStudio_140b4f170(pSelf);
    }
    CStudioNodeS1* pHdr = pSelf->m_pHdr;
    if (pHdr && pHdr->m_pRaw && nIdx >= 1 && nIdx <= pHdr->m_pRaw->m_nCountF4)
    {
        StudioSeqElem3C* pBase = reinterpret_cast<StudioSeqElem3C*>(reinterpret_cast<u8*>(pHdr->m_pRaw) + pHdr->m_pRaw->m_nOffsetF8);
        StudioSeqElem3C* pElem = &pBase[nIdx - 1];
        return reinterpret_cast<const char*>(pElem) + pElem->m_nNameOff;
    }
    return g_szEmptyStr_141324120;
}


// @decomp va=0x140b61750 symbol=EntB61_SetVal status=cleaned name=sub_140b61750 subsys=particles
extern "C" DECOMP_NOINLINE void EntB61_SetVal(CEntB61* pSelf, s32 nVal)
{
    if (nVal < 0)
    {
        Msg_1408ddb70(g_szNegErr_141434ba0);
        if (pSelf->m_nVal5A8 != 0)
        {
            MarkDirtyS1(pSelf, 0x200);
            pSelf->m_nVal5A8 = 0;
        }
        return;
    }
    if (pSelf->m_nVal5A8 != nVal)
    {
        MarkDirtyS1(pSelf, 0x200);
        pSelf->m_nVal5A8 = nVal;
    }
}
} // namespace detail_particles_small1

// --- particles_small2 ---
namespace detail_particles_small2
{
// Small scalar particle, studio, entity, memory-purge, and movement helpers.


struct IMemAllocS2
{
    void** vtable;
};

struct EntHandleEntryS2
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 _pad0c[0x24];
}; // size 0x30

struct CDirtyFlagTableS2
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CNetGlobalsS2
{
    u8 _pad00[0x78];
    CDirtyFlagTableS2* m_pDirtyTbl; // +0x78
};

struct CModelInfoS2
{
    void** vtable;
};

struct CUtlMemRawS2
{
    void* m_pMemory;        // +0x00
    s32 m_nAllocationCount; // +0x08
    s32 m_nGrowSize;        // +0x0c
    s64 m_nFlags10;         // +0x10
};

struct CUtlVecPurge00
{
    void* m_pMemory;        // +0x00
    s32 m_nAllocationCount; // +0x08
    s32 m_nGrowSize;        // +0x0c
    s64 m_nFlags10;         // +0x10
    s32 m_nSize;            // +0x18
};

struct CUtlVecPurge08
{
    void* _p0;              // +0x00
    void* m_pMemory;        // +0x08
    s32 m_nAllocationCount; // +0x10
    s32 m_nGrowSize;        // +0x14
    s64 m_nFlags18;         // +0x18
    s32 m_nSize;            // +0x20
};

struct CObjF59
{
    u8 _pad00[0x30];
    void* m_p30;
    void* m_p38;
};

struct CObjB0c
{
    void* _p0;              // +0x00
    void* m_pMem08;         // +0x08
    s32 m_nAlloc10;         // +0x10
    s32 m_nGrow14;          // +0x14
    s64 m_nFlags18;         // +0x18
    s64 m_nSize20;          // +0x20
    u8 _pad28[0x20];
    void* m_pMem48;         // +0x48
    s32 m_nAlloc50;         // +0x50
    s32 m_nGrow54;          // +0x54
    s64 m_nFlags58;         // +0x58
    s64 m_nSize60;          // +0x60
};

struct CObjB1c
{
    void** m_pMemory;       // +0x00
    s32 m_nAllocationCount; // +0x08
    s32 m_nGrowSize;        // +0x0c
    s64 m_nFlags10;         // +0x10
    s32 m_nSize;            // +0x18
};

struct CObjBc2
{
    void** vtable;          // +0x00
    void* m_pMemory;        // +0x08
    s32 m_nAllocationCount; // +0x10
    s32 m_nGrowSize;        // +0x14
    s64 m_nFlags18;         // +0x18
    s32 m_nSize;            // +0x20
};

struct CObjF45
{
    void* m_p00;
    void* m_p08;
    void* m_p10;
};

struct CObjB35
{
    s32 m_nBucket;          // +0x00
    u32 _pad04;
    u8* m_pMemory;          // +0x08
    u32 m_nSize;            // +0x10
    u32 m_nCap;             // +0x14
};

struct CObjB5e
{
    void** vtable;          // +0x00
    u8 _pad08[0x50];
    s16 m_nNetIndex;        // +0x58
    u8 _pad5a[0x84];
    s16 m_nModelIdx;        // +0xde
};

struct CStudioRawS2
{
    u8 _pad00[0x0e];
    u16 m_nOffset0E;        // +0x0e
    u8 _pad10[0x04];
    s16 m_nIndices14[1];    // +0x14
    u8 _pad16[0xaa];
    s32 m_nCountC0;         // +0xc0
    u8 _padc4[0x28];
    s32 m_nCountEC;         // +0xec
    s32 m_nOffsetF0;        // +0xf0
};

struct CStudioNodeS2
{
    void* _p0;
    CStudioRawS2* m_pRaw;   // +0x08
    u8 _pad10[0x08];
}; // size 0x18

struct CStudioHolderS2
{
    u8 _pad00[0x08];
    CStudioNodeS2* m_pNodes; // +0x08
    u8 _pad10[0x10];
    s32 m_nCount20;          // +0x20
};

struct CStudioOwnerS2
{
    void* _p0;
    CStudioRawS2* m_pRaw;       // +0x08
    CStudioHolderS2* m_pHolder; // +0x10
};

struct CEntB4d2
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
    u8 _pad0e0[0xef8];
    CStudioOwnerS2* m_pHdr; // +0xfd8
};

struct CEntB47
{
    void* m_pModel;         // +0x00 (derefs +0xde)
    CStudioRawS2* m_pRaw;   // +0x08
};

struct CEntB47Model
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
};

struct CEntBe1
{
    u8 _pad00[0x234];
    u32 m_nFlags234;        // +0x234
    u8 _pad238[0xf0];
    u8 m_ColProp328[1];     // +0x328
    u8 _pad329[0x5bdf];
    u8* m_pExtData;         // +0x5f08
    u8 _pad5f10[0x370];
    s32 m_nType6280;        // +0x6280
    u8 _pad6284[0x378];
    u8 m_Mins65FC[0x0c];    // +0x65fc
    u8 m_Maxs6608[0x0c];    // +0x6608
    u8 m_Mins6614[0x0c];    // +0x6614
    u8 m_Maxs6620[0x0c];    // +0x6620
};

struct CEntBf7Sub
{
    u8 _pad00[0x6a5];
    u8 m_b6A5;              // +0x6a5
};

struct CEntBf7Child
{
    u8 _pad00[0x15a8];
    CEntBf7Sub* m_pSub;     // +0x15a8
};

struct CEntBf7
{
    u8 _pad00[0x16b4];
    u32 m_hArr[6];          // +0x16b4..+0x16cb
    u32 m_hMain;            // +0x16cc
};

struct CEntBa8Sub
{
    u32 m_hArr[8];          // +0x00..+0x1f
    u8 m_Data20[0x80];      // +0x20..+0x9f
    s32 m_nCount;           // +0xa0
};

struct CEntBa8
{
    u8 _pad00[0x08];
    void* m_pArg08;         // +0x08
    CEntBa8Sub* m_pSub;     // +0x10
};

struct CEntB62
{
    u8 _pad00[0x49c];
    u32 m_hTarget;          // +0x49c
};

struct CMoveEntS2
{
    u8 _pad00[0x234];
    u32 m_nFlags234;        // +0x234
    u8 _pad238[0x254];
    s32 m_nState48C;        // +0x48c
    u8 _pad490[0x5a78];
    u8* m_pExtData;         // +0x5f08
};

struct CGameMoveS2
{
    void** vtable;          // +0x00
    CMoveEntS2* m_pPlayer;  // +0x08
    void* m_pCmd;           // +0x10
    u8* m_pExtData;         // +0x18
    u8* m_pStruct20;        // +0x20
    s32 m_nIdx28;           // +0x28
};

struct CEntB6ce
{
    u8 _pad00[0x78];
    const char* m_pszClass; // +0x78
    u8 _pad80[0x5e];
    s16 m_nModelIdx;        // +0xde
    u8 _pad0e0[0x230];
    u32 m_hParent;          // +0x310
};

struct CTeamGlobal1S2
{
    u8 _pad00[0x8028];
    u64 m_Bits[2];          // +0x8028
};

struct CTeamGlobal2S2
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;        // +0x58
    u8 _pad5a[0xb06];
    u64 m_Bits[2];          // +0xb60
};

struct CFreeListS2
{
    u8 _pad00[0x3e818];
    s32 m_nCount;           // +0x3e818
    u16 m_nHead;            // +0x3e81c
    u16 m_nNext[1024];      // +0x3e81e
    u8 _pad3f01e[0x02];
    void* m_pSlots[1024];   // +0x3f020
    u8 m_Sub41020[1];       // +0x41020
};

struct CFreeItemS2
{
    u8 _pad00[0x14];
    s32 m_nSlot;            // +0x14
};

struct CEntBf0
{
    u8 _pad00[0x234];
    u32 m_nFlags234;        // +0x234
    u8 _pad238[0x6090];
    void*** m_pChild62C8;   // +0x62c8
};

struct CEntBcf7
{
    u8 _pad00[0x18];
    void*** m_pEnt;         // +0x18
    s32 m_nResult;          // +0x20
};

struct CEntBcf7Target
{
    void** vtable;          // +0x00
    u8 _pad08[0x398];
    u32 m_hOwner;           // +0x3a0
};

struct CEntF61
{
    u8 _pad00[0x3b8];
    void*** m_pPhys3B8;     // +0x3b8
};

struct CEntF61Arg
{
    void** vtable;          // +0x00
    u8 _pad08[0x308];
    u32 m_hParent;          // +0x310
};

struct CEntB76
{
    u8 _pad00[0x328];
    u8 m_ColProp[0x28];     // +0x328
};

extern "C" {
extern IMemAllocS2* g_pMemAlloc_14d40b538;
extern u64 g_nMemByBucket_14d4f3900[];
extern u64 g_nMemTotal_14d4f38f8;
extern EntHandleEntryS2 g_EntList_14241f1a8[];
extern CNetGlobalsS2* g_pNetGlobals_14d4ec368;
extern CModelInfoS2* g_pModelInfo_14d4ec360;
extern const char g_szNoModel_141434240[];
extern const char g_szNotFound_141432730[];
extern const char g_szNoModelStr_141432720[];
extern const char g_szUnknown_1412fbcc0[];
extern const char g_szBodyGroupFmt_141432e10[];
extern u32 g_nOffBase_1423864ac;
extern u32 g_nOffMins_142387d60;
extern u32 g_nOffMaxs_142387e38;
extern s32 g_nMoveOff_142387f6c;
extern s32 g_nMoveStride_142387f74;
extern const char g_szInfoTarget_1413c73a0[];
extern const char g_szInfoLandmark_141435978[];
extern const char g_szPathCorner_141435968[];
extern CTeamGlobal1S2 g_TeamGlob1_142364ea0;
extern CTeamGlobal2S2* g_pTeamGlob2_14d4ecef8;
extern const char g_szInvalidTeam_1414e21b0[];
extern CFreeListS2* g_pFreeList_14172bfb0;
extern void* g_vtableBc2_1414d9df8;
extern const char g_szAttachGnd_1414bda20[];
extern void*** g_pDebugOverlay_14d4ecc50;
extern s32* g_pCvarDebug_14234a6c8; // +0x6c

IMemAllocS2* CreateGlobalMemAlloc_140462930();
void OperatorDelete_14117fcf0(void* pPtr, size_t nSize);
void B35ElemDtor_140b2f540(void* pElem);
void Msg_1408ddb70(const char* pFmt, ...);
void sq_newtable_141061fb0(void* v);
void B5eFillTable_1407d9660(void* v, void* pData);
CStudioOwnerS2* B4cGetHdr_140b38a40(void* pSelf);
void* B4cGetPart_1401d1f80(CStudioOwnerS2* pHdr, s32 nIdx);
void B4dLockStudio_140b4f170(void* pSelf);
f32 B4dTail_140b4d000(void* pSelf, CStudioOwnerS2* pHdr, s32 nIdx);
void SetCollisionBounds_140b73330(void* pCol, const void* pMins, const void* pMaxs);
bool Ba8Check_140b7d0e0(void* pEnt, void* pArg, void* p2, void* p3);
s32 B62Lookup_140b62790(CEntB62* pSelf, void* pArg);
void B62EvalF_140c18f50(void* pEnt, void* pArg, s32 nIdx, f32* pOut);
void B62DefF_140c19110(void* pArg, s32 nIdx, f32* pOut);
void B62EvalI_140c18ea0(void* pEnt, void* pArg, s32 nIdx, s32* pOut);
void B62DefI_140c19070(void* pArg, s32 nIdx, s32* pOut);
bool StrEqCI_140ce36b0(const char* pA, const char* pB);
void F6aPost_140f6b510(void* pSub, CFreeItemS2** ppItems, s32 nCount);
void* Bf0Sub1_140bf0530(CEntBf0* pSelf);
bool Bf0Sub2_140bf05a0(CEntBf0* pSelf, void* pSub);
void F61Attach_140b5fba0(CEntF61* pSelf, const char* pMsg, CEntF61Arg* pArg, s32 n4, bool b5);
void* B76GetPos_140b72d70(void* pCol, u8* pOut);
}

static FORCEINLINE void FreeMemS2(void* pPtr)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    typedef void (*FreeFn)(IMemAllocS2*, void*);
    reinterpret_cast<FreeFn>(g_pMemAlloc_14d40b538->vtable[5])(g_pMemAlloc_14d40b538, pPtr);
}

static FORCEINLINE void* ResolveHandleS2(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntryS2* pE = &g_EntList_14241f1a8[h & 0xffffu];
    return (pE->m_nSerial == (h >> 16)) ? pE->m_pEntity : nullptr;
}

// @decomp va=0x140f59ce0 symbol=ObjF59_Reset status=cleaned name=sub_140f59ce0 subsys=particles
extern "C" DECOMP_NOINLINE void ObjF59_Reset(CObjF59* pSelf)
{
    if (pSelf->m_p30)
        FreeMemS2(pSelf->m_p30);
    if (pSelf->m_p38)
        FreeMemS2(pSelf->m_p38);
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pSelf) + 0x00) = 0xffffffffu;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x04) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x0c) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x14) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x1c) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x24) = 0;
    pSelf->m_p30 = nullptr;
    pSelf->m_p38 = nullptr;
}

struct IMemAllocVirtS2
{
    virtual void _0() = 0;
    virtual void _1() = 0;
    virtual void _2() = 0;
    virtual void _3() = 0;
    virtual void _4() = 0;
    virtual void Free(void* pMem) = 0;
};

#define FREE_MEM_MEMBER_S2(ptrExpr) \
    do { \
        void* _p = (ptrExpr); \
        if (_p) { \
            IMemAllocS2* _a = g_pMemAlloc_14d40b538; \
            if (!_a) { \
                _a = CreateGlobalMemAlloc_140462930(); \
                _p = (ptrExpr); \
                g_pMemAlloc_14d40b538 = _a; \
            } \
            reinterpret_cast<IMemAllocVirtS2*>(_a)->Free(_p); \
        } \
    } while (0)

static __forceinline void PurgeMemS2(void** ppMem, s64* pAllocCnt, s64 nGrowSize)
{
    if (nGrowSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            IMemAllocS2* a = g_pMemAlloc_14d40b538;
            if (!a)
            {
                a = CreateGlobalMemAlloc_140462930();
                p = *ppMem;
                g_pMemAlloc_14d40b538 = a;
            }
            reinterpret_cast<IMemAllocVirtS2*>(a)->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

// @decomp va=0x140b0c690 symbol=ObjB0c_Purge status=cleaned name=sub_140b0c690 subsys=particles
extern "C" DECOMP_NOINLINE void ObjB0c_Purge(u8* pSelf)
{
    *reinterpret_cast<s64*>(pSelf + 0x60) = 0;
    PurgeMemS2(reinterpret_cast<void**>(pSelf + 0x48), reinterpret_cast<s64*>(pSelf + 0x50), *reinterpret_cast<s64*>(pSelf + 0x58));
    *reinterpret_cast<s64*>(pSelf + 0x20) = 0;
    PurgeMemS2(reinterpret_cast<void**>(pSelf + 0x08), reinterpret_cast<s64*>(pSelf + 0x10), *reinterpret_cast<s64*>(pSelf + 0x18));
}



// @decomp va=0x140bd59e0 symbol=ObjBd5_Delete status=cleaned name=sub_140bd59e0 subsys=particles
extern "C" DECOMP_NOINLINE u8* ObjBd5_Delete(u8* pSelf)
{
    *reinterpret_cast<s32*>(pSelf + 0x18) = 0;
    PurgeMemS2(reinterpret_cast<void**>(pSelf + 0x00), reinterpret_cast<s64*>(pSelf + 0x08), *reinterpret_cast<s64*>(pSelf + 0x10));
    PurgeMemS2(reinterpret_cast<void**>(pSelf + 0x00), reinterpret_cast<s64*>(pSelf + 0x08), *reinterpret_cast<s64*>(pSelf + 0x10));
    OperatorDelete_14117fcf0(pSelf, 0x20);
    return pSelf;
}

// @decomp va=0x140f451f0 symbol=ObjF45_Dtor status=cleaned name=sub_140f451f0 subsys=particles
extern "C" DECOMP_NOINLINE CObjF45* ObjF45_Dtor(CObjF45* pSelf)
{
    if (pSelf->m_p00)
        FreeMemS2(pSelf->m_p00);
    if (pSelf->m_p10)
        FreeMemS2(pSelf->m_p10);
    if (pSelf->m_p08)
        FreeMemS2(pSelf->m_p08);
    return pSelf;
}


// @decomp va=0x140b5ef90 symbol=EntB5e_PushModelTable status=cleaned name=sub_140b5ef90 subsys=particles
extern "C" DECOMP_NOINLINE s32 EntB5e_PushModelTable(CObjB5e* pSelf, void* v)
{
    typedef void* (*GetMdlFn)(CModelInfoS2*, s32);
    s32 nModel = pSelf->m_nModelIdx;
    void* pModel = reinterpret_cast<GetMdlFn>(g_pModelInfo_14d4ec360->vtable[1])(
        g_pModelInfo_14d4ec360, nModel);
    if (!pModel)
    {
        s32 nIdx = (pSelf->m_nNetIndex != -1) ? pSelf->m_nNetIndex : 0;
        Msg_1408ddb70(g_szNoModel_141434240, nIdx);
        return 0;
    }
    sq_newtable_141061fb0(v);
    typedef void* (*GetDataFn)(CModelInfoS2*, void*);
    void* pData = reinterpret_cast<GetDataFn>(g_pModelInfo_14d4ec360->vtable[0x130 / 8])(
        g_pModelInfo_14d4ec360, pModel);
    if (pData)
        B5eFillTable_1407d9660(v, pData);
    return 1;
}



// @decomp va=0x140b4d060 symbol=EntB4d_QueryPart status=cleaned name=sub_140b4d060 subsys=particles
extern "C" DECOMP_NOINLINE f32 EntB4d_QueryPart(CEntB4d2* pSelf, s32 nIdx)
{
    if (!pSelf->m_pHdr)
    {
        typedef void* (*GetMdlFn)(CModelInfoS2*, s32);
        s32 nModel = pSelf->m_nModelIdx;
        if (reinterpret_cast<GetMdlFn>(g_pModelInfo_14d4ec360->vtable[1])(g_pModelInfo_14d4ec360, nModel))
            B4dLockStudio_140b4f170(pSelf);
    }
    CStudioOwnerS2* pHdr = pSelf->m_pHdr;
    if (pHdr && pHdr->m_pRaw && nIdx >= 0)
    {
        bool bValid;
        if (!pHdr->m_pHolder)
        {
            bValid = nIdx < pHdr->m_pRaw->m_nCountC0;
        }
        else if (nIdx < pHdr->m_pHolder->m_nCount20)
        {
            bValid = pHdr->m_pHolder->m_pNodes[nIdx].m_pRaw != nullptr;
        }
        else
        {
            return 0.0f;
        }
        if (bValid)
            return B4dTail_140b4d000(pSelf, pHdr, nIdx);
    }
    return 0.0f;
}










// @decomp va=0x140bf0600 symbol=EntBf0_Forward status=cleaned name=sub_140bf0600 subsys=particles
extern "C" DECOMP_NOINLINE void EntBf0_Forward(CEntBf0* pSelf, void* p1, void* p2, void* p3, f32 fl4)
{
    if (!pSelf->m_pChild62C8)
        return;
    bool bFlag = (pSelf->m_nFlags234 & 1u) != 0;
    void* pSub = Bf0Sub1_140bf0530(pSelf);
    if (!Bf0Sub2_140bf05a0(pSelf, pSub))
        pSub = nullptr;
    typedef void (*Vfn)(void*, void*, void*, void*, f32, bool, void*);
    reinterpret_cast<Vfn>((*pSelf->m_pChild62C8)[1])(pSelf->m_pChild62C8, p1, p2, p3, fl4, bFlag, pSub);
}
} // namespace detail_particles_small2

