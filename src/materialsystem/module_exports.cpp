#include "tier0/platform.h"

extern "C" __declspec(dllimport) void* GetProcAddress(void*, const char*);
extern "C" __declspec(dllimport) int VirtualFree(void*, size_t, unsigned long);
extern "C" void* g_MaterialModule_14B37BE68;

namespace
{
struct Module { void* handle; byte reserved[0xb0]; };
}
extern "C" Module g_Modules_167D40C20[];

// @decomp va=0x14024a0b0 symbol=MaterialProxy_GetFactory_14024A0B0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void* MaterialProxy_GetFactory_14024A0B0(void*)
{
    if (!g_MaterialModule_14B37BE68)
        return nullptr;
    return GetProcAddress(g_MaterialModule_14B37BE68, "CreateInterface");
}

// @decomp va=0x140442140 symbol=GetModuleExport_140442140 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void* GetModuleExport_140442140(u32 index, const char* name)
{
    void* module = g_Modules_167D40C20[index & 511].handle;
    if (!module)
        return nullptr;
    return GetProcAddress(module, name);
}

// @decomp va=0x14043c940 symbol=ReleaseVirtualMemory_14043C940 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseVirtualMemory_14043C940(void*, void* address)
{
    if (address && (reinterpret_cast<u64>(address) & 0xffffff0000000000ull) != 0xabcdef0000000000ull)
        VirtualFree(address, 0, 0x8000);
}
