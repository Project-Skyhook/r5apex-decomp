// Source Engine engine: BuildSpriteLoadName implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
FORCEINLINE unsigned LowerAscii(unsigned value)
{
    return value - 'A' <= 'Z' - 'A' ? value + ('a' - 'A') : value;
}

static DECOMP_NOINLINE int CompareExtension_140466D30(const char* lhs, const char* rhs)
{
    do
    {
        unsigned left = static_cast<unsigned char>(*lhs++);
        unsigned right = static_cast<unsigned char>(*rhs++);
        if (left != right)
        {
            if (!right)
                return left - right;
            left = LowerAscii(left);
            right = LowerAscii(right);
            if (left != right)
                return left - right;
        }
        else if (!left)
            return 0;
    } while (true);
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

extern "C" void V_FileBase_14047CF50(const char*, char*, ptrdiff_t);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" const char* V_stristr_14047C870(const char*, const char*);
extern "C" void V_StripExtension_14047D030(const char*, char*, ptrdiff_t);
}

// @decomp-ltcg
// @decomp va=0x140253fa0 symbol=BuildSpriteLoadName_140253FA0 status=cleaned name=BuildSpriteLoadName subsys=engine_core
extern "C" DECOMP_NOINLINE void BuildSpriteLoadName_140253FA0(
    const char* name, char* path, size_t, bool* avi, bool* bink)
{
    const char* extension = FileExtension(name);
    int aviCompare = CompareExtension_140466D30(extension, "avi");
    *avi = aviCompare == 0;
    int binkCompare = CompareExtension_140466D30(extension, "bik");
    *bink = binkCompare == 0;
    int materialCompare = CompareExtension_140466D30(extension, "vmt");
    if ((aviCompare && binkCompare && materialCompare) || (!strchr(name, '/') && !strchr(name, '\\')))
    {
        char base[260];
        if (name)
            V_FileBase_14047CF50(name, base, sizeof(base));
        else
            base[0] = '\0';
        Format_14047CBE0(path, sizeof(base), "sprites/%s", base);
    }
    else if (!materialCompare)
    {
        if (V_stristr_14047C870(name, "materials/") == name ||
            V_stristr_14047C870(name, "materials\\") == name)
            name += 10;
        V_StripExtension_14047D030(name, path, 260);
    }
    else
    {
        strncpy(path, name, 260);
        path[259] = '\0';
    }
}

