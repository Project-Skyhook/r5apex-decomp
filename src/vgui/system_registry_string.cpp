#include "tier0/platform.h"
#include <intrin.h>

using HKEY_RAW = void*;
extern "C" {
    bool CSystem_SplitRegistryKey_140512070(const char*, char*, char*);
    extern const char g_szHKLM_1413954f8[];
    extern const char g_szHKCU_1413954e0[];
    extern s32 (*__imp_RegOpenKeyExA_141296068)(HKEY_RAW hKey, const char* lpSubKey, u32 ulOptions, u32 samDesired, HKEY_RAW* phkResult);
    extern s32 (*__imp_RegQueryValueExA_141296060)(HKEY_RAW hKey, const char* lpValueName, u32* lpReserved, u32* lpType, u8* lpData, u32* lpcbData);
    extern s32 (*__imp_RegCloseKey_141296048)(HKEY_RAW hKey);
    s32 _strnicmp_1411bc620(const char* a, const char* b, size_t n);
}

// @decomp va=0x1405122c0 symbol=CSystem_GetRegistryString status=cleaned name=CSystem::GetRegistryString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CSystem_GetRegistryString(void* self, const char* __restrict key, char* __restrict value, s64 valueLen)
{
    (void)self;

    // Keep the incoming key in its own register across the prefix checks.
    key = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(key))));
    if (!value)
        return false;
    value[0] = '\0';

    const char* subKey = key;
    HKEY_RAW root = (HKEY_RAW)(uintptr_t)0xFFFFFFFF80000001ULL;
    if (_strnicmp_1411bc620(subKey, g_szHKLM_1413954f8, 18) == 0) {
        root = (HKEY_RAW)(uintptr_t)0xFFFFFFFF80000002ULL;
        subKey += 19;
    } else if (_strnicmp_1411bc620(subKey, g_szHKCU_1413954e0, 17) == 0) {
        subKey += 18;
    }
    if (!subKey)
        return false;

    char path[256];
    char name[256];
    if (!CSystem_SplitRegistryKey_140512070(subKey, path, name))
        return false;

    HKEY_RAW hKey;
    if (__imp_RegOpenKeyExA_141296068(root, path, 0, 0x20019u, &hKey) != 0)
        return false;

    u32 size = (u32)valueLen;
    if (__imp_RegQueryValueExA_141296060(hKey, name, nullptr, nullptr, (u8*)value, &size) == 0) {
        __imp_RegCloseKey_141296048(hKey);
        return true;
    }
    __imp_RegCloseKey_141296048(hKey);
    return false;
}
