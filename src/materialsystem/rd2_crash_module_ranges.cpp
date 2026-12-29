// Source Engine materialsystem: PrintCrashModuleRanges implementation.
#include "tier0/platform.h"

namespace
{
struct DiagnosticOutput;
struct Module;
struct ModuleInfo
{
    const byte* base;
    u32 size;
    void* entryPoint;
};

extern "C" __declspec(dllimport) void* GetCurrentProcess();
extern "C" __declspec(dllimport) int K32EnumProcessModulesEx(void*, Module**, unsigned long, unsigned long*, unsigned long);
extern "C" __declspec(dllimport) unsigned long GetModuleFileNameA(Module*, char*, unsigned long);
extern "C" __declspec(dllimport) int K32GetModuleInformation(void*, Module*, ModuleInfo*, unsigned long);
extern "C" size_t FormatModuleName_1404487E0(char*, const char*, ...);
extern "C" void PrintDiagnostic_14043BC70(DiagnosticOutput*, const char*, ...);
extern "C" char g_CrashModulePath_167ED86B2[512];

static FORCEINLINE char* Basename(char* path)
{
    char* last = path;
    while (*path)
    {
        if (*path == '\\' || *path == '/')
            last = path + 1;
        ++path;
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
}

// @decomp va=0x140447c10 symbol=PrintCrashModuleRanges_140447C10 status=cleaned name=PrintCrashModuleRanges subsys=rendering
extern "C" DECOMP_NOINLINE void PrintCrashModuleRanges_140447C10(DiagnosticOutput* output)
{
    void* process = GetCurrentProcess();
    Module* modules[4096];
    unsigned long needed;
    if (!K32EnumProcessModulesEx(process, modules, sizeof(modules), &needed, 3) || needed > sizeof(modules))
        return;

    const unsigned long count = needed / sizeof(*modules);
    for (unsigned long i = 0; i < count; ++i)
    {
        const unsigned long length = GetModuleFileNameA(modules[i], g_CrashModulePath_167ED86B2, sizeof(g_CrashModulePath_167ED86B2));
        const char* name;
        if (length - 1 <= 510)
        {
            char* base = Basename(g_CrashModulePath_167ED86B2);
            RemoveFileExtension(base);
            name = base;
        }
        else
        {
            FormatModuleName_1404487E0(g_CrashModulePath_167ED86B2, "module@%p", modules[i]);
            name = g_CrashModulePath_167ED86B2;
        }

        ModuleInfo information;
        if (K32GetModuleInformation(process, modules[i], &information, sizeof(information)))
        {
            PrintDiagnostic_14043BC70(output, "\t%s: [%p, %p]\n", name, information.base, information.base + information.size);
        }
        else
        {
            PrintDiagnostic_14043BC70(output, "\t%s: [%p, %p]\n", name, modules[i], modules[i]);
        }
    }
}
