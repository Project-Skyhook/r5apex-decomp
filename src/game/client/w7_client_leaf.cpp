#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entity pure leaf helpers (math, state, handles, flags)
// ---------------------------------------------------------------------------

struct Vec3L
{
    float x, y, z;
};

struct TimeGlobalL
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct TimeOffsetL
{
    u8    pad_00[0x68];
    float offset; // +0x68
};

struct CVarIntL
{
    u8  pad_00[0x6c];
    s32 m_nValue; // +0x6c
};

struct CEntInfoL
{
    void* m_pEntity;
    u32   m_SerialNumber;
    u8    pad_0c[0x14];
};

struct SlotItemL
{
    u8  pad_00[0x08];
    void* m_pA;   // +0x08
    u8  pad_10[0x10];
    u8  m_bFlag;  // +0x20
    u8  pad_21[0x07];
    void* m_pB;   // +0x28
    u8  m_bZero;  // +0x30
    u8  pad_31[0x03];
    u64 m_u0;     // +0x34
    u64 m_u1;     // +0x3c
    u64 m_u2;     // +0x44
    u8  pad_4c[0x14];
};

struct SlotContainerL
{
    u8        pad_00[0x08];
    void*     m_pOwner; // +0x08
    u32       m_nId;    // +0x10
    u8        pad_14[0x0c];
    u8        m_bInit;  // +0x20
    u8        pad_21[0x07];
    struct Item {
        void* pOwner;   // +0x00
        u8    bFlag;    // +0x08
        u8    pad[3];
        u64   u0;       // +0x0c
        u64   u1;       // +0x14
        u64   u2;       // +0x1c
        u8    tail[0x14];
    } m_Items[6];       // +0x28, stride 0x38
    u8        pad_178[0x28];
    u32       m_nActive;// +0x1a0
};

struct RingItemL
{
    u8 data[0xc0];
};

struct SortElemL
{
    u8    pad_00[0x1c];
    float m_flScore; // +0x1c
    u8    m_bFlag;   // +0x20
};

struct HandleRowL
{
    s32 m_nId;
    u8  pad_04[0x27c - 4];
};

struct EntitySlotL
{
    u8  pad_00[0x20];
    s32 m_nId;
};

struct CVarOffL
{
    u8    pad_00[0x2240];
    u8*   m_pData; // +0x2240
    u8    pad_2248[0x824];
    float m_flVal; // +0x2a6c
    u8    pad_2a70[0x248];
    float m_flScale; // +0x2cb8
};

struct GlobalPairL
{
    u8    pad_00[0x250];
    float m_flTime; // +0x250
};

struct BitEntL
{
    u8    pad_00[0x98];
    u32   m_fFlags; // +0x98
    u8    pad_9c[0x259c];
    Vec3L m_vMinA;  // +0x2638
    Vec3L m_vMaxA;  // +0x2644
    Vec3L m_vMinB;  // +0x2650
    Vec3L m_vMaxB;  // +0x265c
};

struct CopyEntL
{
    u8    pad_00[0xa4];
    Vec3L m_v0; // +0xa4
    Vec3L m_v1; // +0xb0
    Vec3L m_v2; // +0xbc
    Vec3L m_v3; // +0xc8
};

struct StateEntL
{
    u8    pad_000[0x2b8];
    s32   m_a[2]; // +0x2b8
    s32   m_b[2]; // +0x2c0
    float m_c[2]; // +0x2c8
    s32   m_d[2]; // +0x2d0
    s32   m_e[2]; // +0x2d8
    float m_f[2]; // +0x2e0
    s32   m_g;    // +0x2e8
    u8    pad_2ec[0x08];
    s32   m_h;    // +0x2f4
    u8    pad_2f8[0x08];
    float m_i[2]; // +0x300
    u8    pad_308[0x18];
    s32   m_j;    // +0x320
    u8    pad_324[0x5c];
    u8    m_bPos; // +0x380
};

struct MatItemL
{
    s32 m_nA;
    u32 m_nB;
    u32 m_nC;
    Vec3L m_vPos;
    float m_f[12];
    s32 m_nEnd;
};

struct CacheEntL
{
    u8    pad_00[0x40];
    s32   m_nMode;   // +0x40
    u8    pad_44[0x08];
    Vec3L m_vPos;    // +0x4c
    u8    pad_58[0x6c];
    Vec3L m_vVel;    // +0xc4
};

