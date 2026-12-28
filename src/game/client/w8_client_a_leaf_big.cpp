#include "tier0/platform.h"
#include <emmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entity math, interpolation, reflection, and init helpers
// ---------------------------------------------------------------------------

struct Vec3LBW8
{
    float x, y, z;
};

struct GlobalVarsLBW8
{
    u8    pad_00[0x68];
    float curtime; // +0x68
};

struct CPlayerLBW8
{
    u8       pad_00[0xb8];
    Vec3LBW8 m_vecVelocity;     // +0x0b8
    u8       pad_0c4[0x2d8];
    Vec3LBW8 m_vecBaseOrigin;   // +0x39c
    Vec3LBW8 m_angBaseAngles;   // +0x3a8
    u8       pad_3b4[0x18a4];
    float    m_mat[3][4];       // +0x1c58..+0x1c87
};

struct CReflPlaneVtblLBW8
{
    u8  pad_00[0x18];
    s32 (*GetWidth)(void* pThis);  // +0x18
    s32 (*GetHeight)(void* pThis); // +0x20
};

struct CReflPlaneObjLBW8
{
    CReflPlaneVtblLBW8* vtbl;
};

struct CReflStateLBW8
{
    __m128   rows[4];     // +0x000..+0x03f
    __m128   outRows[4];  // +0x040..+0x07f
    u8       pad_080[0x40];
    u8       m_DstC0[0x40]; // +0x0c0
    u8       pad_100[0xa0];
    u64      m_u1A0;      // +0x1a0
    s32      m_nWidth;    // +0x1a8
    s32      m_nHeight;   // +0x1ac
    Vec3LBW8 m_vecPos;    // +0x1b0
    u32      pad_1bc;
    u8       pad_1c0[0x10];
    u32      m_nFlags;    // +0x1d0
};

struct LerpObjLBW8
{
    u8       m_u00;       // +0x00
    u8       pad_01[0x03];
    float    m_flA[10];   // +0x04..+0x2b
    u32      m_u2C;       // +0x2c
    u8       m_u30;       // +0x30
    u8       m_bA[3];     // +0x31..+0x33
    u8       pad_34;
    u8       m_bB[3];     // +0x35..+0x37
    u8       pad_38[0x04];
    float    m_flB[7];    // +0x3c..+0x57
    Vec3LBW8 m_vec58;     // +0x58..+0x63
    u32      m_u64;       // +0x64
};

struct SortPlaneLBW8
{
    Vec3LBW8 origin; // +0x00
    Vec3LBW8 normal; // +0x0c
};

struct SortVertLBW8
{
    float v[12]; // 48 bytes
};

struct Slot644LBW8
{
    s32 m_nVal;
    u8  pad_04[0x3c];
};

struct Entry644ALBW8
{
    s32 m_nVal;
    u8  pad_04[0x34];
};

struct Entry644BLBW8
{
    s32 m_nVal;
    u8  pad_04[0x118];
};

extern "C"
{
    extern GlobalVarsLBW8* g_pGlobalsLBW8;
    extern s32             g_nInit644_1;
    extern s32             g_nInit644_2;
    extern s32             g_nInit644_3;
    extern s32             g_nInit644_4;
    extern s32             g_nInit644_5;
    extern s32             g_nInit644_6;
    extern Entry644ALBW8   g_Arr644A[32];
    extern Slot644LBW8     g_Slots644[512];
    extern Entry644BLBW8   g_Arr644B[64];

    void      Player_CalcBaseOrigin(CPlayerLBW8* pThis, Vec3LBW8* pOutPos, Vec3LBW8* pOutAng);
    void      Refl_Finalize(__m128* pOut80, __m128* pOut40, u8* pOutC0);
    Vec3LBW8* LerpVec_636450(Vec3LBW8* pOut, const Vec3LBW8* pA, const Vec3LBW8* pB, float t);
}

static __forceinline __m128 HouseholderRowLBW8(__m128 v, __m128 plane, __m128 twoPlane)
{
    __m128 d = _mm_mul_ps(v, plane);
    __m128 t = _mm_add_ps(_mm_shuffle_ps(d, d, 0xb1), d);
    __m128 dot = _mm_add_ps(_mm_shuffle_ps(t, t, 0x1b), t);
    return _mm_sub_ps(v, _mm_mul_ps(dot, twoPlane));
}

static __forceinline float PlaneDistLBW8(const SortVertLBW8* pVert, const SortPlaneLBW8* pPlane)
{
    return (pVert->v[0] - pPlane->origin.x) * pPlane->normal.x
         + (pVert->v[1] - pPlane->origin.y) * pPlane->normal.y
         + (pVert->v[2] - pPlane->origin.z) * pPlane->normal.z;
}

static __forceinline void SwapVertLBW8(SortVertLBW8* a, SortVertLBW8* b)
{
    SortVertLBW8 tmp = *b;
    *b = *a;
    *a = tmp;
}

extern "C" {

// @decomp va=0x140644b00 symbol=InitTables_644B00 status=cleaned name=sub_140644b00 subsys=client_entities
void InitTables_644B00()
{
    g_Arr644A[0].m_nVal = -1;
    g_nInit644_1 = 0;
    g_nInit644_2 = 0;
    g_nInit644_3 = 0;
    g_nInit644_4 = 0;
    g_nInit644_5 = 0;
    for (int i = 1; i < 32; ++i)
        g_Arr644A[i].m_nVal = -1;
    for (int i = 0; i < 512; ++i)
        g_Slots644[i].m_nVal = -1;
    g_nInit644_6 = 0;
    for (int i = 0; i < 64; ++i)
        g_Arr644B[i].m_nVal = -1;
}

} // extern "C"
