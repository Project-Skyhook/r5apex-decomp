#include "tier0/platform.h"

namespace
{
struct IShellLinkAVtbl
{
    s32 (*QueryInterface)(void* self, const void* riid, void** ppv); // +0x00
    u32 (*AddRef)(void* self);                                       // +0x08
    u32 (*Release)(void* self);                                      // +0x10
    s32 (*GetPath)(void* self, char* pszFile, s32 cch, void* pfd, u32 fFlags); // +0x18
    void* pad4[4];
    s32 (*GetWorkingDirectory)(void* self, char* pszDir, s32 cch);   // +0x40
    s32 (*SetWorkingDirectory)(void* self, const char* pszDir);      // +0x48
    s32 (*GetArguments)(void* self, char* pszArgs, s32 cch);         // +0x50
    s32 (*SetArguments)(void* self, const char* pszArgs);            // +0x58
    void* pad12[8];
    s32 (*SetPath)(void* self, const char* pszFile);                 // +0xa0
};
struct IShellLinkA { IShellLinkAVtbl* vtbl; };

struct IPersistFileVtbl
{
    s32 (*QueryInterface)(void* self, const void* riid, void** ppv); // +0x00
    u32 (*AddRef)(void* self);                                       // +0x08
    u32 (*Release)(void* self);                                      // +0x10
    void* pad3[2];
    s32 (*Load)(void* self, const u16* pszFileName, u32 dwMode);     // +0x28
    s32 (*Save)(void* self, const u16* pszFileName, s32 fRemember);  // +0x30
};
struct IPersistFile { IPersistFileVtbl* vtbl; };

extern "C" const byte CLSID_ShellLink_1412ecd40[];
extern "C" const byte IID_IShellLinkA_1412a5700[];
extern "C" const byte IID_IPersistFile_1412ecd20[];
extern "C" __declspec(dllimport) int CoCreateInstance(const void*, void*, u32, const void*, void**);
extern "C" __declspec(dllimport) int MultiByteToWideChar(u32, u32, const char*, int, u16*, int);
extern "C" char* Lowercase_1411C1878(char*);

static FORCEINLINE void NormalizeLinkPath(char* lowerLink, const char* linkFileName)
{
    const char* src = linkFileName;
    size_t diff = size_t(lowerLink) - size_t(src);
    char ch;
    do
    {
        ch = *src;
        *reinterpret_cast<char*>(size_t(src) + diff) = ch;
        src++;
    } while (ch != '\0');

    Lowercase_1411C1878(lowerLink);
}
}

// @decomp va=0x140512c90 symbol=CSystem_GetShortcutTarget status=cleaned name=CSystem::GetShortcutTarget subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CSystem_GetShortcutTarget(void* self, const char* linkFileName, char* outTarget, char* outArgs, s32 maxLen)
{
    (void)self;
    char lowerLink[260];
    NormalizeLinkPath(lowerLink, linkFileName);
    outTarget[0] = '\0';
    outArgs[0] = '\0';

    IShellLinkA* psl;
    if (CoCreateInstance(CLSID_ShellLink_1412ecd40, nullptr, 1, IID_IShellLinkA_1412a5700, (void**)&psl) >= 0)
    {
        IPersistFile* ppf;
        if (psl->vtbl->QueryInterface(psl, IID_IPersistFile_1412ecd20, (void**)&ppf) >= 0)
        {
            u16 wLink[260];
            MultiByteToWideChar(0, 1, lowerLink, -1, wLink, 260);
            if (ppf->vtbl->Load(ppf, wLink, 0) >= 0)
            {
                psl->vtbl->GetPath(psl, outTarget, maxLen, nullptr, 2);
                psl->vtbl->GetArguments(psl, outArgs, maxLen);
            }
            ppf->vtbl->Release(ppf);
        }
        psl->vtbl->Release(psl);
    }
    return outTarget[0] != '\0';
}

// @decomp va=0x140512de0 symbol=CSystem_ModifyShortcutTarget status=cleaned name=CSystem::ModifyShortcutTarget subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CSystem_ModifyShortcutTarget(void* self, const char* linkFileName, const char* target, const char* args, const char* workDir)
{
    (void)self;
    bool ok = false;
    char lowerLink[260];
    NormalizeLinkPath(lowerLink, linkFileName);

    IShellLinkA* psl;
    if (CoCreateInstance(CLSID_ShellLink_1412ecd40, nullptr, 1, IID_IShellLinkA_1412a5700, (void**)&psl) >= 0)
    {
        IPersistFile* ppf;
        if (psl->vtbl->QueryInterface(psl, IID_IPersistFile_1412ecd20, (void**)&ppf) >= 0)
        {
            u16 wLink[260];
            MultiByteToWideChar(0, 1, lowerLink, -1, wLink, 260);
            if (ppf->vtbl->Load(ppf, wLink, 0) >= 0)
            {
                psl->vtbl->SetPath(psl, target);
                psl->vtbl->SetArguments(psl, args);
                psl->vtbl->SetWorkingDirectory(psl, workDir);
                ok = true;
                ppf->vtbl->Save(ppf, wLink, 1);
            }
            ppf->vtbl->Release(ppf);
        }
        psl->vtbl->Release(psl);
    }
    return ok;
}