struct SubTrackL
{
    u8    pad_00[0x08];
    u8*   m_pData;   // +0x08
    u8    pad_10[0x08];
    u8*   m_pAlt;    // +0x18
};

struct CBitEnt64L
{
    u8  m_nIdx;  // +0x00
    u8  pad_01[3];
    u16 m_nRef;  // +0x04
    u8  m_nType; // +0x06
};

struct CEntListBaseL
{
    u8  pad_00[0x40];
    u32 m_fFlags[1];
};

struct CSlotMgr623L
{
    u8  pad_00[0x8d8];
    u16 m_wSlots[4]; // +0x8d8
};

struct CSlotArr623L
{
    s32   m_nCount;
    u32   m_pad;
    void* m_pItems[0x8000];
};

struct CNode83FL
{
    u8    pad_00000[0x42ef8];
    float m_flA; // +0x42ef8
    float m_flB; // +0x42efc
    u8    pad_42f00[0x4c - 8];
};

struct CFlagSlot5CFL
{
    u8  pad_00[0x0c];
    u32 m_fFlags; // +0x0c
    u8  pad_10[0x130];
};

struct CFlagMgr5CFL
{
    u8             pad_000[0x1d0];
    CFlagSlot5CFL* m_pSlots; // +0x1d0
};

extern "C"
{
    extern TimeGlobalL* g_pTimeL;
    extern TimeOffsetL* g_pTimeOffL;
    extern CVarIntL* g_pCVarIntL;
    extern CEntInfoL g_EntListL[];
    extern Vec3L g_VecAL;
    extern Vec3L g_VecBL;
    extern Vec3L g_VecCL;
    extern Vec3L g_VecDL;
    extern Vec3L g_VecCacheL;
    extern s32 g_RingCountL;
    extern RingItemL g_RingBufL[];
    extern s32 g_OffA_L;
    extern s32 g_OffB_L;
    extern s32 g_OffC_L;
    extern CSlotArr623L g_SlotArrL[];
    extern u8 g_bInit82AL;
    extern void* g_Vtbl82A_0[];
    extern void* g_Vtbl82A_1[];
    extern void* g_Vtbl82A_2[];
    extern u64 g_Ptr82A_0;
    extern u64 g_Ptr82A_1;
    extern u8 g_BitArr5C8L[];
    extern s32 g_Count5C8L;
    extern u16 g_Out5C8L[];
    extern GlobalPairL* g_pGlob643L;
    extern u32 g_Count83FL;
    extern u32 g_LastTick83FL;
    extern CNode83FL g_Nodes83FL[];
    extern u32 g_Handle609L;
    extern CEntListBaseL* g_pList617L;
    extern u8 g_BitMap71CL[];
    extern u8 g_FreeCtx71CL[];
    extern float g_FlLast771L;
    extern float g_FlSave771L;
    extern float g_FlVal771L;
    extern u64 g_Flag771L;
    extern u32 g_Mode771L;
    extern float g_FlTime771L;
    extern const char g_szWarn771L[];
    extern float g_FlPrev737L;
    extern float g_FlCur737L;

    void Leaf_Call61AAE0(void* pThis);
    void Leaf_Call61AE90(void* pEnt, s32 a, s32 b, s32 c);
    void Leaf_Call436450(void* pCtx, s32 id);
    void Leaf_Call7C17F0(void* pThis, float val, bool bFlag);
    void Leaf_Warn(const char* fmt, ...);
}

