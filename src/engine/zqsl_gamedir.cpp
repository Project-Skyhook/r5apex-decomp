#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct CommandLine
{
    struct Methods
    {
        void* reserved[9];
        const char* (*Value)(CommandLine*, const char*, const char*);
    }* methods;
};
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" char g_GameDir_16992B710[260];
extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int ComparePath(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
static FORCEINLINE bool StripLastDir(char* path, size_t capacity)
{
    if (!*path) return false;
    _ReadBarrier();
    if (!ComparePath((const byte*)"./", (const byte*)path) || !ComparePath((const byte*)".\\", (const byte*)path))
        return false;

    ptrdiff_t length = strlen(path);
    if (path[length - 1] == '\\' || path[length - 1] == '/')
        --length;
    bool drive = false;
    while (length > 0)
    {
        const char c = path[length - 1];
        if (c == '\\' || c == '/')
        {
            path[length] = 0;
            for (char* p = path; *p; ++p)
                if (*p == '/' || *p == '\\')
                    *p = '\\';
            return true;
        }
        if (c == ':')
            drive = true;
        --length;
    }
    if (drive)
    {
        *path = 0;
        return false;
    }
    if (length == 0)
        Format_14047CBE0(path, capacity, ".%c", '\\');
    return true;
}
}

// @decomp va=0x140210c60 symbol=GetGameDirectory_140210C60 status=cleaned name=GetGameDirectory subsys=engine_core
extern "C" DECOMP_NOINLINE const char* GetGameDirectory_140210C60()
{
    char* path = g_GameDir_16992B710;
    if (strlen(path) == 0)
    {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        auto value = cmd->methods->Value;
        const char* fallback = value(cmd, "-defaultgamedir", "hl2");
        const char* game = value(cmd, "-game", fallback);
        strncpy(path, game, 260);
        path[259] = 0;
        if (FindChar_14119E744(path, '/') || FindChar_14119E744(path, '\\'))
        {
            StripLastDir(path, 260);
            int start = int(strlen(path));
            ptrdiff_t count = 260 - ptrdiff_t(start);
            strncpy(path, game + start, count);
            if (count > 0)
                path[count - 1] = 0;
        }
    }
    return path;
}
