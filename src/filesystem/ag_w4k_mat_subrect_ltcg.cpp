// @decomp-ltcg
// Source Engine materialsystem: CMaterialSubRect variable lookup helpers.
#include "tier0/platform.h"

static volatile u64 g_subRectSink_k4;

static DECOMP_NOINLINE s16 __fastcall sub_1403ddab0(void* vars, const char* name, void* found, u32 flags, u32 extra, void* out, void* /*unused7*/)
{
    g_subRectSink_k4 = reinterpret_cast<u64>(vars) + reinterpret_cast<u64>(name) + reinterpret_cast<u64>(found) + static_cast<u64>(flags) + static_cast<u64>(extra) + reinterpret_cast<u64>(out);
    return static_cast<s16>(g_subRectSink_k4);
}

static DECOMP_NOINLINE s16 __fastcall sub_1403dda00(void* vars, const char* name, s32 type, s32 flags, void* /*unused*/)
{
    g_subRectSink_k4 = reinterpret_cast<u64>(vars) + reinterpret_cast<u64>(name) + static_cast<u64>(type) + static_cast<u64>(flags);
    return static_cast<s16>(g_subRectSink_k4);
}

// @decomp va=0x1403b63e0 symbol=CMaterialSubRect_vfunc_99 status=cleaned name=CMaterialSubRect::vfunc_99 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s16 CMaterialSubRect_vfunc_99(u8* self, const char* name, s32 type, s32 flags)
{
    u8* base = *reinterpret_cast<u8**>(self + 0x08);
    s16 idx = reinterpret_cast<s16(__fastcall*)(void*, const char*, s32, s32)>(
        (*reinterpret_cast<void***>(base))[0x318 / 8])(base, name, type, flags | 1);
    if (idx != -1)
        return idx;
    idx = sub_1403dda00(self + 0x40, name, type, flags, nullptr);
    if (idx != -1)
        idx += 0x3e8;
    return idx;
}

// @decomp va=0x1403b6450 symbol=CMaterialSubRect_vfunc_100 status=cleaned name=CMaterialSubRect::vfunc_100 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s16 CMaterialSubRect_vfunc_100(u8* self, const char* name, void* found, u32 flags, u32 extra, void* out)
{
    u8* base = *reinterpret_cast<u8**>(self + 8);
    typedef s16 (__fastcall* FindVarFn)(u8*, const char*, void*, u32, u32, void*);
    s16 res = reinterpret_cast<FindVarFn>((*reinterpret_cast<void***>(base))[0x320 / 8])(base, name, found, flags, extra | 1u, out);
    if (res == -1)
    {
        res = sub_1403ddab0(self + 0x40, name, found, flags, extra, out, nullptr);
        if (res != -1)
            res += 0x3e8;
    }
    return res;
}

extern "C" __declspec(dllexport) s16 __keep_ag_w4k_sr(void* v, const char* n, s32 t, s32 f, void* u, void* found, u32 flags, u32 extra, void* out)
{
    return sub_1403dda00(v, n, t, f, u) + sub_1403ddab0(v, n, found, flags, extra, out, u);
}
