// @decomp-flags /fp:precise
// Server world plane check, name table lookup, asset precache loops, and typed KeyValue reader.

#include "tier0/platform.h"
#include <string.h>

namespace AgW6BWorldHelpers
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct KeyValOut
{
    u64 val;
    u32 pad08;
    u16 pad0c;
    u16 type;
};

extern "C"
{
    extern void* g_pParticleSysA_14D4EC398;
    extern void* g_pParticleSysB_14D4EC378;
    extern u8 g_FieldDefs_165C41D60[];
    extern const char* g_Names_169514B30[];
    extern s32 g_nNames_14D4EB698;

    bool Call318F80_140318F80(const Vector* a, float b, const Vector* c, const Vector* d, float e, float f);
    s32 PrecacheModel_140CFDCC0(const char* name);
    float KvGetFloat_140474A20(void* kv, s32 a, float def);
    s32 KvGetInt_1404748F0(void* kv, s32 a, s32 def);
    const char* KvGetStr_140474AE0(void* kv, s32 a, const char* def);
}

// @decomp va=0x140de4ab0 symbol=PlaneCheckAndCall_140DE4AB0 status=cleaned name=sub_140de4ab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PlaneCheckAndCall_140DE4AB0(const Vector* pt, float dist, const Vector* orig, const Vector* normal, float tol, float e, float f)
{
    float d = (pt->y - orig->y) * normal->y + (pt->x - orig->x) * normal->x + (pt->z - orig->z) * normal->z - dist;
    if (d > tol)
        return false;
    return Call318F80_140318F80(pt, dist, orig, normal, f, e);
}

// @decomp va=0x140c32920 symbol=FindNameIndex_140C32920 status=cleaned name=sub_140c32920 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 FindNameIndex_140C32920(const char* name)
{
    for (s32 i = 0; i < g_nNames_14D4EB698; ++i)
    {
        const char* cur = g_Names_169514B30[i];
        if (strcmp(cur ? cur : "", name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140c79c60 symbol=PrecacheType7Fields_140C79C60 status=cleaned name=sub_140c79c60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheType7Fields_140C79C60(u8* base, const u16* desc)
{
    for (u64 i = 0; i < desc[2]; ++i)
    {
        u8* entry = base + (desc[1] + 0x255 + i) * 16;
        if (*reinterpret_cast<u16*>(entry + 2) == 0)
            continue;
        u8* def = g_FieldDefs_165C41D60 + static_cast<u64>(*reinterpret_cast<u16*>(entry)) * 32;
        if (def[0x10] != 7)
            continue;
        u16 off = *reinterpret_cast<u16*>(entry + 4);
        if (off != 0)
            PrecacheModel_140CFDCC0(reinterpret_cast<const char*>(base + 0x6f8 + off));
    }
}

// @decomp va=0x140c79d00 symbol=PrecacheType5Fields_140C79D00 status=cleaned name=sub_140c79d00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheType5Fields_140C79D00(u8* base, const u16* desc)
{
    for (u32 i = 0; i < desc[2]; ++i)
    {
        u32 slot = desc[1] + i;
        u8* entry = base + (static_cast<u64>(slot) + 0x255) * 16;
        if (*reinterpret_cast<u16*>(entry + 2) == 0)
            continue;
        u8* def = g_FieldDefs_165C41D60 + static_cast<u64>(*reinterpret_cast<u16*>(entry)) * 32;
        if (def[0x10] != 5)
            continue;
        const char* str = reinterpret_cast<const char*>(base + 0x6f8 + *reinterpret_cast<u16*>(entry + 4));
        if (str[0] == '\0')
            continue;
        u8 flags = def[0x11];
        if (flags & 4)
        {
            void* sys = g_pParticleSysA_14D4EC398;
            reinterpret_cast<void (*)(void*, u8, const char*, s32, void*)>((*reinterpret_cast<void***>(sys))[0x40 / 8])(sys, 1, str, -1, nullptr);
        }
        else if (flags & 8)
        {
            void* sys = g_pParticleSysB_14D4EC378;
            reinterpret_cast<void (*)(void*, u8, const char*, s32, void*)>((*reinterpret_cast<void***>(sys))[0x40 / 8])(sys, 1, str, -1, nullptr);
        }
        else if (flags & 0x10)
        {
            PrecacheModel_140CFDCC0(str);
        }
    }
}

// @decomp va=0x140c47290 symbol=Kv_ReadTypedValue_140C47290 status=cleaned name=sub_140c47290 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Kv_ReadTypedValue_140C47290(u8* kv, KeyValOut* out)
{
    if (!kv)
        return;
    switch (static_cast<s8>(kv[0x28]))
    {
    case 1:
    {
        const char* s = KvGetStr_140474AE0(kv, 0, "");
        out->type = 0x22;
        out->val = reinterpret_cast<u64>(s);
        break;
    }
    case 2:
    {
        s32 v = KvGetInt_1404748F0(kv, 0, 0);
        out->type = 5;
        *reinterpret_cast<s32*>(&out->val) = v;
        break;
    }
    case 3:
        *reinterpret_cast<float*>(&out->val) = KvGetFloat_140474A20(kv, 0, 0.0f);
        out->type = 1;
        break;
    }
}

} // namespace AgW6BWorldHelpers