extern "C" {

// @decomp va=0x1407b9f00 symbol=Client_GetGlobalVecPair status=cleaned name=Client_GetGlobalVecPair subsys=client_entities
void Client_GetGlobalVecPair(void* a, void* b, void* c, Vec3L* pOutA, Vec3L* pOutB)
{
    pOutA->x = g_VecAL.x; pOutA->y = g_VecAL.y; pOutA->z = g_VecAL.z;
    pOutB->x = g_VecBL.x; pOutB->y = g_VecBL.y; pOutB->z = g_VecBL.z;
}

// @decomp va=0x1407b9f60 symbol=Client_GetGlobalVecQuad status=cleaned name=Client_GetGlobalVecQuad subsys=client_entities
void Client_GetGlobalVecQuad(void* a, Vec3L* pA, Vec3L* pB, Vec3L* pC, Vec3L* pD)
{
    pA->x = g_VecAL.x; pA->y = g_VecAL.y; pA->z = g_VecAL.z;
    pB->x = g_VecBL.x; pB->y = g_VecBL.y; pB->z = g_VecBL.z;
    pC->x = g_VecCL.x; pC->y = g_VecCL.y; pC->z = g_VecCL.z;
    if (pD)
    {
        pD->x = g_VecDL.x; pD->y = g_VecDL.y; pD->z = g_VecDL.z;
    }
}

// @decomp va=0x1405f5eb0 symbol=ClientEnt_SyncShadowFields status=cleaned name=ClientEnt_SyncShadowFields subsys=client_entities
void ClientEnt_SyncShadowFields(u8* pThis)
{
    *reinterpret_cast<u32*>(pThis + 0x101c) = *reinterpret_cast<u32*>(pThis + 0xac);
    *reinterpret_cast<u32*>(pThis + 0x1040) = *reinterpret_cast<u32*>(pThis + 0xf14);
    *reinterpret_cast<u32*>(pThis + 0x103c) = *reinterpret_cast<u32*>(pThis + 0xef4);
    pThis[0x1028] = pThis[0xa16];
    pThis[0xa15] = pThis[0xa14];
    Leaf_Call61AAE0(pThis);
}

// @decomp va=0x140782dd0 symbol=Client_PushRingItem status=cleaned name=Client_PushRingItem subsys=client_entities
void Client_PushRingItem(const RingItemL* pItem)
{
    s32 idx = _InterlockedExchangeAdd(reinterpret_cast<long*>(&g_RingCountL), 1);
    if (idx >= 4000)
        return;
    g_RingBufL[idx] = *pItem;
}

// @decomp va=0x14083f930 symbol=CopyEnt_GetVecs status=cleaned name=CopyEnt_GetVecs subsys=client_entities
void CopyEnt_GetVecs(const CopyEntL* pThis, Vec3L* p0, Vec3L* p1, Vec3L* p2, Vec3L* p3)
{
    p0->x = pThis->m_v0.x; p0->y = pThis->m_v0.y; p0->z = pThis->m_v0.z;
    p1->x = pThis->m_v1.x; p1->y = pThis->m_v1.y; p1->z = pThis->m_v1.z;
    p2->x = pThis->m_v2.x; p2->y = pThis->m_v2.y; p2->z = pThis->m_v2.z;
    if (p3)
    {
        p3->x = pThis->m_v3.x; p3->y = pThis->m_v3.y; p3->z = pThis->m_v3.z;
    }
}

// @decomp va=0x140769900 symbol=CacheEnt_GetPredictPos status=cleaned name=CacheEnt_GetPredictPos subsys=client_entities
const Vec3L* CacheEnt_GetPredictPos(const CacheEntL* pThis)
{
    if (pThis->m_nMode != 5 && pThis->m_nMode != 7)
        return &pThis->m_vPos;
    const float kScale = 0.5f;
    g_VecCacheL.x = pThis->m_vPos.x + pThis->m_vVel.x * kScale;
    g_VecCacheL.y = pThis->m_vPos.y + pThis->m_vVel.y * kScale;
    g_VecCacheL.z = pThis->m_vPos.z + pThis->m_vVel.z * kScale;
    return &g_VecCacheL;
}

// @decomp va=0x14082afa0 symbol=Client_InitOnce82A status=cleaned name=Client_InitOnce82A subsys=client_entities
void Client_InitOnce82A()
{
    extern void* g_Target82A_0;
    extern void* g_Target82A_1;
    extern void* g_Target82A_2;
    if (g_bInit82AL)
        return;
    g_bInit82AL = 1;
    g_Target82A_0 = g_Vtbl82A_0;
    g_Target82A_1 = g_Vtbl82A_1;
    g_Target82A_2 = g_Vtbl82A_2;
    g_Ptr82A_0 = 0;
    g_Ptr82A_1 = 0;
}

struct GlobalDtL { u8 pad[0x30]; float dt; };
struct CenterOffL { u8 pad[0x28]; float val; };

} // extern "C"
