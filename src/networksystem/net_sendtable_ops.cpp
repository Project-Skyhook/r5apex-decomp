// Source Engine networksystem: Base_CmdKeyValues formatting and network broadcast/debug volume command helpers.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>

#pragma function(memset)

// ============================================================================
// Network SendTable & ConCmd Ops (subsys=network)
// ============================================================================

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

// ============================================================================
// Verified Exact Matches (Preserved)
// ============================================================================

class IKeyValuesSystemNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual const char* GetStringForSymbol20(int32 sym) = 0; // +0x20
};

class IBaseCmdKVNet
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0;
    virtual const char* GetName48() = 0; // +0x48

    uint8  m_pad08[0x10];
    uint8* m_pKeyValues; // +0x18
};

extern "C" uint8 g_KeyValuesSysRaw[16];
extern "C" char  g_szCmdKvFmtBuf[0x1000];
extern "C" int32 Net_Snprintf(char* dst, int32 maxLen, const char* fmt, ...);

// 1. 0x140353700 Base_CmdKeyValues_ToString (123B)
// @decomp va=0x140353700 symbol=Base_CmdKeyValues_ToString status=cleaned name=Base_CmdKeyValues::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* Base_CmdKeyValues_ToString(IBaseCmdKVNet* self)
{
    const char* kvName;
    if (self->m_pKeyValues)
    {
        int32 sym = ((uint32)*(uint16*)(self->m_pKeyValues + 0x2A) << 8) | self->m_pKeyValues[3];
        kvName = reinterpret_cast<IKeyValuesSystemNet*>(g_KeyValuesSysRaw)->GetStringForSymbol20(sym);
    }
    else
    {
        kvName = "<<null>>";
    }
    const char* msgName = self->GetName48();
    Net_Snprintf(g_szCmdKvFmtBuf, 0x1000, "%s: %s", msgName, kvName);
    return g_szCmdKvFmtBuf;
}

// 2. 0x1402f0f50 Net_BroadcastFloat6AndCall (124B)
struct NetFloat6Src { float a, b, c; float pad0c; float d, e, f; };
extern "C" void Net_ProcessFloat6Vec(void* a, void* b, const __m128* v, void* d, void* e);

// @decomp va=0x1402f0f50 symbol=Net_BroadcastFloat6AndCall status=cleaned name=Net_BroadcastFloat6AndCall subsys=network
extern "C" DECOMP_NOINLINE void Net_BroadcastFloat6AndCall(void* a, void* b, const NetFloat6Src* src, void* d, void* e)
{
    __m128 v[6];
    v[0] = _mm_set1_ps(src->a);
    v[1] = _mm_set1_ps(src->b);
    v[2] = _mm_set1_ps(src->c);
    v[3] = _mm_set1_ps(src->d);
    v[4] = _mm_set1_ps(src->e);
    v[5] = _mm_set1_ps(src->f);
    Net_ProcessFloat6Vec(a, b, v, d, e);
}

// ============================================================================
// ACTIVE DRAFT BATCH — ConCmd 517B pair + 5 Network Giants (2,678B + 1,034B)
// ============================================================================

struct CCommand12St
{
    uint32      u00;
    int32       nArgc04;
    uint8       pad08[0x410];
    const char* argv[12];
};
struct Vec3St { float x, y, z; };
struct BoundsSt { Vec3St minV; Vec3St maxV; };
struct MatArrItem24St { uint64 a, b, c; };
static_assert(sizeof(MatArrItem24St) == 0x18, "MatArrItem24St");
extern "C" int32  NetSt_Atoi11ADD80(const char* s);
extern "C" double NetSt_Atof11B2F0C(const char* s);
extern "C" void   NetSt_BuildBox2B6AC0(void* outBuf, const Vec3St* minV, const Vec3St* maxV);
extern "C" void   NetSt_SubmitA2B64C0(MatArrItem24St* a, MatArrItem24St* b, void* box, float s1, float s2);
extern "C" void   NetSt_SubmitB2B65B0(MatArrItem24St* a, MatArrItem24St* b, void* box, float s1, float s2);
static MatArrItem24St g_NetStArrA[13];
static MatArrItem24St g_NetStArrB[10];
static MatArrItem24St g_NetStArrC[8];

static DECOMP_FORCEINLINE const char* CmdArgOrEmpty(CCommand12St* args, int32 idx)
{
    const char* s = "";
    if (args->nArgc04 > idx)
        s = args->argv[idx - 1];
    return s;
}

// 3. 0x1402b8da0 (517B)
// @decomp va=0x1402b8da0 symbol=NetCmd_AddDebugVolumeA status=cleaned name=NetCmd_AddDebugVolumeA subsys=network
extern "C" DECOMP_NOINLINE void NetCmd_AddDebugVolumeA(CCommand12St* args)
{
    if (args->nArgc04 < 9)
        return;
    int32 idxA = NetSt_Atoi11ADD80(args->argv[0]);
    int32 idxB = NetSt_Atoi11ADD80(CmdArgOrEmpty(args, 2));
    if (idxA >= 13 || idxB >= 10)
        return;
    BoundsSt b;
    b.minV.x = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 3));
    b.minV.y = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 4));
    b.minV.z = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 5));
    b.maxV.x = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 6));
    b.maxV.y = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 7));
    b.maxV.z = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 8));
    float s1 = 1.0f, s2 = 1.0f;
    int32 argc = args->nArgc04;
    if (argc >= 10)
    {
        s1 = (float)NetSt_Atof11B2F0C(args->argv[8]);
        argc = args->nArgc04;
    }
    if (argc >= 11)
        s2 = (float)NetSt_Atof11B2F0C(args->argv[9]);
    uint8 box[0x400];
    NetSt_BuildBox2B6AC0(box, &b.minV, &b.maxV);
    NetSt_SubmitA2B64C0(&g_NetStArrA[idxA], &g_NetStArrB[idxB], box, s1, s2);
}

// 4. 0x1402b8fb0 (517B)
// @decomp va=0x1402b8fb0 symbol=NetCmd_AddDebugVolumeB status=cleaned name=NetCmd_AddDebugVolumeB subsys=network
extern "C" DECOMP_NOINLINE void NetCmd_AddDebugVolumeB(CCommand12St* args)
{
    if (args->nArgc04 < 9)
        return;
    int32 idxA = NetSt_Atoi11ADD80(args->argv[0]);
    int32 idxB = NetSt_Atoi11ADD80(CmdArgOrEmpty(args, 2));
    if (idxA >= 13 || idxB >= 8)
        return;
    BoundsSt b;
    b.minV.x = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 3));
    b.minV.y = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 4));
    b.minV.z = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 5));
    b.maxV.x = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 6));
    b.maxV.y = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 7));
    b.maxV.z = (float)NetSt_Atof11B2F0C(CmdArgOrEmpty(args, 8));
    float s1 = 1.0f, s2 = 1.0f;
    int32 argc = args->nArgc04;
    if (argc >= 10)
    {
        s1 = (float)NetSt_Atof11B2F0C(args->argv[8]);
        argc = args->nArgc04;
    }
    if (argc >= 11)
        s2 = (float)NetSt_Atof11B2F0C(args->argv[9]);
    uint8 box[0x400];
    NetSt_BuildBox2B6AC0(box, &b.minV, &b.maxV);
    NetSt_SubmitB2B65B0(&g_NetStArrA[idxA], &g_NetStArrC[idxB], box, s1, s2);
}
