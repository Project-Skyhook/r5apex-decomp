#include <xmmintrin.h>
#include <emmintrin.h>
#include "tier0/platform.h"

namespace Jcc0Batch1_W13CA1
{

struct Vector3 { f32 x, y, z; };
struct Matrix3x4 { f32 m[3][4]; };

struct __declspec(align(16)) StaticObj_164323250
{
    void* vtbl;           // +0x000
    s32   f008;           // +0x008
    u32   pad00c;         // +0x00c
    __m128i z010[8];      // +0x010..+0x08f
    u64   z090;           // +0x090
    u8    pad098[0x20];   // +0x098..+0x0b7
    u64   z0b8;           // +0x0b8
    __m128i z0c0[18];     // +0x0c0..+0x1df
    u64   z1e0;           // +0x1e0
    s32   f1e8;           // +0x1e8
    u32   f1ec;           // +0x1ec
    u32   f1f0;           // +0x1f0
    u32   pad1f4;         // +0x1f4
    u64   z1f8;           // +0x1f8
    u8    pad200[0x80];   // +0x200..+0x27f
    s32   f280;           // +0x280
    u32   z284;           // +0x284
    u32   z288;           // +0x288
    u32   z28c;           // +0x28c
    u8    z290;           // +0x290
};

struct IEnvWindSub { virtual void Reset(s32 nSeed) = 0; };

struct PixelVisNode
{
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 e;
};

struct PixelVisList
{
    PixelVisNode* m_pMem;
};

struct ConVarRef
{
    void* vtbl;
    u8    pad[0x40];
    ConVarRef* m_pParent;
};

struct ConVarPair
{
    ConVarRef* a;
    ConVarRef* b;
};

struct ViewRenderSystem
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

struct IEngineVGui
{
    u8 pad[0x80];
};

extern "C" void* vtbl_1413CAE20;
extern "C" StaticObj_164323250 g_obj_164323250;
extern "C" void* vtbl_1413CD498;
extern "C" void* vtbl_1413DB5A0;
extern "C" void* vtbl_1413DB010;
extern "C" void* vtbl_1413CA780;
extern "C" void* vtbl_1413EA460;
extern "C" void* vtbl_1413CE760;
extern "C" void* vtbl_1413DEB18;
extern "C" void* vtbl_1413DE008;
extern "C" void* vtbl_1413CE710;
extern "C" void* vtbl_1413CB078;
extern "C" void* vtbl_1413E3330;

extern "C" f32 g_flt_1415BC144; // 65536.0f or period
extern "C" f32 g_flt_1415BB59C; // 0.5f
extern "C" f32 g_flt_1415BB344; // DEG2RAD
extern "C" void BaseEntCtor_1406161B0(void* pThis);
extern "C" void BaseEntSubCtor_14062B7E0(void* pThis);
extern "C" f32 FloatFloor_141201848(f32 x);
extern "C" f32 FloatTan_1412042B0(f32 x);
extern "C" void EnvWindBase_14061DF10(void* pThis, s32 nUpdateType);
extern "C" void AngleMatrix_14042CFC0(const Vector3* pAngles, Matrix3x4* pOut);

extern "C" u8* g_pVisCfg_141F116A8;
extern "C" u8 g_bVisEnabled_1422B7E86;
extern "C" PixelVisList g_visListA_1422B7E38;
extern "C" PixelVisList g_visListB_1422B7DD8;
extern "C" u16 g_visHeadA_1422B7E80;
extern "C" u16 g_visHeadB_1422B7E82;
extern "C" u16 g_visHeadC_1422B7E84;
extern "C" u16 AllocVisNodeA_1406B7AE0(PixelVisList* pList, u16 nParent);
extern "C" u16 AllocVisNodeB_1406B7920(PixelVisList* pList, u16 nParent);
extern "C" void* (*g_pfnGetList_14C1DF318)(void* pFn, s32 a, s32 b);
extern "C" void (*g_pfnFinish_14C1DF328)(s32 a);
extern "C" void CallbackKey_14026AA50();
extern "C" void CallbackTarget_140649D20();

extern "C" void ConVarRefInit_140925080(ConVarPair* pOut, const char* pszName);
extern "C" void** g_pRenderSingleton_141809668;
extern "C" s32 g_nCVarIdx_14D4DCF8C;
extern "C" u8* g_pCVarA_1418843F8;
extern "C" u8* g_pCVarB_141884538;
extern "C" u8* g_pViewSystem_14D415040;
extern "C" u8* g_pEngineClient_14D40B3B0;
extern "C" f32 C_Player_GetFOV_140861560(void* pPlayer);
extern "C" u8* g_pModelInfo_14D413E20;

} // namespace Jcc0Batch1_W13CA1

using namespace Jcc0Batch1_W13CA1;

// @decomp va=0x14064a430 symbol=CPixelVisibilitySystem_LevelInitPreEntity_14064A430 status=matched name=CPixelVisibilitySystem::LevelInitPreEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void CPixelVisibilitySystem_LevelInitPreEntity_14064A430()
{
    g_bVisEnabled_1422B7E86 = (*(s32*)(g_pVisCfg_141F116A8 + 0x6c) != 0);
    u16 hA = AllocVisNodeA_1406B7AE0(&g_visListA_1422B7E38, 0xffff);
    g_visListA_1422B7E38.m_pMem[hA].b = 0xffff;
    g_visListA_1422B7E38.m_pMem[hA].a = 0xffff;
    g_visListA_1422B7E38.m_pMem[hA].c = 0;
    g_visHeadA_1422B7E80 = hA;

    u16 hB = AllocVisNodeB_1406B7920(&g_visListB_1422B7DD8, 0xffff);
    g_visListB_1422B7DD8.m_pMem[hB].b = 0xffff;
    g_visListB_1422B7DD8.m_pMem[hB].a = 0xffff;
    g_visListB_1422B7DD8.m_pMem[hB].c = 0;
    g_visHeadB_1422B7E82 = hB;

    u16 hC = AllocVisNodeB_1406B7920(&g_visListB_1422B7DD8, 0xffff);
    g_visListB_1422B7DD8.m_pMem[hC].b = 0xffff;
    g_visListB_1422B7DD8.m_pMem[hC].a = 0xffff;
    g_visListB_1422B7DD8.m_pMem[hC].c = 0;
    g_visHeadC_1422B7E84 = hC;

    u8* pList = (u8*)g_pfnGetList_14C1DF318((void*)&CallbackKey_14026AA50, 8, 7);
    u32 idx = *(u32*)(pList + 0x10);
    *(void**)(*(u8**)(pList + 8) + idx) = (void*)&CallbackTarget_140649D20;
    g_pfnFinish_14C1DF328(8);
}
