#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

extern "C" char* Append_1411C1A80(char*, const char*, size_t);

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static FORCEINLINE bool Separator(char c)
{
    return c == '\\' || c == '/';
}

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

static FORCEINLINE void StripExtension(const char* path, char* out, ptrdiff_t size)
{
    ptrdiff_t dot = strlen(path) - 1;
    while (dot > 0 && path[dot] != '.' && (path[dot] != '/' && path[dot] != '\\'))
        --dot;
    if (dot > 0 && !Separator(path[dot]) && dot < size)
    {
        ptrdiff_t count = dot < size - 1 ? dot : size - 1;
        if (out != path)
            Copy_14119E100(out, path, count);
        out[count] = 0;
    }
    else if (out != path)
        CopyText(out, path, size);
}

namespace
{
struct Beam
{
    byte pad[0xbc4];
    int spriteIndex;
    byte gap[0xbf0 - 0xbc8];
    const char* sprite;
};
extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" const char g_physicsName_1413AC130[];
extern "C" const char* g_propPhysics_14D4ECBB0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const char* FindInsensitive_14047C870(const char*, const char*);
extern "C" int PrecacheModel_140CFDCC0(const char*);

static FORCEINLINE const char* Intern(const char* name)
{
    const char* text = *name ? Intern_14047BDA0(g_StringPool_1657893A8, name) : nullptr;
    return text && *text ? text : nullptr;
}

static FORCEINLINE void DefaultExtension(char* path, size_t size)
{
    size_t length = strlen(path);
    // Sprite paths must contain at least one character.
    const char* end = path + length - 1;
    while (*end != '\\' && *end != '/' && end > path)
    {
        if (*end == '.')
            return;
        --end;
    }
    size_t count = size - length - 1;
    if (length + 4 < size)
        count = 4;
    _addcarry_u64(0, count, 0, &count);
    if (count)
        Append_1411C1A80(path, ".vmt", count)[size - 1] = 0;
}
}

// @decomp va=0x140d40b60 symbol=PrecacheBeam_140D40B60 status=cleaned name=CEnvBeam::Precache subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheBeam_140D40B60(Beam* self)
{
    g_propPhysics_14D4ECBB0 = Intern(g_physicsName_1413AC130);
    const char* sprite = self->sprite;
    if (!sprite)
        return Error_1408DDB70("Trying to precache an env_beam entity that has no sprite name set\n");
    if (!FindInsensitive_14047C870(sprite, ".vmt"))
    {
        char path[512];
        CopyText(path, sprite, sizeof(path));
        StripExtension(path, path, sizeof(path));
        DefaultExtension(path, sizeof(path));
        self->sprite = sprite = Intern(path);
    }
    self->spriteIndex = PrecacheModel_140CFDCC0(sprite ? sprite : "");
}
