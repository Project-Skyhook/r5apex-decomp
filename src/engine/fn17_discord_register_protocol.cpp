// Engine: Registers the discord-<appId> URL protocol handler in HKCU\Software\Classes.

#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

extern "C"
{
    typedef void* HKEY;
    typedef unsigned long DWORD;
    typedef long LONG;
    typedef wchar_t WCHAR;

    __declspec(dllimport) DWORD __stdcall GetModuleFileNameW(void* hModule, WCHAR* lpFilename, DWORD nSize);
    __declspec(dllimport) int __stdcall lstrlenW(const WCHAR* lpString);
    __declspec(dllimport) LONG __stdcall RegCreateKeyExW(
        HKEY hKey,
        const WCHAR* lpSubKey,
        DWORD Reserved,
        WCHAR* lpClass,
        DWORD dwOptions,
        DWORD samDesired,
        void* lpSecurityAttributes,
        HKEY* phkResult,
        DWORD* lpdwDisposition);
    __declspec(dllimport) LONG __stdcall RegSetValueExW(
        HKEY hKey,
        const WCHAR* lpValueName,
        DWORD Reserved,
        DWORD dwType,
        const unsigned char* lpData,
        DWORD cbData);
    __declspec(dllimport) LONG __stdcall RegCloseKey(HKEY hKey);

    int sub_1401EF4C0(WCHAR* dst, size_t count, const WCHAR* fmt, ...);
    void* sub_1411AC5A8(int idx);
    int sub_1401DBCB0(void* stream, const char* fmt, ...);
}

static __forceinline LONG RegWriteStringValue(HKEY hParent, const WCHAR* subKey, const WCHAR* value, DWORD charCount)
{
    HKEY hSub = nullptr;
    LONG err = RegCreateKeyExW(hParent, subKey, 0, nullptr, 0, 0xF003Fu, nullptr, &hSub, nullptr);
    if (err == 0)
    {
        err = RegSetValueExW(hSub, nullptr, 0, 1, reinterpret_cast<const unsigned char*>(value), charCount * 2);
        if (hSub && hSub != hParent)
            RegCloseKey(hSub);
    }
    return err;
}

// @decomp va=0x1401ef590 symbol=Func_1401EF590 status=cleaned name=sub_1401ef590 subsys=engine_core
extern "C" DECOMP_NOINLINE void Func_1401EF590(const WCHAR* appId, const WCHAR* command)
{
    WCHAR exePath[0x104];
    DWORD exeLen = GetModuleFileNameW(nullptr, exePath, 0x104);

    WCHAR commandBuf[0x400];
    const WCHAR* cmdSrc = (command && command[0] != 0) ? command : exePath;
    sub_1401EF4C0(commandBuf, 0x800, L"%s", cmdSrc);

    WCHAR protoName[0x40];
    sub_1401EF4C0(protoName, 0x80, L"discord-%s", appId);

    WCHAR description[0x80];
    sub_1401EF4C0(description, 0x100, L"URL:Run game %s protocol", appId);

    WCHAR emptyVal[1];
    emptyVal[0] = 0;

    WCHAR keyPath[0x100];
    sub_1401EF4C0(keyPath, 0x200, L"Software\\Classes\\%s", protoName);

    HKEY hKey;
    if (RegCreateKeyExW(reinterpret_cast<HKEY>(static_cast<u64>(0xFFFFFFFF80000001ull)), keyPath, 0, nullptr, 0, 0x20006u, nullptr, &hKey, nullptr) != 0)
    {
        sub_1401DBCB0(sub_1411AC5A8(2), "Error creating key\n");
        return;
    }

    DWORD descLen = static_cast<DWORD>(lstrlenW(description)) + 1;
    if (RegSetValueExW(hKey, nullptr, 0, 1, reinterpret_cast<const unsigned char*>(description), descLen * 2) < 0)
        sub_1401DBCB0(sub_1411AC5A8(2), "Error writing description\n");

    lstrlenW(description);
    if (RegSetValueExW(hKey, L"URL Protocol", 0, 1, reinterpret_cast<const unsigned char*>(emptyVal), 2) < 0)
        sub_1401DBCB0(sub_1411AC5A8(2), "Error writing description\n");

    if (RegWriteStringValue(hKey, L"DefaultIcon", exePath, exeLen + 1) < 0)
        sub_1401DBCB0(sub_1411AC5A8(2), "Error writing icon\n");

    DWORD cmdLen = static_cast<DWORD>(lstrlenW(commandBuf)) + 1;
    if (RegWriteStringValue(hKey, L"shell\\open\\command", commandBuf, cmdLen) < 0)
        sub_1401DBCB0(sub_1411AC5A8(2), "Error writing command\n");

    RegCloseKey(hKey);
}
