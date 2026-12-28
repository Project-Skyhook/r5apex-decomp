#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entity array removal, flags, timers, and input helpers
// ---------------------------------------------------------------------------

struct Vec3GZ3
{
    float x, y, z;
};

struct Elem98GZ3
{
    __m128 m[9];
    double d;
};

struct UtlVec98GZ3
{
    Elem98GZ3* m_pMemory; // +0x00
    u8         pad_08[0x10];
    s32        m_Size;    // +0x18
};

struct Interp61BGZ3
{
    u8    pad_00[0xe0];
    float* m_pPrev;   // +0xe0
    float* m_pCur;    // +0xe8
    u8    pad_f0[0x18];
    Vec3GZ3 m_vec108; // +0x108
    u8    pad_114[0x314];
    Vec3GZ3 m_vec428; // +0x428
    u8    pad_434[0x3c8];
    u8    m_b7FC;     // +0x7fc
};

struct ConVarIntGZ3
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct GlobalVarsGZ3
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct ConVarFltGZ3
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct BoneTableGZ3
{
    u8  pad_00[0x140];
    u8* m_pEntries; // +0x140
    u8  pad_148[0x10];
    s32* m_pMap;    // +0x158
};

struct Ent6DEGZ3;
struct Ent6DEVtblGZ3
{
    u8   pad_00[0x3a0];
    void (*SetNextThink)(Ent6DEGZ3* pThis, float flTime); // +0x3a0
};
struct Ent6DEGZ3
{
    Ent6DEVtblGZ3* vtbl;
    u8             pad_08[0x9f8];
    s32            m_nBoneIdx; // +0xa00
    u8             pad_a04[0x58];
    u8             m_bA5C;     // +0xa5c
};

struct BoneFollowerGZ3
{
    u8  pad_00[0x08];
    s32 m_nHandle; // +0x08
    u8  pad_0c[0x49];
    u8  m_bQueued; // +0x55
};

struct SortItem5CAGZ3
{
    u8    pad_00[0x1c];
    float m_flKey;  // +0x1c
    u8    m_bFlag;  // +0x20
};

struct Ent693SubGZ3;
struct Ent693SubVtblGZ3
{
    u8   pad_00[0x118];
    bool (*Check)(Ent693SubGZ3* pThis); // +0x118
};
struct Ent693SubGZ3
{
    Ent693SubVtblGZ3* vtbl;
};

struct Ent693GZ3
{
    u8  pad_00[0x742];
    u16 m_hSlot;  // +0x742
    u8  pad_744[0xbbe];
    u8  m_b1302;  // +0x1302
};

struct Ent61DGZ3;
struct Ent61DVtblGZ3
{
    u8   pad_00[0x1c8];
    void (*Notify)(Ent61DGZ3* pThis, s32 val); // +0x1c8
};
struct Ent61DGZ3
{
    Ent61DVtblGZ3* vtbl;
};

struct Rend5EDGZ3;
struct Rend5EDVtblGZ3
{
    u8   pad_00[0x10];
    void (*Prepare)(Rend5EDGZ3* pThis); // +0x10
};
struct Rend5EDGZ3
{
    Rend5EDVtblGZ3* vtbl;
};

struct Ent5EDGZ3
{
    u8         pad_00[0x10];
    Rend5EDGZ3 m_Rend; // +0x10
    u8         pad_18[0xef4];
    float      m_flScale; // +0xf0c
};

struct Mat3x4GZ3
{
    float m[3][4];
};

struct Input701SysGZ3;
struct Input701SysVtblGZ3
{
    u8   pad_00[0x878];
    void (*OnKey)(Input701SysGZ3* pThis, u8* pEntry, s32 nVal); // +0x878
};
struct Input701SysGZ3
{
    Input701SysVtblGZ3* vtbl;
};

struct InputSlot701GZ3
{
    u8 m_pad[0xe30];
};

