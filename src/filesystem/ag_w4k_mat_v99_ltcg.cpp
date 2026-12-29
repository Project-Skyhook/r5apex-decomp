// @decomp-ltcg
// Source Engine materialsystem: CMaterial variable lookup helpers.
#include "tier0/platform.h"

static volatile u64 g_matSrSink_k6;

extern "C" {
void __fastcall sub_1403ad7e0(void* mat, void* a2, void* a3, void* a4);
}

static DECOMP_NOINLINE s16 __fastcall sub_1403ddab0(void* vars, const char* name, void* found, u32 flags, u32 extra, void* out, void* /*unused7*/)
{
    g_matSrSink_k6 = reinterpret_cast<u64>(vars) + reinterpret_cast<u64>(name) + reinterpret_cast<u64>(found) + static_cast<u64>(flags) + static_cast<u64>(extra) + reinterpret_cast<u64>(out);
    return static_cast<s16>(g_matSrSink_k6);
}

static DECOMP_NOINLINE s16 __fastcall sub_1403dda00(void* vars, const char* name, s32 type, s32 flags, void* /*unused*/)
{
    g_matSrSink_k6 = reinterpret_cast<u64>(vars) + reinterpret_cast<u64>(name) + static_cast<u64>(type) + static_cast<u64>(flags);
    return static_cast<s16>(g_matSrSink_k6);
}

// @decomp va=0x1403b0280 symbol=CMaterial_vfunc_99 status=cleaned name=CMaterial::vfunc_99 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s16 CMaterial_vfunc_99(u8* self, const char* name, s32 type, s32 flags)
{
    if (!(self[0x26] & 0x18))
        sub_1403ad7e0(self, nullptr, nullptr, nullptr);
    return sub_1403dda00(self + 0x38, name, type, flags, nullptr);
}

// @decomp va=0x1403b02e0 symbol=CMaterial_vfunc_100 status=cleaned name=CMaterial::vfunc_100 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s16 CMaterial_vfunc_100(u8* self, const char* name, void* found, u32 flags, u32 extra, void* out)
{
    if (!(self[0x26] & 0x18))
        sub_1403ad7e0(self, nullptr, nullptr, nullptr);
    return sub_1403ddab0(self + 0x38, name, found, flags, extra, out, nullptr);
}

extern "C" __declspec(dllexport) s16 __keep_ag_w4k_mat_v99(void* v, const char* n, s32 t, s32 f, void* u, void* found, u32 flags, u32 extra, void* out)
{
    return sub_1403dda00(v, n, t, f, u) + sub_1403ddab0(v, n, found, flags, extra, out, u);
}
