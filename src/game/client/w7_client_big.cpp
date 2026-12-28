#include "tier0/platform.h"
#include <math.h>
#include <string.h>
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entity physics, bounds, and matrix helpers
// ---------------------------------------------------------------------------

struct Vec3B
{
    float x, y, z;
};

struct TimeScaleB
{
    u8    pad_00[0x68];
    float scale; // +0x68
};

struct GlobalsDtB
{
    u8    pad_00[0x30];
    float frametime; // +0x30
};

struct MoveEntB
{
    u8    pad_00[0xf0];
    Vec3B m_vOut; // +0xf0
    u8    pad_fc[0x28];
    Vec3B m_vVel; // +0x124
};

struct MoveWrapB
{
    u8        pad_00[0x10];
    MoveEntB* m_pEnt; // +0x10
};

struct AabbInB
{
    Vec3B m_vCenter;  // +0x00
    Vec3B m_vAngles;  // +0x0c
    float m_flRadius; // +0x18
    u32   pad_1c;
    float m_flMax;    // +0x20
    float m_flMin;    // +0x24
};

struct CntSlot4B
{
    u8 m_bActive;
    u8 pad[3];
};

struct CntEnt4B
{
    u8       pad_00[0x2267];
    CntSlot4B m_Slots[32]; // +0x2267 .. +0x22e3 (stride 4)
};

struct CntSlot2B
{
    u8 m_bActive;
    u8 pad;
};

struct CntEnt2B
{
    u8       pad_00[0x22e5];
    CntSlot2B m_Slots[32]; // +0x22e5 .. +0x2323 (stride 2)
};

struct CtorSlotB
{
    void** vtbl;
    u64    zero;
    s32    id;
    u32    flags;
};

struct CtorObjB
{
    void**    vtbl0;       // +0x00
    u64       pad_08;      // +0x08
    void**    vtbl1;       // +0x10
    void**    vtbl2;       // +0x18
    void**    vtbl3;       // +0x20
    void**    vtbl4;       // +0x28
    u8        pad_30[0x12d0];
    u32       m_nMode;     // +0x1300
    u32       pad_1304;
    CtorSlotB m_Slots[9];  // +0x1308
};

#pragma pack(push, 1)
struct BigInitObjB
{
    u16    pad_00;
    u16    f_02;
    u8     f_04;
    u8     pad_05;
    u8     f_06;
    u8     pad_07[0x251];
    u16    f_258;
    u16    pad_25a;
    s32    f_25c;
    float  f_260;
    u8     pad_264[0xc];
    u32    f_270;
    u8     pad_274[0x5];
    u16    f_279;
    u8     pad_27b;
    u8     f_27c;
    u8     pad_27d[0x2];
    u16    f_27f;
    u8     f_281;
    u8     pad_282[0x6];
    u32    f_288;
    u8     pad_28c[0x8];
    u64    f_294;
    u64    f_29c;
    u32    f_2a4;
    u16    f_2a8;
    u16    pad_2aa;
    float  f_2ac;
    void*  f_2b0[14];
    u32    f_320;
    u8     pad_324[0x350];
    u32    f_674;
    u8     pad_678[0x1a];
    u64    f_692[8];
    u32    f_6d2;
    u8     pad_6d6[0xe];
    u8     f_6e4;
    u8     pad_6e5[0xbff];
    u32    f_12e4;
    u8     pad_12e8[0x3250];
    u64    f_4538;
    u8     pad_4540[0x20];
    u64    f_4560;
    u32    f_4568;
    u32    pad_456c;
    u64    f_4570[3];
    u8     pad_4588[0x52b04];
    u32    f_5708c;
    u8     f_57090[0x300];
    u8     pad_57390[0x604];
    u64    f_57994;
    u64    f_5799c;
    u32    f_579a4;
    u64    f_579a8[4];
    u64    f_579c8;
    u64    f_579d0;
};
#pragma pack(pop)

struct XformEntB
{
    u8    pad_00[0xb8];
    Vec3B m_vVel;        // +0xb8
    u8    pad_c4[0x2d8];
    Vec3B m_vOrigin;     // +0x39c
    Vec3B m_vAngles;     // +0x3a8
    u8    pad_3b4[0x18a4];
    float m_Mat[3][3];   // +0x1c58
};

struct DistBoxB
{
    u8    pad_00[0x468];
    Vec3B m_vMins; // +0x468
    Vec3B m_vMaxs; // +0x474
};

extern "C"
{
    extern TimeScaleB* g_pTimeScaleB;
    extern GlobalsDtB* g_pGlobalsDtB;
    extern float       g_flEpsB;
    extern u8          g_bCtorFlagB;
    extern void*       g_CtorVtbl0B[];
    extern void*       g_CtorVtbl1B[];
    extern void*       g_CtorVtbl2B[];
    extern void*       g_CtorVtbl3B[];
    extern void*       g_CtorVtbl4B[];
    extern void*       g_CtorSlotVtblB[];
    extern char        g_szEmptyB[];
    extern u8          g_DistCtxB[];

    void Big_AngleVectors(const Vec3B* ang, Vec3B* fwd, Vec3B* right);
    void Big_BaseCtor(CtorObjB* pThis);
    void Big_InitSlot(CtorObjB* pThis, s32 idx, CtorObjB* pOwner);
    void Big_UpdateOrigin(Vec3B* pOrig, Vec3B* pAng);
    void Big_QueryDist(u8* pCtx, const Vec3B* pDelta, float scale, float* pOutA, float* pOutB);
}

extern "C" {

// @decomp va=0x14085f5c0 symbol=ClientEnt_CountActiveSlotsStride4 status=cleaned name=ClientEnt_CountActiveSlotsStride4 subsys=client_entities
int ClientEnt_CountActiveSlotsStride4(const CntEnt4B* pThis)
{
    int count = 0;
    for (int i = 0; i < 32; ++i)
    {
        if (pThis->m_Slots[i].m_bActive > 0)
            ++count;
    }
    return count;
}

// @decomp va=0x14085f930 symbol=ClientEnt_CountActiveSlotsStride2 status=cleaned name=ClientEnt_CountActiveSlotsStride2 subsys=client_entities
int ClientEnt_CountActiveSlotsStride2(const CntEnt2B* pThis)
{
    int count = 0;
    for (int i = 0; i < 32; ++i)
    {
        if (pThis->m_Slots[i].m_bActive > 0)
            ++count;
    }
    return count;
}

} // extern "C"
