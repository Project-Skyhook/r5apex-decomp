// @decomp-ltcg
// @decomp-flags /fp:precise
// Source Engine particles: C_ScriptDamageInfo::SetDeathPackage validator.
#include "tier0/platform.h"
#include <string.h>

namespace AgW4nPartDeathPkg
{
struct SQObject
{
    u32 type;
    u32 pad_04;
    union
    {
        u64 u64Val;
        s32 intVal;
        f32 floatVal;
        char* strVal;
    };
};

struct ScriptDamageInfo
{
    u8* writePtr;       // +0x00
    u8* readPtr;        // +0x08
};

extern "C"
{
    extern u8 g_DamageInfoTag_142348D70;
    void Error_1408DDB70(const char* fmt, ...);
    s32 V_snprintf_14047CBE0(char* dst, s32 cap, const char* fmt, ...);
    char* V_strncat_1411C1A80(char* dst, const char* src, size_t n);
}

static DECOMP_NOINLINE s32 V_stricmp_140466D30(const char* a, const char* b)
{
    for (;;)
    {
        unsigned char c1 = static_cast<unsigned char>(*a++);
        unsigned char c2 = static_cast<unsigned char>(*b++);
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
            continue;
        }
        if (c2 == 0)
            return static_cast<s32>(c1) - static_cast<s32>(c2);
        unsigned int l1 = (c1 - 'A' <= 25u) ? (c1 + 32u) : c1;
        unsigned int l2 = (c2 - 'A' <= 25u) ? (c2 + 32u) : c2;
        if (l1 != l2)
            return static_cast<s32>(l1 - l2);
    }
}

extern "C" __declspec(dllexport) s32 _ltcg_keep_stricmp_w4n(const char* a, const char* b)
{
    return V_stricmp_140466D30(a, b);
}

static DECOMP_NOINLINE void* SQ_GetInstanceUP_141056980(void* /*unused*/, SQObject* obj, void* typeTag)
{
    if (!obj)
        return nullptr;
    if (!(obj->type & 0x408000))
        return nullptr;
    u64 inst = obj->u64Val;
    u64 userPtr = *reinterpret_cast<u64*>(inst + 0x50);
    if (!userPtr)
        return nullptr;
    if (!typeTag)
        return reinterpret_cast<void*>(userPtr);
    u64 cls = *reinterpret_cast<u64*>(inst + 0x48);
    u64 tag = *reinterpret_cast<u64*>(cls + 0xa8);
    u64 t = reinterpret_cast<u64>(typeTag);
    if (tag == t)
        return reinterpret_cast<void*>(userPtr);
    if ((tag & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u64 cur = *reinterpret_cast<u64*>(tag + 0x18); cur; cur = *reinterpret_cast<u64*>(cur + 0x18))
    {
        if (cur == t)
            return reinterpret_cast<void*>(userPtr);
    }
    return nullptr;
}

extern "C" __declspec(dllexport) void* _ltcg_keep_sq_getinstanceup_w4n_dp(void* a, SQObject* b, void* c)
{
    return SQ_GetInstanceUP_141056980(a, b, c);
}

static FORCEINLINE ScriptDamageInfo* GetDamageInfo(SQObject* obj)
{
    if (!obj)
        return nullptr;
    return static_cast<ScriptDamageInfo*>(SQ_GetInstanceUP_141056980(nullptr, obj, &g_DamageInfoTag_142348D70));
}

static const char* const kDeathTypes[6] = {
    "instant",
    "long",
    "knockback",
    "grapple",
    "bleedout",
    "downedKill",
};

static FORCEINLINE void AppendCapped(char* dst, const char* src, size_t maxBuf)
{
    size_t dstLen = strlen(dst);
    size_t srcLen = strlen(src);
    if (dstLen + srcLen >= maxBuf)
        srcLen = maxBuf - 1 - dstLen;
    if (srcLen)
    {
        V_strncat_1411C1A80(dst, src, srcLen)[maxBuf - 1] = '\0';
    }
}
} // namespace AgW4nPartDeathPkg

using namespace AgW4nPartDeathPkg;

// @decomp va=0x140bb3920 size=367 status=cleaned symbol=ScriptDamageInfo_SetDeathType_140BB3920 name=C_ScriptDamageInfo::SetDeathPackage subsys=particles
extern "C" DECOMP_NOINLINE void ScriptDamageInfo_SetDeathType_140BB3920(SQObject* obj, const char* value)
{
    ScriptDamageInfo* di = GetDamageInfo(obj);
    if (di)
    {
        for (u64 i = 0; i < 6; ++i)
        {
            if (V_stricmp_140466D30(value, kDeathTypes[i]) == 0)
            {
                *reinterpret_cast<u32*>(di->readPtr + 0x64) = static_cast<u32>(i);
                return;
            }
        }
        char msg[1024];
        V_snprintf_14047CBE0(msg, sizeof(msg),
            "CodeCallback_SelectDeathType() returned an invalid value: %s. Valid values: ", value);
        for (u64 i = 0; i < 6; ++i)
        {
            char entry[32];
            const char* fmt = (i != 5) ? "\"%s\", " : "\"%s\".\n";
            V_snprintf_14047CBE0(entry, sizeof(entry), fmt, kDeathTypes[i]);
            AppendCapped(msg, entry, sizeof(msg));
        }
        Error_1408DDB70(msg);
        return;
    }
    Error_1408DDB70("first parameter is not a ScriptDamageInfo object");
}