struct Ent75FSubGZ3;
struct Ent75FSubVtblGZ3
{
    u8   pad_00[0x198];
    void (*Fn198)(Ent75FSubGZ3* pThis, void* pArg, void* pGlobal); // +0x198
};
struct Ent75FSubGZ3
{
    Ent75FSubVtblGZ3* vtbl;
};

struct Ent75FClassGZ3
{
    u8             pad_00[0x228];
    Ent75FSubGZ3** m_ppSubs; // +0x228
};

struct Ent75FVtblGZ3
{
    u8             pad_00[0x98];
    Ent75FClassGZ3* m_pClass; // +0x98
};

struct Ent75FGZ3
{
    Ent75FVtblGZ3* vtbl;
    u8             pad_08[0x08];
    u16            m_w10; // +0x10
    s16            m_s12; // +0x12
};

struct ShadowMgr5D2GZ3
{
    u8  pad_00[0x08];
    s32 m_nHandle; // +0x08
    u8  pad_0c[0x284];
    u8  m_bActive; // +0x290
};

struct ShadowState5D2GZ3
{
    u8  pad_00[0x14];
    u32 m_nFlags; // +0x14
};

struct IShadowSys5D2GZ3;
struct IShadowSys5D2VtblGZ3
{
    u8                 pad_00[0xe8];
    ShadowState5D2GZ3* (*GetState)(IShadowSys5D2GZ3* pThis); // +0xe8
};
struct IShadowSys5D2GZ3
{
    IShadowSys5D2VtblGZ3* vtbl;
};

extern "C"
{
    extern ConVarIntGZ3*     g_pFlag_61B;
    extern BoneTableGZ3*     g_pBoneTable_6DE;
    extern ConVarFltGZ3*     g_pDelay_6DE;
    extern GlobalVarsGZ3*    g_pGlobals_GZ3;
    extern volatile s32      g_nQueueWrite_5FB;
    extern volatile s32      g_nQueueMax_5FB;
    extern s32               g_Queue_5FB[0x4000];
    extern u8                g_EntFlags_693[];
    extern ConVarIntGZ3*     g_pBatchCount_61D;
    extern u32               g_nMaxEnt_61D;
    extern s32               g_EntIds_61D[];
    extern Ent61DGZ3*        g_pEnts_61D[];
    extern Input701SysGZ3*   g_pInputSys_701;
    extern u8                g_ArgA_75F[];
    extern u8                g_ArgB_75F[];
    extern IShadowSys5D2GZ3* g_pShadowSys_5D2;
    extern u8                g_ShadowPool_5D2[];
}

extern "C" {

// @decomp va=0x1406de260 symbol=SetFlagAndThink_6DE260 status=cleaned name=sub_1406de260 subsys=client_entities
void SetFlagAndThink_6DE260(Ent6DEGZ3* pThis, u8 bFlag)
{
    BoneTableGZ3* pTbl = g_pBoneTable_6DE;
    s32 mapped = pTbl->m_pMap[pThis->m_nBoneIdx];
    if (mapped == -1)
        return;
    if (!(pTbl->m_pEntries + static_cast<s64>(mapped) * 0x70))
        return;
    pThis->m_bA5C = bFlag;
    pThis->vtbl->SetNextThink(pThis, g_pDelay_6DE->m_flVal + g_pGlobals_GZ3->curtime);
}

// @decomp va=0x14061d340 symbol=NotifyEntBatch_61D340 status=cleaned name=sub_14061d340 subsys=client_entities
void NotifyEntBatch_61D340(u32 start)
{
    u32 end = start + static_cast<u32>(g_pBatchCount_61D->m_nVal);
    if (g_nMaxEnt_61D < end)
        end = g_nMaxEnt_61D;
    for (u32 i = start; i < end; ++i)
        g_pEnts_61D[i]->vtbl->Notify(g_pEnts_61D[i], g_EntIds_61D[i]);
}

} // extern "C"
