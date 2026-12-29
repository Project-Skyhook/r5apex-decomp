// Source Engine materialsystem: PrintCrashModule implementation.
#include "tier0/platform.h"

namespace
{
struct DiagnosticOutput;
struct Module;
extern "C" __declspec(dllimport) int GetModuleHandleExA(unsigned long, const char*, Module**);
extern "C" __declspec(dllimport) unsigned long GetModuleFileNameA(Module*, char*, unsigned long);
extern "C" void PrintDiagnostic_14043BC70(DiagnosticOutput*, const char*, ...);
extern "C" u8 g_ModuleLookupFailed_167ED85B1;
extern "C" u8 g_MainModuleStatus_167ED85B2;
extern "C" char g_CrashModuleName_167ED85B3[255];
extern "C" char g_CrashModulePath_167ED86B2[512];
extern "C" byte __ImageBase[];

static FORCEINLINE char* Basename(char* path)
{
    char* last = path;
    if (*path)
    {
        do
        {
            if (*path == '\\' || *path == '/')
                last = path + 1;
            ++path;
        } while (*path);
    }
    return last;
}

static FORCEINLINE void RemoveFileExtension(char* name)
{
    char* extension = nullptr;
    char ch = *static_cast<volatile char*>(name);
    while (ch)
    {
        if (ch == '.')
            extension = name;
        else if (ch == '\\' || ch == '/')
            extension = nullptr;
        ch = *++name;
    }
    *(extension ? extension : name) = 0;
}

static FORCEINLINE void CacheModuleName(char* name)
{
    size_t i = 0;
    char ch = g_CrashModuleName_167ED85B3[0] = name[0];
    while (ch)
    {
        ++i;
        if (i == 255)
        {
            // Reserve a terminator and remove any partial UTF-8 code point.
            char* last = g_CrashModuleName_167ED85B3 + 253;
            const u8 trailing = static_cast<u8>(*last);
            last[1] = 0;
            u32 continuation = 0;
            if ((trailing & 0xc0) == 0x80)
            {
                do
                    ++continuation;
                while ((static_cast<u8>(last[-static_cast<ptrdiff_t>(continuation)]) & 0xc0) == 0x80);
            }
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
        ch = g_CrashModuleName_167ED85B3[i] = name[i];
    }
}
}

// @decomp va=0x140447630 symbol=PrintCrashModule_140447630 status=cleaned name=PrintCrashModule subsys=rendering
extern "C" DECOMP_NOINLINE void PrintCrashModule_140447630(DiagnosticOutput* output, const char* address, bool cacheName)
{
    Module* module;
    if (!GetModuleHandleExA(6, address, &module))
    {
        PrintDiagnostic_14043BC70(output, "\t!!!unknown-module!!!: %p\n", address);
        goto fail;
    }
    {
        const auto relativeAddress = reinterpret_cast<uintptr_t>(address) - reinterpret_cast<uintptr_t>(module);
        const auto* offset = reinterpret_cast<const void*>(relativeAddress);
        const unsigned long length = GetModuleFileNameA(module, g_CrashModulePath_167ED86B2, sizeof(g_CrashModulePath_167ED86B2));
        if (length - 1 <= 510)
        {
            char* name = Basename(g_CrashModulePath_167ED86B2);
            RemoveFileExtension(name);
            PrintDiagnostic_14043BC70(output, "\t%s: %p\n", name, offset);
            if (!g_MainModuleStatus_167ED85B2 && module == reinterpret_cast<Module*>(__ImageBase))
                g_MainModuleStatus_167ED85B2 = cacheName + 1;
            if (cacheName)
                CacheModuleName(name);
            return;
        }
        PrintDiagnostic_14043BC70(output, "\tmodule@%p: %p\n", module, offset);
    }
fail:
    auto& first = *static_cast<volatile char*>(g_CrashModuleName_167ED85B3);
    unsigned previous = static_cast<unsigned char>(first);
    g_ModuleLookupFailed_167ED85B1 = 1;
    previous = cacheName ? 0 : previous;
    first = static_cast<char>(previous);
}


