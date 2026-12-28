#include "tier0/platform.h"
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entity ctors, bounds, vector, and UI helpers (batch 2)
// ---------------------------------------------------------------------------

struct Vec3J2
{
    float x, y, z;
};

struct GlobalsJ2
{
    u8 pad_00[0x30];
    float frametime; // +0x30
};

struct EntBoxJ2
{
    u8 pad_000[0x118];
    Vec3J2 m_vA; // +0x118
    Vec3J2 m_vB; // +0x124
};

struct EntStepWrapJ2
{
    void** vtbl;
    u8 pad_08[0x08];
    EntBoxJ2* m_pEnt; // +0x10
};

extern "C"
{
    extern GlobalsJ2* g_pGlobalsJ2;
    extern void* g_pVGuiJ2;
    extern void* g_pScreenJ2;
    extern void* g_pSysAJ2;
    extern void* g_pEntRegJ2;
    extern void* g_pEngineJ2;
    extern void* g_pMatSysJ2;
    extern void* g_pClientCtxJ2;
    extern void* g_pGlobalObjJ2;
    extern void* g_pKVKeyA;
    extern void* g_pKVKeyB;
    extern void* g_pKVKeyC;
    extern const char g_szStr1J2[];
    extern const char g_szStr2J2[];
    extern const char g_szReg1J2[];
    extern const char g_szReg2J2[];

    extern void* g_Vtbl0_A[];
    extern void* g_Vtbl10_A[];
    extern void* g_Vtbl18_A[];
    extern void* g_Vtbl20_A[];
    extern void* g_Vtbl28_A[];
    extern void* g_VtblA00_A[];
    extern void* g_VtblSub_A[];

    void C2_BaseInit(void* pThis);
    void C2_BaseInitInt(void* pThis, int a);
    void C2_BaseDtor(void* pThis);
    void C2_PanelBase(void* pThis, void* pKV);
    void C2_PanelPost(void* pThis);
    void C2_SubCall(void* pThis);
    void C2_ComputeScale(void* pThis, float a, float b, float c, Vec3J2* pMin, Vec3J2* pMax);
    void C2_EmitReg(void* pReg, const char* name, int size);
    void C2_InitFinalize();
    void C2_AngleVecs(const Vec3J2* ang, Vec3J2* fwd);
    void C2_PostReset(void* pThis);
    void C2_PostBase(void* pThis);
    void C2_ClearSlot(void* pThis);
    void C2_RegHandler(void* pThis, const char* name, void* fn);
    void C2_MemZero(void* dst, int val, size_t n);
    void C2_SetPanelStr(void* pPanel, const char* s, int flag);
    void C2_HelperFn1(void* pThis);
    void C2_HelperFn2(void* pThis);
    void C2_HelperFn3(void* pThis);
    void C2_HelperFn4(void* pThis);
    void C2_HelperFn5(void* pThis);
    void C2_HelperFn6(void* pThis);
    void C2_SubCtor(void* pSub);
    void C2_SubBase();
    void C2_SubInit(void* pCtx, void* pSub, void* pSelf);
    void* C2_GetSubCtx();
    void C2_VecHandlerA();
    void C2_VecHandlerB();
    void C2_PushVec(void* pMgr, int a, int b);
    void C2_ResetKV(void* pThis);
    void C2_DoExtra(void* pThis, void* pA, void* pB);
}

extern "C" {

struct ClientBoxSrcJ2
{
    u8 pad_00[0x24];
    Vec3J2 m_vMin; // +0x24
    Vec3J2 m_vMax; // +0x30
    u8 pad_3c[0x3c];
    int m_nCount;  // +0x78
    int m_nId;     // +0x7c
    Vec3J2 m_vOff; // +0x80
    u8 pad_8c[0x08];
    int m_nFlags;  // +0x94
};

struct ClientBoxDstJ2
{
    u8 pad_00[0x54];
    int m_nFlags;   // +0x54
    u8 pad_58[0x04];
    Vec3J2 m_vMin;  // +0x5c
    Vec3J2 m_vMax;  // +0x68
    u8 pad_74[0x60];
    Vec3J2 m_vSize; // +0xd4
    u8 pad_e0[0x20];
    Vec3J2 m_vOff;  // +0x100
    u8 pad_10c[0x08];
    int m_nId;      // +0x114
    float m_flCnt;  // +0x118
};

struct ClientObj6333
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x9d0];
    u64 m_uA;     // +0xa00
    float m_fA;   // +0xa08
    u8 pad_a0c[0x0c];
    u64 m_uB;     // +0xa18
    float m_fB;   // +0xa20
    float m_fC;   // +0xa24
    float m_fD;   // +0xa28
    u32 m_uColor; // +0xa2c
    u32 m_uColor2;// +0xa30
    u8 pad_a34[0x104];
    u64 m_uC;     // +0xb38
    u64 m_uD;     // +0xb40
};

struct ClientObj886A
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0xce0];
    u64 m_h[8]; // +0xd10..+0xd4f
};

