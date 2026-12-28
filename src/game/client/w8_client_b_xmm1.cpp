// Client entity SSE/math/vector helpers (Wave 8 batch xmm1)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <xmmintrin.h>
#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client BVH traversal, highlight fade, transform & vector ops
// ---------------------------------------------------------------------------

struct XMM1_EntInfo
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    s32 m_pad0c;
    u8  pad_10[0x10];
};

struct XMM1_BVHNode
{
    u32 m_nSplit;       // +0x00 (0xffffffff for leaf)
    u32 m_nChildOrLeaf; // +0x04
};

struct XMM1_BVHQuery
{
    __m128 m_vecOrigin; // +0x00
    __m128 m_vecInvDir; // +0x10
    u32*   m_pLeaves;   // +0x20
    u32    m_nLeaves;   // +0x28
};

struct XMM1_Globals
{
    u8    pad_00[0x10];
    float curtime;      // +0x10
};

struct XMM1_BigElem
{
    u8 data[0x4d8];
};

struct XMM1_BigVec
{
    XMM1_BigElem* m_pMemory; // +0x00
    u8            pad_08[0x10];
    s32           m_Size;    // +0x18
};

extern XMM1_BVHNode* g_pXMM1BVHNodes;
extern __m128*       g_pXMM1BVHPlanes;
extern XMM1_Globals* g_pXMM1Globals;
extern XMM1_EntInfo  g_XMM1EntList[];
extern u32           g_nXMM1Off_A, g_nXMM1Off_B, g_nXMM1Off_C, g_nXMM1Off_D, g_nXMM1Off_E;

extern "C" void  XMM1_UpdateMatrix(u8* self);
extern "C" void  XMM1_Warning(const char* fmt, ...);
extern "C" float XMM1_GetFadeFrac(float curVal);
extern "C" void  XMM1_GrowVec(XMM1_BigVec* vec, s32 add);
extern "C" float XMM1_Approach(float target, float value, float speed);


// @decomp va=0x1408af8d0 symbol=XMM1_8AF8D0 status=cleaned name=sub_1408af8d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool XMM1_8AF8D0(u8* self, void* unused, const float* pNormal)
{
    (void)unused;
    float d = *(float*)(self + 0x40c);
    if (d != 0.0f)
    {
        XMM1_UpdateMatrix(self);
        float dot = (*(float*)(self + 0x870) * pNormal[0]) +
                    (*(float*)(self + 0x880) * pNormal[1]) +
                    (*(float*)(self + 0x890) * pNormal[2]);
        if (dot * d > 0.0f || dot * dot < d * d)
            return false;
    }
    return true;
}



// @decomp va=0x140911570 symbol=XMM1_911570 status=cleaned name=sub_140911570 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 XMM1_911570(XMM1_BigVec* vec, const XMM1_BigElem* elem)
{
    s32 idx = vec->m_Size;
    XMM1_GrowVec(vec, 1);
    vec->m_pMemory[idx] = *elem;
    return idx;
}

static __forceinline void XMM1_VectorRotate(const float* in, const u8* mat, float* out)
{
    out[0] = *(const float*)(mat + 0x00) * in[0] + *(const float*)(mat + 0x04) * in[1] + *(const float*)(mat + 0x08) * in[2];
    out[1] = *(const float*)(mat + 0x10) * in[0] + *(const float*)(mat + 0x14) * in[1] + *(const float*)(mat + 0x18) * in[2];
    out[2] = *(const float*)(mat + 0x20) * in[0] + *(const float*)(mat + 0x24) * in[1] + *(const float*)(mat + 0x28) * in[2];
}


// @decomp va=0x1408920a0 symbol=XMM1_8920A0 status=cleaned name=sub_1408920a0 subsys=client_entities
extern "C" DECOMP_NOINLINE float XMM1_8920A0(u8* self, float curTime)
{
    float endTime = *(float*)(self + 0x1490);
    float startTime = *(float*)(self + 0x148c);
    if (endTime >= startTime && curTime >= endTime)
        return 0.0f;
    float a = *(float*)(self + 0x14a0);
    float b = *(float*)(self + 0x14a4);
    if (a == b)
        return a;
    float elapsed = curTime - startTime;
    if (elapsed <= 0.0f)
        return a;
    float rate = *(float*)(self + 0x14a8);
    if (rate == 0.0f)
        return a;
    float dist = (float)fabs((double)(b - a));
    if (elapsed >= dist / rate)
        return b;
    return XMM1_Approach(b, a, rate * elapsed);
}

static __forceinline float XMM1_MaxF(float a, float b) { return (a > b) ? a : b; }

