// @decomp-ltcg
// Source Engine filesystem: V_stricmp interface lookup helpers (LTCG callee preservation).
#include "tier0/platform.h"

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
