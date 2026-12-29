// @decomp-ltcg
// Source Engine filesystem and material system interface queries (LTCG).

#include "tier0/platform.h"

extern "C" {
void* __fastcall CreateInterfaceInternal(const char* name);
extern u8 g_HwConfigObj[];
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
    return (V_strcmp(name, "MaterialSystemHardwareConfig015") != 0) ? nullptr : g_HwConfigObj;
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
        return g_HwConfigObj;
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
        return g_HwConfigObj;
    if (retCode)
        *retCode = 1;
    return nullptr;
}
