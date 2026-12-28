// AI navigation state machine, squad propagation, and bitmask minimum search routines.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <float.h>

struct CEntInfoAI
{
    void* m_pEntity;        // +0x00
    u32 m_SerialNumber;     // +0x08
    u8 pad_0c[0x24];
}; // size 0x30

extern "C" CEntInfoAI g_ServerEntInfo[];

extern "C" void* g_pVTable_AINavBase;
extern "C" void* g_pVTable_AINavSub;
extern "C" Vector g_vecOriginDefault;

#pragma pack(push, 4)
struct CAINavState
{
    void* m_pVTable0;       // +0x00
    void* m_pField08;       // +0x08
    void* m_pVTable1;       // +0x10
    void* m_pField18;       // +0x18
    void* m_pField20;       // +0x20
    void* m_pField28;       // +0x28
    s32 m_nField30;         // +0x30
    u8 pad_34[0x0c];
    void* m_pField40;       // +0x40
    u8 m_bField48;          // +0x48
    u8 pad_49[0x03];
    s32 m_nField4c;         // +0x4c
    s32 m_nField50;         // +0x50
    u64 m_nMask[5];         // +0x54
    u8 pad_7c[0x08];
    Vector m_vecA;          // +0x84
    f32 m_flScaleA;         // +0x90
    s32 m_nZeroA;           // +0x94
    u8 m_bFlagA;            // +0x98
    u8 pad_99[0x17];
    Vector m_vecB;          // +0xb0
    f32 m_flScaleB;         // +0xbc
    s32 m_nZeroB;           // +0xc0
    u8 m_bFlagB;            // +0xc4
    u8 pad_c5[0x07];
    f32 m_flNeg1C;          // +0xcc
    u8 m_bFlagD0;           // +0xd0
    u8 pad_d1[0x03];
    f32 m_flRangeMin;       // +0xd4
    f32 m_flRangeMax;       // +0xd8
    f32 m_flNeg1DC;         // +0xdc
    u8 pad_e0[0x04];
    f32 m_flNeg1E4;         // +0xe4
    u64 m_nZeroE8;          // +0xe8
    f32 m_flNeg1F0;         // +0xf0
    u8 pad_f4[0x0c];
    f32 m_flNeg100;         // +0x100
    u64 m_nZero104;         // +0x104
    f32 m_flNeg10C;         // +0x10c
    u64 m_nZero110;         // +0x110
    u64 m_nZero118;         // +0x118
    u64 m_nZero120;         // +0x120
    s32 m_nZero128;         // +0x128
    f32 m_flDistMin;        // +0x12c
    f32 m_flDistMid;        // +0x130
    f32 m_flDistMax;        // +0x134
};
#pragma pack(pop)

struct CAITaskHeader
{
    s32 m_nTaskId;          // +0x00
};

struct CAISequenceNPC
{
    u8 pad_00[0x5980];
    CAITaskHeader* m_pCurTask; // +0x5980
    u8 pad_5988[0xac];
    u32 m_nCondPad : 20;
    u32 m_bCond20 : 1;
    u32 m_nCondRest : 11;   // +0x5a34
    u8 pad_5a38[0x02];
    u8 m_nCondByte;         // +0x5a3a
    u8 pad_5a3b[0x29d];
    u8 m_nActivityFlag;     // +0x5cd8
    u8 pad_5cd9[0xd8f];
    s32 m_nStepState;       // +0x6a68
    s32 m_nLoopCountA;      // +0x6a6c
    s32 m_nLoopCountB;      // +0x6a70
    s32 m_nMaxLoopsA;       // +0x6a74
    s32 m_nMaxLoopsB;       // +0x6a78
};

struct CVariantAI
{
    u8 pad_00[0x10];
    union
    {
        void* m_pValue;
        u8 m_bValue;
    };                      // +0x10
    u8 pad_18[0x0c];
    s32 m_nType;            // +0x24
};

struct CSquadMember
{
    u8 pad_00[0xb30];
    void* m_pSharedPtr;     // +0xb30
    u8 m_bSharedFlag;       // +0xb38
};

struct CSquadGroup
{
    u8 pad_00[0xb10];
    u32* m_pMembers;        // +0xb10
    u8 pad_b18[0x10];
    s32 m_nMemberCount;     // +0xb28
    u8 pad_b2c[0x0c];
    void* m_pSharedPtr;     // +0xb38
    u8 pad_b40[0x04];
    u8 m_bSharedFlag;       // +0xb44
};

FORCEINLINE void* ResolveEntAI(u32 handle)
{
    if (handle == 0xffffffffu)
        return NULL;
    u32 idx = handle & 0xffffu;
    u32 serial = handle >> 16;
    CEntInfoAI* info = &g_ServerEntInfo[idx];
    if (info->m_SerialNumber != serial)
        return NULL;
    return info->m_pEntity;
}

struct CBitVecAI
{
    u8 pad_00[0x08];
    u32* m_pInts;           // +0x08
};

// @decomp va=0x140f1b5a0 symbol=BitVec_FindMinFloatIndex status=matched subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 BitVec_FindMinFloatIndex(CBitVecAI* mask, const f32* values, s32 count)
{
    s32 bestIdx = -1;
    f32 bestVal = FLT_MAX;
    for (s32 i = 0; i < count; ++i)
    {
        if (mask->m_pInts[i >> 5] & (1u << (i & 31)))
        {
            f32 v = values[i];
            if (bestVal > v)
            {
                bestIdx = i;
                bestVal = v;
            }
        }
    }
    return bestIdx;
}
