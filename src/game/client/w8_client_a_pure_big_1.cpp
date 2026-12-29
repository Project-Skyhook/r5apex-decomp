#include "tier0/platform.h"
#include <emmintrin.h>
#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entity pure-leaf and vcall-only math/layout helpers
// ---------------------------------------------------------------------------

struct Vec3PB1
{
    float x, y, z;
};

struct Vec2PB1
{
    float x, y;
};

struct Mat4x4PB1
{
    float m[4][4];
};

struct Mat3x4PB1
{
    float m[3][4];
};

struct IMatPB1;
struct IMatVtblPB1
{
    u8    pad_00[0x328];
    u16   (*FindVar)(IMatPB1* pThis, const char* pszName, s32 nType, u8* pFlag); // +0x328
    u8    pad_330[0x40];
    void  (*GetVec2)(IMatPB1* pThis, u16 h, Vec2PB1* pOut);                      // +0x370
    u8    pad_378[0x78];
    void  (*SetMat)(IMatPB1* pThis, u16 h, const Mat4x4PB1* pMat);               // +0x3f0
};
struct IMatPB1
{
    IMatVtblPB1* vtbl;
};

struct VarHolder5D1PB1
{
    u8       pad_00[0x1c8];
    IMatPB1* m_pMat; // +0x1c8
};

struct Handles5D1PB1
{
    u16 h00, h02, h04, h06, h08, h0a, h0c, h0e, h10, h12, h14, h16;
};

struct TexAtlasProxyPB1
{
    u8       pad_00[0x08];
    IMatPB1* m_pMat;   // +0x08
    u16      m_hOut;   // +0x10
    u8       pad_12[0x0e];
    u16      m_hSize;  // +0x20
    u16      m_hPos;   // +0x22
    u16      m_hScale; // +0x24
};

struct BoneDef743PB1
{
    u8      pad_00[0x08];
    Vec3PB1 m_pos;    // +0x08
    u8      pad_14[0x04];
    void*   m_pPtr;   // +0x18
    u8      pad_20[0x04];
    s32     m_parent; // +0x24
};

struct BoneSet743PB1
{
    s32           m_nCount;          // +0x00
    u8            m_bNoParentOffset; // +0x04
    u8            pad_05[0x03];
    BoneDef743PB1 m_bones[32];       // +0x08
    s32           m_map[34];         // +0x508
    Mat3x4PB1     m_mats[32];        // +0x590
};

struct BoneOut743PB1
{
    u8         pad_00[0x18];
    Mat3x4PB1* m_pMats; // +0x18
};

struct RopeArr6C2PB1
{
    Vec3PB1* m_pPts; // +0x00
};

struct HeapElem714PB1
{
    Vec3PB1 m_pos;
    s32     f0c, f10, f14, f18, f1c, f20, f24, f28, f2c;
};

struct HeapRef714PB1
{
    Vec3PB1 m_origin; // +0x00
    Vec3PB1 m_dir;    // +0x0c
};

extern "C"
{
    extern u8 g_Flag5D1_0, g_Flag5D1_1, g_Flag5D1_2, g_Flag5D1_3;
    extern u8 g_Flag5D1_4, g_Flag5D1_5, g_Flag5D1_6, g_Flag5D1_7;
    extern u8 g_Flag5D1_8, g_Flag5D1_9, g_Flag5D1_A, g_Flag5D1_B;
    extern const char g_sz5D1_0[], g_sz5D1_1[], g_sz5D1_2[], g_sz5D1_3[];
    extern const char g_sz5D1_4[], g_sz5D1_5[], g_sz5D1_6[], g_sz5D1_7[];
    extern const char g_sz5D1_8[], g_sz5D1_9[], g_sz5D1_A[], g_sz5D1_B[];
}

extern "C" {

// @decomp va=0x1405d17b0 symbol=LookupMatVars_5D17B0 status=cleaned name=sub_1405d17b0 subsys=client_entities
void LookupMatVars_5D17B0(VarHolder5D1PB1* pThis, Handles5D1PB1* __restrict pOut)
{
    pOut->h00 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$basetexture", 8, &g_Flag5D1_0);
    pOut->h02 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$inputCurrent", 8, &g_Flag5D1_1);
    pOut->h04 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$inputPrecompute", 8, &g_Flag5D1_2);
    pOut->h06 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$filtersize", 0, &g_Flag5D1_3);
    pOut->h08 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$blendfactor", 1, &g_Flag5D1_4);
    pOut->h0a = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$output", 8, &g_Flag5D1_5);
    pOut->h12 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$outputScaleOffset", 4, &g_Flag5D1_6);
    pOut->h0c = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$outputSlice", 0, &g_Flag5D1_7);
    pOut->h0e = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$outputisarray", 0, &g_Flag5D1_8);
    pOut->h14 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$maxBlendStep", 1, &g_Flag5D1_9);
    pOut->h10 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$outputisatlas", 0, &g_Flag5D1_A);
    pOut->h16 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$useEsm", 0, &g_Flag5D1_B);
}

#pragma float_control(pop)

#pragma float_control(pop)

} // extern "C"