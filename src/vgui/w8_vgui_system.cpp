#include <string.h>
#pragma intrinsic(strlen)
// @decomp-flags /fp:precise
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI system utilities: frame timing, clipboard, disk space, config, cmdline
// ---------------------------------------------------------------------------

namespace W8Sys
{

struct IFileSystem
{
    void** vtbl;
    void* Open(const char* pFileName, const char* pOptions, const char* pathID, int unk)
    {
        return reinterpret_cast<void*(*)(void*, const char*, const char*, const char*, int)>(vtbl[0x10 / 8])(this, pFileName, pOptions, pathID, unk);
    }
    void Close(void* file)
    {
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x18 / 8])(this, file);
    }
};

struct IInput
{
    void** vtbl;
    void GetCursorPos(int& x, int& y)
    {
        reinterpret_cast<void(*)(void*, int&, int&)>(vtbl[0x40 / 8])(this, x, y);
    }
};

struct KeyValues
{
    void SaveToFile(IFileSystem* pFS, void* hFile, int unk, int unk2);
};

struct CSystem
{
    void**      vtbl;              // +0x00
    u8          m_bInFrame;        // +0x08
    u8          pad_09[0x17];
    double      m_flLastActionTime;// +0x20
    int         m_nLastCursorX;    // +0x28
    int         m_nLastCursorY;    // +0x2c
    double      m_flFrameTime;     // +0x30
    KeyValues*  m_pUserConfigData; // +0x38
    char        m_szUserConfigFile[0x104]; // +0x40
    char        m_szUserConfigPath[0x104]; // +0x144

    double GetCurrentTime()
    {
        return reinterpret_cast<double(*)(void*)>(vtbl[0x28 / 8])(this);
    }
    int GetTimeMillis()
    {
        return reinterpret_cast<int(*)(void*)>(vtbl[0x30 / 8])(this);
    }
    const char* GetCommandLine()
    {
        return reinterpret_cast<const char*(*)(void*)>(vtbl[0xb8 / 8])(this);
    }
};

} // namespace W8Sys

using namespace W8Sys;

extern "C"
{
    extern IInput g_Input_w8sys;
    extern u8* g_pFileSystem_w8sys;

    __declspec(dllimport) void* w8sys_GetDesktopWindow();
    __declspec(dllimport) int w8sys_OpenClipboard(void* hWnd);
    __declspec(dllimport) void* w8sys_GetClipboardData(unsigned int uFormat);
    __declspec(dllimport) s64 w8sys_GlobalSize(void* hMem);
    __declspec(dllimport) void* w8sys_GlobalLock(void* hMem);
    __declspec(dllimport) int w8sys_GlobalUnlock(void* hMem);
    __declspec(dllimport) int w8sys_CloseClipboard();
    __declspec(dllimport) int w8sys_GetDiskFreeSpaceExA(const char* dir, u64* freeBytesAvail, u64* totalBytes, u64* totalFree);
    char* w8sys_strstr(char* haystack, const char* needle);
    const char* w8sys_strstr_c(const char* haystack, const char* needle);
    void w8sys_memcpy(void* dst, const void* src, s64 size);
    void w8sys_strncpy(char* dst, const char* src, size_t n);
    void w8sys_parse_param(const char* src, char* dst, int maxLen);
    void w8sys_kv_save_to_file(KeyValues* kv, IFileSystem* pFS, void* hFile, int a, int b);
}

// @decomp va=0x1405128d0 symbol=W8_CSystem_SaveUserConfigFile status=matched name=CSystem::SaveUserConfigFile subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_CSystem_SaveUserConfigFile(CSystem* self)
{
    KeyValues* kv = self->m_pUserConfigData;
    if (!kv)
        return;
    IFileSystem* pFS = g_pFileSystem_w8sys ? reinterpret_cast<IFileSystem*>(g_pFileSystem_w8sys + 8) : nullptr;
    void* f = pFS->Open(self->m_szUserConfigFile, "wb", self->m_szUserConfigPath, 0);
    if (!f)
        return;
    w8sys_kv_save_to_file(kv, pFS, f, 0, 0);
    pFS->Close(f);
}

// @decomp va=0x140511fa0 symbol=W8_CSystem_GetClipboardTextW status=matched name=CSystem::GetClipboardText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s64 W8_CSystem_GetClipboardTextW(CSystem* self, s64 offset, wchar_t* buf, s64 bufLen)
{
    s64 count = 0;
    if (buf && bufLen > 0)
    {
        if (w8sys_OpenClipboard(w8sys_GetDesktopWindow()))
        {
            void* hMem = w8sys_GetClipboardData(13);
            if (hMem)
            {
                s64 avail = w8sys_GlobalSize(hMem) - offset;
                if (avail > 0)
                {
                    if (bufLen < avail)
                        avail = bufLen;
                    void* ptr = w8sys_GlobalLock(hMem);
                    if (ptr)
                    {
                        w8sys_memcpy(buf, static_cast<wchar_t*>(ptr) + offset, avail);
                        count = static_cast<u64>(avail) >> 1;
                        w8sys_GlobalUnlock(hMem);
                    }
                }
            }
        }
        w8sys_CloseClipboard();
    }
    return count;
}
