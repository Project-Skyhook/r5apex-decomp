// Resolves a relative or absolute search path and registers game, localization, low-violence, tempcontent, and MOD search paths.
#include <string.h>
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace AddLoadedSearchPath
{
struct FileSystemVTable
{
    u8 pad00[0x60];
    void (*AddSearchPath)(void*, const char*, const char*, int);
    u8 pad68[0x50];
    bool (*IsDirectory)(void*, const char*, const char*);
};
struct FileSystem { FileSystemVTable* vtable; };

struct CommandLineVTable
{
    u8 pad00[0x58];
    int (*FindParm)(void*, const char*);
};
struct CommandLine { CommandLineVTable* vtable; };

struct SearchPathContext
{
    u8 pad00[0x10];
    const char* language;
    FileSystem* fs;
    char modPath[0x200];
};

extern "C"
{
extern char* strncpy_1411BD6D0(char*, const char*, size_t);
extern char* strncat_1411C1A80(char*, const char*, size_t);
extern char* strstr_14119E548(const char*, const char*);
extern char* getcwd_1411BA754(char*, int);
extern void Error_140464C60(const char*, ...);
extern bool V_RemoveDotSlashes_14047D2E0(char*, char);
extern int V_stricmp_140466D30(const char*, const char*);
extern int V_snprintf_14047CBE0(char*, int, const char*, ...);
extern CommandLine g_CommandLine_141F07600;
extern bool g_CommandLineReady_167208B0D;
}

static FORCEINLINE void V_strncpy(char* dst, const char* src, int maxLen)
{
    strncpy_1411BD6D0(dst, src, static_cast<size_t>(maxLen));
    dst[maxLen - 1] = '\0';
}

static FORCEINLINE bool IsAbsolutePath(const char* p)
{
    return (p[0] && p[1] == ':') || p[0] == '/' || p[0] == '\\';
}

static FORCEINLINE void V_AppendSlash(char* pStr, int strSize)
{
    ptrdiff_t len = static_cast<ptrdiff_t>(strlen(pStr));
    if (len > 0 && pStr[len - 1] != '\\' && pStr[len - 1] != '/')
    {
        if (len + 1 >= strSize)
            Error_140464C60("V_AppendSlash: ran out of space on %s.", pStr);
        pStr[len] = '\\';
        pStr[len + 1] = '\0';
    }
}

static FORCEINLINE void V_Strncat(char* pDest, const char* pSrc, int destBufferSize)
{
    size_t curLen = strlen(pDest);
    size_t srcLen = strlen(pSrc);
    if (curLen + srcLen >= static_cast<size_t>(destBufferSize))
        srcLen = static_cast<size_t>(destBufferSize - 1) - curLen;
    if (srcLen)
        strncat_1411C1A80(pDest, pSrc, srcLen)[destBufferSize - 1] = '\0';
}

static FORCEINLINE void V_FixSlashes(char* pname)
{
    while (*pname)
    {
        if (*pname == '/' || *pname == '\\')
            *pname = '\\';
        ++pname;
    }
}
} // namespace AddLoadedSearchPath

using namespace AddLoadedSearchPath;

// @decomp va=0x140449220 symbol=FileSystem_AddLoadedSearchPath_140449220 status=cleaned name=FileSystem_AddLoadedSearchPath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_AddLoadedSearchPath_140449220(
    SearchPathContext* self,
    const char* pathID,
    char* isModFlag,
    const char* baseDir,
    const char* dir,
    bool lowViolence)
{
    char fullPath[0x104];
    if (IsAbsolutePath(dir))
    {
        strncpy_1411BD6D0(fullPath, dir, sizeof(fullPath));
        fullPath[sizeof(fullPath) - 1] = '\0';
    }
    else
    {
        if (!baseDir || !IsAbsolutePath(baseDir))
        {
            if (!getcwd_1411BA754(fullPath, sizeof(fullPath)))
                Error_140464C60("V_MakeAbsolutePath: _getcwd failed.");
            if (baseDir)
            {
                V_AppendSlash(fullPath, sizeof(fullPath));
                V_Strncat(fullPath, baseDir, sizeof(fullPath));
            }
        }
        else
        {
            strncpy_1411BD6D0(fullPath, baseDir, sizeof(fullPath));
            fullPath[sizeof(fullPath) - 1] = '\0';
        }
        V_AppendSlash(fullPath, sizeof(fullPath));
        V_Strncat(fullPath, dir, sizeof(fullPath));
    }

    if (!V_RemoveDotSlashes_14047D2E0(fullPath, '\\'))
        Error_140464C60("V_MakeAbsolutePath: tried to \"..\" past the root.");
    V_FixSlashes(fullPath);
    V_FixSlashes(fullPath);
    if (!V_RemoveDotSlashes_14047D2E0(fullPath, '\\'))
        Error_140464C60("FileSystem_AddLoadedSearchPath - Can't resolve pathname for '%s'", fullPath);

    const char* effectiveID = V_stricmp_140466D30(pathID, "GameClientOnly") ? pathID : "Game";
    if (!V_stricmp_140466D30(effectiveID, "game"))
    {
        if (const char* lang = self->language)
        {
            FileSystem* fs = PointerOps::ThroughCarry(self->fs);
            char tmp[0x104];
            V_snprintf_14047CBE0(tmp, sizeof(tmp), "%s_%s", fullPath, lang);
            fs->vtable->AddSearchPath(fs, tmp, "GAME", 1);

            char copy[0x104];
            strncpy_1411BD6D0(copy, fullPath, sizeof(copy));
            copy[sizeof(copy) - 1] = '\0';
            if (char* hit = strstr_14119E548(copy, "\\game\\"))
            {
                *hit = '\0';
                V_snprintf_14047CBE0(tmp, sizeof(tmp), "%s%clocalization%c%s_%s", copy, '\\', '\\', hit + 6, lang);
                if (fs->vtable->IsDirectory(fs, tmp, nullptr))
                    fs->vtable->AddSearchPath(fs, tmp, "GAME", 1);
            }
        }

        if (lowViolence)
        {
            char tmp[0x104];
            V_snprintf_14047CBE0(tmp, sizeof(tmp), "%s_lv", fullPath);
            self->fs->vtable->AddSearchPath(self->fs, tmp, effectiveID, 1);
        }

        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        if (cmd->vtable->FindParm(cmd, "-tempcontent"))
        {
            char tmp[0x104];
            V_snprintf_14047CBE0(tmp, sizeof(tmp), "%s_tempcontent", fullPath);
            self->fs->vtable->AddSearchPath(self->fs, tmp, effectiveID, 1);
        }

        if (*isModFlag)
        {
            *isModFlag = 0;
        }
    }

    if (!V_stricmp_140466D30(effectiveID, "MOD"))
    {
        self->fs->vtable->AddSearchPath(self->fs, fullPath, "MOD", 1);
        V_strncpy(self->modPath, fullPath, sizeof(self->modPath));
    }

    self->fs->vtable->AddSearchPath(self->fs, fullPath, effectiveID, 1);
}
