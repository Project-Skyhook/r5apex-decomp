// Engine core: formats a launch command line string for a given file name.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

static FORCEINLINE void FileBase(const char* path, char* out, ptrdiff_t capacity)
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
        ptrdiff_t size = _mm_cvtsi128_si64(_mm_cvtsi64_si128(last - first)) + 2;

        CopyText(out, path + first, size < capacity ? size : capacity);
    }
    else
        *out = 0;
}

FORCEINLINE const char* FileExtension(const char* path)
{
    if (!path || !*path)
        return path;

    const char* extension = path + strlen(path) - 1;
    while (extension != path && extension[-1] != '.')
        --extension;

    if (extension == path || *extension == '\\' || *extension == '/')
        return nullptr;

    return extension;
}

namespace
{
struct Rule
{
    const char* extension;
    const char* command;
};
struct CommandLine
{
    struct Methods
    {
        void* reserved[11];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};
extern "C"
{
    extern Rule g_Rules_14171BC40[3];
    extern bool g_Ready_167208B0D;
    extern CommandLine g_CommandLine_141F07600;
    extern char g_Command_16A185D30[512];
    char* LowerCase_1411C1878(char*);
    const char* FormatTemp_14044B9F0(const char*, ...);
    int Format_14047CBE0(char*, size_t, const char*, ...);
}
}

// @decomp va=0x14044baa0 symbol=CommandForFile_14044BAA0 status=cleaned name=CommandForFile subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CommandForFile_14044BAA0(const char* name)
{
    const char* result = nullptr;
    char path[512];
    CopyText(path, name, sizeof(path));
    for (char* p = path; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }
    LowerCase_1411C1878(path);
    const char* ext = FileExtension(path);
    if (!ext)
        return nullptr;

    --ext;
    for (Rule* rule = g_Rules_14171BC40; intptr_t(rule) < intptr_t(g_Rules_14171BC40 + 3); ++rule)
    {
        if (!strcmp(ext, rule->extension))
        {
            CommandLine* cmd = &g_CommandLine_141F07600;
            if (!g_Ready_167208B0D)
                cmd = nullptr;
            if (!cmd->methods->FindParm(cmd, FormatTemp_14044B9F0("+%s", rule->command)))
            {
                CopyText(g_Command_16A185D30, path, sizeof(path));
                FileBase(g_Command_16A185D30, path, sizeof(path));
                Format_14047CBE0(g_Command_16A185D30, sizeof(path), "%s %s", rule->command, path);
                result = g_Command_16A185D30;
                break;
            }
        }
    }
    return result;
}
