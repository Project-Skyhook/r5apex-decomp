// Source Engine engine_core: Reads or initializes user token strings from Valve registry settings keys.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <string.h>

namespace UserTokens1402352D0
{
typedef void* HKEY;
typedef long LSTATUS;
typedef unsigned long DWORD;
typedef unsigned char BYTE;

extern "C"
{
    extern const char g_ExePath_14B37B780[];

    __declspec(dllimport) LSTATUS __stdcall RegCreateKeyExA(
        HKEY hKey, const char* lpSubKey, DWORD Reserved, char* lpClass,
        DWORD dwOptions, DWORD samDesired, void* lpSecurityAttributes,
        HKEY* phkResult, DWORD* lpdwDisposition);
    __declspec(dllimport) LSTATUS __stdcall RegQueryValueExA(
        HKEY hKey, const char* lpValueName, DWORD* lpReserved, DWORD* lpType,
        BYTE* lpData, DWORD* lpcbData);
    __declspec(dllimport) LSTATUS __stdcall RegSetValueExA(
        HKEY hKey, const char* lpValueName, DWORD Reserved, DWORD dwType,
        const BYTE* lpData, DWORD cbData);
    __declspec(dllimport) LSTATUS __stdcall RegCloseKey(HKEY hKey);

    int Snprintf_14047CBE0(char* dst, size_t size, const char* fmt, ...);
    char* Strncpy_1411BD6D0(char* dst, const char* src, size_t count);
}

static FORCEINLINE bool ReadOrWriteRegToken(const char* keyPath, const char* valueName, char* buf, const char* defaultVal)
{
    Strncpy_1411BD6D0(buf, defaultVal, 0x7f);
    buf[0x7e] = 0;

    HKEY hKey;
    DWORD disp;
    if (RegCreateKeyExA(reinterpret_cast<HKEY>(0xffffffff80000001ULL), keyPath, 0, const_cast<char*>("String"),
                        0, 0xf003f, nullptr, &hKey, &disp) == 0)
    {
        if (disp == 1)
        {
            RegSetValueExA(hKey, valueName, 0, 1, reinterpret_cast<const BYTE*>(buf), static_cast<DWORD>(strlen(buf) + 1));
        }
        else
        {
            char temp[0x80];
            DWORD type;
            DWORD size = 0x7f;
            if (RegQueryValueExA(hKey, valueName, nullptr, &type, reinterpret_cast<BYTE*>(temp), &size) == 0)
            {
                if (type == 1)
                {
                    Strncpy_1411BD6D0(buf, temp, 0x7f);
                    buf[0x7e] = 0;
                }
            }
            else
            {
                RegSetValueExA(hKey, valueName, 0, 1, reinterpret_cast<const BYTE*>(buf), static_cast<DWORD>(strlen(buf) + 1));
            }
        }
        RegCloseKey(hKey);
    }

    return static_cast<s64>(strlen(buf)) > 0;
}

static FORCEINLINE void ExtractFileBase(const char* path, char* out, ptrdiff_t capacity)
{
    if (*path)
    {
        ptrdiff_t length = strlen(path);
        ptrdiff_t last = length - 1;
        while (last && path[last] != '.' && (path[last] != '\\' && path[last] != '/'))
            --last;
        if (path[last] != '.')
            last = length - 1;
        else
            --last;

        ptrdiff_t first = length - 1;
        while (first >= 0 && (path[first] != '\\' && path[first] != '/'))
            --first;
        if (first < 0 || (path[first] != '\\' && path[first] != '/'))
            first = 0;
        else
            ++first;
        ptrdiff_t diff = last - first;
        ptrdiff_t count = capacity;
        if (diff + 2 < capacity) count = diff + 2;
        Strncpy_1411BD6D0(out, PointerOps::ThroughSimd(path + first), count);
        if (count > 0)
            out[count - 1] = 0;
    }
    else
    {
        *out = 0;
    }
}
} // namespace UserTokens1402352D0

// @decomp va=0x1402352d0 symbol=ReadUserTokens_1402352D0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool ReadUserTokens_1402352D0()
{
    using namespace UserTokens1402352D0;

    char token[0x80];
    memset(token, 0, sizeof(token));

    char keyPath[0x80];
    Snprintf_14047CBE0(keyPath, sizeof(keyPath), "Software\\Valve\\%s\\Settings", "Source");
    Strncpy_1411BD6D0(token, "", sizeof(token));
    token[0x7f] = 0;

    bool found = ReadOrWriteRegToken(keyPath, "User Token 2", token, token);
    if (!found)
        found = ReadOrWriteRegToken(keyPath, "User Token 3", token, token);

    char modBase[0x104];
    ExtractFileBase(g_ExePath_14B37B780, modBase, sizeof(modBase));
    Snprintf_14047CBE0(keyPath, sizeof(keyPath), "Software\\Valve\\%s\\%s\\Settings", "Source", modBase);
    Strncpy_1411BD6D0(token, "", sizeof(token));
    token[0x7f] = 0;

    if (ReadOrWriteRegToken(keyPath, "User Token 2", token, token))
        found = true;
    if (ReadOrWriteRegToken(keyPath, "User Token 3", token, token))
        found = true;

    return found;
}
