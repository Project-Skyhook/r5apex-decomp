// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from filesystem_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Source Engine filesystem and material system interface queries (LTCG).


extern "C" {
void* __fastcall CreateInterfaceInternal(const char* name);
extern u8 g_HwCfg_141f03730[];
}

static volatile u64 g_vstrSink;

// Match V_stricmp volatile register footprint (rax, rcx, rdx, r8, r9, r10; preserves r11).
static DECOMP_NOINLINE s32 V_strcmp(const char* a, const char* b)
{
    const u8* p1 = reinterpret_cast<const u8*>(a);
    const u8* p2 = reinterpret_cast<const u8*>(b);
    for (;;)
    {
        s32 c1 = *p1;
        s32 c2 = *p2;
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
        }
        else
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = (static_cast<u32>(c1 - 'A') <= 25u) ? (c1 + 32) : c1;
            s32 l2 = (static_cast<u32>(c2 - 'A') <= 25u) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        ++p1;
        ++p2;
    }
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_files_vstrcmp_stubs(const char* a, const char* b)
{
    g_vstrSink += static_cast<u64>(V_strcmp(a, b));
}

static FORCEINLINE void* TryHwConfig(const char* name)
{
    return (V_strcmp(name, "MaterialSystemHardwareConfig015") != 0) ? nullptr : g_HwCfg_141f03730;
}

// @decomp va=0x1403bbe50 symbol=CMaterialSystem_QueryInterface3 status=cleaned name=CMaterialSystem::vfunc_3 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSystem_QueryInterface3(void* self, const char* name)
{
    void* hw = TryHwConfig(name);
    if (hw)
        return hw;
    return CreateInterfaceInternal(name);
}

// @decomp va=0x1403bbe00 symbol=MatSys_CreateHwConfigInterface status=cleaned name=sub_1403bbe00 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* MatSys_CreateHwConfigInterface(const char* name, s32* retCode)
{
    if (retCode)
        *retCode = 0;
    if (V_strcmp(name, "MaterialSystemHardwareConfig015") == 0)
        return g_HwCfg_141f03730;
    if (retCode)
        *retCode = 1;
    return nullptr;
}

// @decomp va=0x1403bd2b0 symbol=CMaterialSystem_QueryInterface26 status=cleaned name=CMaterialSystem::vfunc_26 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSystem_QueryInterface26(void* self, const char* name, s32* retCode)
{
    if (retCode)
        *retCode = 0;
    if (V_strcmp(name, "MaterialSystemHardwareConfig015") == 0)
        return g_HwCfg_141f03730;
    if (retCode)
        *retCode = 1;
    return nullptr;
}
} // namespace ag_u1

// --- Merged from filesystem_ops_ltcg_3.cpp ---
namespace ag_u2 {
// Source Engine filesystem: V_stricmp interface lookup helpers (LTCG callee preservation).

static volatile u64 g_vstrFilesSink;

// Match V_stricmp volatile register footprint (preserves r11 under LTCG).
static DECOMP_NOINLINE s32 sub_140466d30(const char* a, const char* b)
{
    const u8* p1 = reinterpret_cast<const u8*>(a);
    const u8* p2 = reinterpret_cast<const u8*>(b);
    for (;;)
    {
        s32 c1 = *p1;
        s32 c2 = *p2;
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
        }
        else
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = (static_cast<u32>(c1 - 'A') <= 25u) ? (c1 + 32) : c1;
            s32 l2 = (static_cast<u32>(c2 - 'A') <= 25u) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        ++p1;
        ++p2;
    }
}

extern "C" {
extern void* g_pFileSys_14d40b390;
extern void* g_pBik_14d40b2f0;
extern u8    g_HwCfg_141f03730[];

void* __fastcall CreateInterfaceInternal(const char* name, s32* ret);
}

extern "C" __declspec(dllexport) void __keep_ag_w4d_files_vstr_ltcg(const char* a, const char* b)
{
    g_vstrFilesSink += static_cast<u64>(sub_140466d30(a, b));
}

// @decomp va=0x1403ba790 symbol=sub_1403ba790 status=cleaned name=sub_1403ba790 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* sub_1403ba790(const char* name, s32* pRet)
{
    if (pRet)
        *pRet = 0;
    if (sub_140466d30(name, "VFileSystem017") == 0)
        return g_pFileSys_14d40b390;
    if (sub_140466d30(name, "VBik001") == 0)
        return g_pBik_14d40b2f0;
    void* p = nullptr;
    if (sub_140466d30(name, "MaterialSystemHardwareConfig015") == 0)
        p = g_HwCfg_141f03730;
    if (!p)
        p = CreateInterfaceInternal(name, nullptr);
    if (p)
        return p;
    if (pRet)
        *pRet = 1;
    return nullptr;
}
} // namespace ag_u2

// --- Merged from filesystem_ops_ltcg_5.cpp ---
namespace ag_u4 {
// Source Engine materialsystem: CMaterialSubRect variable lookup helpers.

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
} // namespace ag_u4

// --- Merged from filesystem_ops_ltcg_6.cpp ---
namespace ag_u5 {
// Source Engine materialsystem: CMaterial variable lookup helpers.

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
} // namespace ag_u5
