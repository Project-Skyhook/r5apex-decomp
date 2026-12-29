// Source Engine: Network server client queries, fast list removal,
// triangle vertex extraction, SIMD cross product, and key dispatch.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <emmintrin.h>

extern "C" {
    u32 strtoul_11ade6c(const char* s, char** end, s32 radix);        // 0x1411ade6c
    void* EngineCmd_Strncpy(char* dst, const char* src, s64 maxLen);  // 0x1411bd6d0
    void Net_DispatchKey(void* arg);                                  // 0x1402be6f0
}

extern u8 g_NetClients[];             // 0x16073b200
extern u8 g_NetClientsBase[];         // 0x16073ae00
extern const char g_ServerMapName[];  // 0x14b37b780
extern const char g_NetEmptyStr[];    // 0x141324120

struct NetVec40
{
    u8 bytes[0x28];
};

struct NetVec40List
{
    NetVec40* items; // +0x00
    u8 pad08[0x10];
    s32 count;       // +0x18
};

struct NetTriEdge
{
    u8 pad00[0x30];
    u16 v0;   // +0x30
    u16 v1;   // +0x32
    u16 flag; // +0x34
    u8 pad36[0x0a];
};

// @decomp va=0x140340b20 symbol=Net_ParseHexExt status=cleaned name=sub_140340b20 subsys=network
extern "C" DECOMP_NOINLINE u32 Net_ParseHexExt(const char* path)
{
    const char* ext = nullptr;
    const char* p = path;
    while (*p)
    {
        if (*p == '.')
            ext = p;
        else if (*p == '\\' || *p == '/')
            ext = nullptr;
        ++p;
    }
    const char* start = ext ? ext : p;
    return strtoul_11ade6c(start + 1, nullptr, 16);
}

// @decomp va=0x140314bd0 symbol=CVEngineServer_GetMapName status=cleaned name=CVEngineServer::vfunc_40 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_GetMapName(void* self, char* dst, s32 maxLen)
{
    (void)self;
    if (!dst)
        return;
    s64 n = maxLen;
    EngineCmd_Strncpy(dst, g_ServerMapName, n);
    if (n > 0)
        dst[n - 1] = 0;
}

// @decomp va=0x140315cc0 symbol=CVEngineServer_GetClientName status=cleaned name=CVEngineServer::vfunc_183 subsys=network
extern "C" DECOMP_NOINLINE const char* CVEngineServer_GetClientName(void* self, s32 idx)
{
    (void)self;
    u8* cl = g_NetClients + (s64)idx * 0x4a4c0;
    if (cl && *(s32*)(cl + 0x3b0) >= 2)
        return (const char*)(cl + 0x1861c);
    return g_NetEmptyStr;
}

// @decomp va=0x140316a40 symbol=NetVec40List_FastRemove status=cleaned name=sub_140316a40 subsys=network
extern "C" DECOMP_NOINLINE void NetVec40List_FastRemove(NetVec40List* self, s32 idx)
{
    s32 n = self->count;
    if (n <= 0)
        return;
    if (idx != n - 1)
        self->items[idx] = self->items[n - 1];
    self->count--;
}

// @decomp va=0x140314980 symbol=CVEngineServer_SetClientWord status=cleaned name=CVEngineServer::vfunc_34 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_SetClientWord(void* self, s16 idx, u16 val)
{
    (void)self;
    u16* pVal;
    s32* pCnt;
    if ((u16)(idx - 1) >= 0x80)
    {
        pCnt = (s32*)0x4a4a8;
        pVal = (u16*)0x4a420;
    }
    else
    {
        s64 off = (s64)(idx - 1) * 0x4a4c0;
        pVal = (u16*)(g_NetClientsBase + 0x4a820 + off);
        pCnt = (s32*)(g_NetClientsBase + 0x4a8a8 + off);
    }
    if (*pVal != val)
    {
        (*pCnt)++;
        *pVal = val;
    }
}

// @decomp va=0x1402ef150 symbol=Net_ExtractTriVerts status=cleaned name=sub_1402ef150 subsys=network
extern "C" DECOMP_NOINLINE void Net_ExtractTriVerts(const u8* base, const NetTriEdge* edge, u32* out)
{
    const NetTriEdge* e0 = (const NetTriEdge*)(base + (u64)edge->v0 * 0x40);
    const NetTriEdge* e1 = (const NetTriEdge*)(base + (u64)edge->v1 * 0x40);
    if (e0->flag == 1)
    {
        out[0] = edge->v0;
        out[1] = e1->v0;
        out[2] = e1->v1;
    }
    else
    {
        out[0] = e0->v0;
        out[1] = e0->v1;
        out[2] = edge->v1;
    }
}

// @decomp va=0x14030ca50 symbol=NetMsg_Reset28 status=cleaned name=sub_14030ca50 subsys=network
extern "C" DECOMP_NOINLINE u8* NetMsg_Reset28(u8* self)
{
    *(u64*)(self + 0x08) = 0;
    *(u64*)(self + 0x10) = 0;
    *(u16*)(self + 0x18) = 0;
    self[0x1b] = 0;
    *(u32*)(self + 0x04) = 2;
    return self;
}

// @decomp va=0x1402dac70 symbol=Net_CrossVec4 status=cleaned name=sub_1402dac70 subsys=network
extern "C" DECOMP_NOINLINE __m128 Net_CrossVec4(const __m128* a, const __m128* b)
{
    __m128 ayzx = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(*a), 0x09));
    __m128 azxy = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(*a), 0x12));
    __m128 byzx = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(*b), 0x09));
    __m128 bzxy = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(*b), 0x12));
    return _mm_sub_ps(_mm_mul_ps(bzxy, ayzx), _mm_mul_ps(byzx, azxy));
}

// @decomp va=0x1402be900 symbol=Net_DispatchEntry2be900 status=cleaned name=sub_1402be900 subsys=network
extern "C" DECOMP_NOINLINE void Net_DispatchEntry2be900(const u8* self)
{
    struct Msg { const char* name; const char* def; s32 a; s32 b; u8 c; u8 d; u8 pad[6]; };
    Msg m;
    m.def = g_NetEmptyStr;
    m.a = 0;
    m.b = 1;
    m.c = 0;
    s64 off = *(const s64*)(self + 8);
    m.name = off ? (const char*)(self + 0x10 + off) : g_NetEmptyStr;
    m.d = 1;
    if (m.name)
        Net_DispatchKey(&m);
}
