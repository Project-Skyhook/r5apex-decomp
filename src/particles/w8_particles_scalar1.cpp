// Scalar particle collection, control point, state, geometry, and Squirrel type helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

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


