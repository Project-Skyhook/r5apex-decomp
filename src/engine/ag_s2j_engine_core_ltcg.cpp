// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
// Source Engine: Engine core KeyValues variable lookup, radial falloff weight, and MD5 update helpers (LTCG, /fp:precise).

#include "tier0/platform.h"
#include <math.h>
#include <xmmintrin.h>

extern "C"
{
    struct KeyValues;
    extern u8* __fastcall KV_FindGlobalVar(const char* name);                               // 0x140276500
    extern KeyValues* __fastcall KV_FindKey(KeyValues* kv, const char* name, bool create);  // 0x1404744e0
    extern const char* __fastcall KV_GetString(KeyValues* kv, const char* key, const char* defVal);

    struct HashCtx
    {
        u8 pad00[0x10];
        u32 m_nBitsLo;          // +0x10
        u32 m_nBitsHi;          // +0x14
        u8 m_buf[0x40];         // +0x18
    };
    extern void* __cdecl memcpy(void* dst, const void* src, size_t n);                      // 0x14119e100
    extern void __fastcall Hash_Transform(HashCtx* ctx, const u8* buf);                     // 0x14046e150
}

// @decomp va=0x140278190 symbol=KV_FindVarValue status=cleaned name=sub_140278190 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* KV_FindVarValue(KeyValues* primary, KeyValues* fallback, const char* varName, bool useGlobal)
{
    if (useGlobal)
    {
        u8* g = KV_FindGlobalVar(varName);
        if (g)
            return (const char*)(g + 0x80);
    }
    KeyValues* found = KV_FindKey(primary, "vars", false);
    if (found)
        found = KV_FindKey(found, varName, false);
    if (!found && fallback)
    {
        found = KV_FindKey(fallback, "vars", false);
        if (found)
            found = KV_FindKey(found, varName, false);
    }
    if (!found)
        return nullptr;
    return KV_GetString(found, nullptr, "");
}

// @decomp va=0x1402b3f50 symbol=CalcFalloffWeight status=cleaned name=sub_1402b3f50 subsys=engine_core
extern "C" DECOMP_NOINLINE f32 CalcFalloffWeight(const f32* pos, f32 scale)
{
    f32 dx = pos[0] - 10.0f;
    f32 dy = pos[1];
    f32 radius = scale * 40.000003814697266f;
    f32 dist = sqrtf(dy * dy + dx * dx);
    if (dist > radius)
        return 0.0f;
    f32 t = 1.0f - (radius - dist) / (radius * 0.6000000238418579f);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}

// @decomp va=0x14046e940 symbol=Hash_Update status=cleaned name=sub_14046e940 subsys=engine_core
extern "C" DECOMP_NOINLINE void Hash_Update(HashCtx* ctx, const u8* data, u32 len)
{
    u32 t = ctx->m_nBitsLo;
    ctx->m_nBitsLo = t + (len << 3);
    if (ctx->m_nBitsLo < t)
        ++ctx->m_nBitsHi;
    ctx->m_nBitsHi += (len >> 29);
    u32 idx = (t >> 3) & 0x3f;
    if (idx)
    {
        u8* p = (u8*)ctx + idx + 0x18;
        u32 partLen = 0x40 - idx;
        if (len < partLen)
        {
            memcpy(p, data, len);
            return;
        }
        memcpy(p, data, partLen);
        Hash_Transform(ctx, ctx->m_buf);
        data += partLen;
        len -= partLen;
    }
    while (len >= 0x40)
    {
        memcpy(ctx->m_buf, data, 0x40);
        Hash_Transform(ctx, ctx->m_buf);
        data += 0x40;
        len -= 0x40;
    }
    memcpy(ctx->m_buf, data, len);
}