// @decomp va=0x140886a00 symbol=ClientObj886A_Ctor status=cleaned name=ClientObj886A_Ctor subsys=client_entities
ClientObj886A* ClientObj886A_Ctor(ClientObj886A* pThis)
{
    C2_BaseInitInt(pThis, 0);
    pThis->vtbl0 = g_Vtbl0_A;
    pThis->vtbl10 = g_Vtbl10_A;
    pThis->vtbl18 = g_Vtbl18_A;
    pThis->vtbl20 = g_Vtbl20_A;
    pThis->vtbl28 = g_Vtbl28_A;
    for (int i = 0; i < 8; ++i)
        pThis->m_h[i] = 0xffffffffffffffffull;
    return pThis;
}

struct ClientObj6928
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x12d2];
    u16 m_wFlag; // +0x1302
    u32 m_nA;    // +0x1304
    u8 pad_1308[0x18];
    u32 m_nB;    // +0x1320
};

struct ClientObj6961
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x1398];
    u64 m_uA; // +0x13c8
    int m_nB; // +0x13d0
};

struct ClientObj62B7
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x68];
    u32 m_fFlags; // +0x98
    u8 pad_9c[0x6b8];
    u8 m_nMode;   // +0x754
};

// @decomp va=0x14062b7e0 symbol=ClientObj62B7_Ctor status=cleaned name=ClientObj62B7_Ctor subsys=client_entities
ClientObj62B7* ClientObj62B7_Ctor(ClientObj62B7* pThis)
{
    C2_BaseInit(pThis);
    pThis->m_fFlags |= 0x800;
    pThis->vtbl0 = g_Vtbl0_A;
    pThis->vtbl10 = g_Vtbl10_A;
    pThis->vtbl18 = g_Vtbl18_A;
    pThis->vtbl20 = g_Vtbl20_A;
    pThis->vtbl28 = g_Vtbl28_A;
    pThis->m_nMode = 2;
    return pThis;
}

struct ClientObj6D90
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0xa50];
    u64 m_uA; // +0xa80
    u32 m_nB; // +0xa88
};

// @decomp va=0x1406d9020 symbol=ClientObj6D90_Ctor status=cleaned name=ClientObj6D90_Ctor subsys=client_entities
ClientObj6D90* ClientObj6D90_Ctor(ClientObj6D90* pThis)
{
    C2_BaseInit(pThis);
    pThis->m_uA = 0;
    pThis->vtbl0 = g_Vtbl0_A;
    pThis->vtbl10 = g_Vtbl10_A;
    pThis->vtbl18 = g_Vtbl18_A;
    pThis->vtbl20 = g_Vtbl20_A;
    pThis->vtbl28 = g_Vtbl28_A;
    pThis->m_nB = 0xffffffffu;
    return pThis;
}

struct ClientObj89BB
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x9d0];
    void* vtblA00; // +0xa00
    u8 pad_a08[0x78];
    u64 m_uSub;    // +0xa80
};

// @decomp va=0x14089bb90 symbol=ClientObj89BB_Ctor status=cleaned name=ClientObj89BB_Ctor subsys=client_entities
ClientObj89BB* ClientObj89BB_Ctor(ClientObj89BB* pThis)
{
    C2_BaseInit(pThis);
    pThis->vtbl0 = g_Vtbl0_A;
    pThis->vtbl10 = g_Vtbl10_A;
    pThis->vtbl18 = g_Vtbl18_A;
    pThis->vtbl20 = g_Vtbl20_A;
    pThis->vtbl28 = g_Vtbl28_A;
    pThis->vtblA00 = g_VtblA00_A;
    return pThis;
}

// @decomp va=0x14090cb20 symbol=ClientObj90CB_Ctor status=cleaned name=ClientObj90CB_Ctor subsys=client_entities
ClientObj89BB* ClientObj90CB_Ctor(ClientObj89BB* pThis)
{
    C2_BaseInit(pThis);
    pThis->vtbl0 = g_Vtbl0_A;
    pThis->vtbl10 = g_Vtbl10_A;
    pThis->vtbl18 = g_Vtbl18_A;
    pThis->vtbl20 = g_Vtbl20_A;
    pThis->vtbl28 = g_Vtbl28_A;
    pThis->vtblA00 = g_VtblA00_A;
    C2_SubCtor(reinterpret_cast<u8*>(pThis) + 0xa08);
    return pThis;
}

#pragma pack(push, 4)
struct ClientObj736A
{
    void* vtbl0;
    void* vtbl8;
    u8 m_sub[0x130]; // +0x10
    u64 m_uA;        // +0x140
    u32 m_nB;        // +0x148
    u64 m_uC;        // +0x14c
};
#pragma pack(pop)

// @decomp va=0x140925730 symbol=ClientPanel_ResetFlags status=cleaned name=ClientPanel_ResetFlags subsys=client_entities
void ClientPanel_ResetFlags(u8* pThis)
{
    *reinterpret_cast<u16*>(pThis + 0x31e) |= 0x18;
    *reinterpret_cast<u32*>(pThis + 0x320) = 0;
    *reinterpret_cast<u64*>(pThis + 0x328) = 0;
    pThis[0x33c] = 0;
    void** vtbl = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (*)(void*, int, int)>(vtbl[0x798 / 8])(pThis, 0, 0);
    vtbl = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (*)(void*, int, bool)>(vtbl[0x920 / 8])(pThis, 0x6c, true);
    vtbl = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (*)(void*, int)>(vtbl[0x928 / 8])(pThis, 0);
    vtbl = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (*)(void*, bool)>(vtbl[0x268 / 8])(pThis, true);
}

struct ClientRecordJ2
{
    int m_nId;
    u32 pad_04;
    float m_flVal;
    Vec3J2 m_vA;
    Vec3J2 m_vB;
    u64 m_uZero0[3];
    Vec3J2 m_vC;
    u64 m_uZero1[3];
};

// @decomp va=0x14066c0f0 symbol=ClientEnt_ClearSlots7 status=cleaned name=ClientEnt_ClearSlots7 subsys=client_entities
void ClientEnt_ClearSlots7(u8* pThis)
{
    C2_ClearSlot(pThis + 0x180);
    C2_ClearSlot(pThis + 0x17c);
    C2_ClearSlot(pThis + 0x178);
    C2_ClearSlot(pThis + 0x174);
    C2_ClearSlot(pThis + 0x168);
    C2_ClearSlot(pThis + 0x164);
    C2_ClearSlot(pThis + 0x160);
}

struct GlobalsTimeJ2
{
    u8 pad_00[0x10];
    float curtime; // +0x10
};

struct GlobalsBaseJ2
{
    u8 pad_00[0x68];
    float offset; // +0x68
};

// @decomp va=0x1406015e0 symbol=ClientEnt_SyncFields status=cleaned name=ClientEnt_SyncFields subsys=client_entities
void ClientEnt_SyncFields(u8* pThis)
{
    *reinterpret_cast<u32*>(pThis + 0x101c) = *reinterpret_cast<u32*>(pThis + 0xac);
    *reinterpret_cast<u32*>(pThis + 0x1040) = *reinterpret_cast<u32*>(pThis + 0xf14);
    *reinterpret_cast<u32*>(pThis + 0x103c) = *reinterpret_cast<u32*>(pThis + 0xef4);
    pThis[0x1028] = pThis[0xa16];
    pThis[0xa15] = pThis[0xa14];
    C2_SubCall(pThis);
    C2_PostBase(pThis - 0x18);
}

// @decomp va=0x140749f10 symbol=ClientPanel_ApplyTwoInts status=cleaned name=ClientPanel_ApplyTwoInts subsys=client_entities
void ClientPanel_ApplyTwoInts(u8* pThis, void* pKV)
{
    C2_PanelBase(pThis, pKV);
    void** kvVtbl = *reinterpret_cast<void***>(pKV);
    *reinterpret_cast<int*>(pThis + 0x27c) = reinterpret_cast<int (*)(void*, const char*, bool)>(kvVtbl[0x18 / 8])(pKV, g_szStr1J2, false);
    kvVtbl = *reinterpret_cast<void***>(pKV);
    *reinterpret_cast<int*>(pThis + 0x280) = reinterpret_cast<int (*)(void*, const char*, bool)>(kvVtbl[0x18 / 8])(pKV, g_szStr2J2, false);
    C2_PostReset(pThis);
}

// @decomp va=0x1406e0ed0 symbol=ClientEnt_UpdateAngleDelta status=cleaned name=ClientEnt_UpdateAngleDelta subsys=client_entities
void ClientEnt_UpdateAngleDelta(u8* pThis)
{
    C2_SubCall(pThis);
    const float scale = 1.0f / 64.0f;
    for (int i = 0; i < 3; ++i)
    {
        int d = (*reinterpret_cast<int*>(pThis + 0x1374 + i * 4) - *reinterpret_cast<int*>(pThis + 0x1368 + i * 4)) & 0x7fff;
        if (d >= 0x4000) d -= 0x8000;
        *reinterpret_cast<float*>(pThis + 0x1380 + i * 4) = static_cast<float>(d) * scale;
    }
}

// @decomp va=0x1406f4320 symbol=ClientPanel_SetMode status=cleaned name=ClientPanel_SetMode subsys=client_entities
void ClientPanel_SetMode(u8* pThis, int mode)
{
    *reinterpret_cast<int*>(pThis + 0x2f4) = mode;
    const char* s = (mode != 1) ? g_szStr2J2 : g_szStr1J2;
    void** vtbl = *reinterpret_cast<void***>(g_pSysAJ2);
    const char* localized = reinterpret_cast<const char* (*)(void*, const char*)>(vtbl[0x60 / 8])(g_pSysAJ2, s);
    u8* sub = *reinterpret_cast<u8**>(pThis + 0x320);
    C2_SetPanelStr(*reinterpret_cast<void**>(sub + 0x280), localized, 0);
    void** subVtbl = *reinterpret_cast<void***>(sub);
    reinterpret_cast<void (*)(void*, int, int)>(subVtbl[0x240 / 8])(sub, 0, 0);
}

} // extern "C"
