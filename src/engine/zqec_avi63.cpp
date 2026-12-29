#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Movie;
struct Info
{
    unsigned pad[5];
    unsigned width, height, scale, rate;
    byte tail[72];
};
struct Texture
{
    struct Methods
    {
        void* pad[16];
        void (*Attach)(Texture*, Movie*, bool);
        void (*Download)(Texture*, void*, int, int);
    }* methods;
};
struct Movie
{
    void* methods;
    void* material;
    void* pad;
    Texture* texture;
    void* file;
    void* stream;
    void* frame;
    int width, height, fps, length;
};
struct FS
{
    struct Methods
    {
        void* pad[17];
        const char* (*FullPath)(FS*, const char*, const char*, char*, size_t, int, void*);
    }* methods;
};
struct Materials
{
    struct Methods
    {
        void* pad[103];
        void* (*Find)(Materials*, const char*, const char*, int, bool, const char*);
    }* methods;
};
extern "C"
{
extern FS* g_Files_14D40B390;
extern Materials* g_Materials_14D40B378;
int Format_14047CBE0(char*, size_t, const char*, ...);
char* Cat_1411C1A80(char*, const char*, size_t);
extern int (*Open_1412960F8)(void**, const char*, unsigned, void*);
extern int (*Info_1412960D0)(void*, Info*, int);
extern int (*Length_1412960E8)(void*);
void Set_14032C440(void**, void*);
void Create_14032C590(Texture**, const char*, int, int, int, int, int);
void Material_1402AAAD0(Movie*, const char*);
void Stream_1402AAD90(Movie*);
}
static FORCEINLINE void DefaultExtension(char *path)
{
    size_t length = strlen(path);
    const char *p = path + length - 1;
    while (*p != '\\' && *p != '/' && p > path)
    {
        if (*p == '.')
            return;
        --p;
    }
    size_t count = length + 4 < 512 ? 4 : 511 - length;
    _ReadWriteBarrier();
    if (count)
        Cat_1411C1A80(path, ".avi", count)[511] = 0;
}
}

// @decomp va=0x1402aa850 symbol=OpenMovie_1402AA850 status=matched name=sub_1402aa850 subsys=engine_core
extern "C" DECOMP_NOINLINE bool OpenMovie_1402AA850(Movie* movie, const char* material, const char* file, const char* path)
{
    char relative[512], full[512];
    Format_14047CBE0(relative, sizeof(relative), "%s", file);
    DefaultExtension(relative);
    g_Files_14D40B390->methods->FullPath(g_Files_14D40B390, relative, path, full, sizeof(full), 0, nullptr);
    if (Open_1412960F8(&movie->file, full, 0, nullptr))
    {
        auto* mats = g_Materials_14D40B378;
        movie->width = 64;
        movie->height = 64;
        movie->fps = 1;
        movie->length = 1;
        Set_14032C440(&movie->material, mats->methods->Find(mats, "error", nullptr, 10, true, nullptr));
        return false;
    }
    Info info;
    Info_1412960D0(movie->file, &info, sizeof(info));
    movie->width = info.width;
    movie->height = info.height;
    movie->fps = int(float(info.rate) / float(info.scale) + 0.5f);
    int width = 1;
    while (width < movie->width)
        width *= 2;
    int height = 1;
    while (height < movie->height)
        height *= 2;
    Create_14032C590(&movie->texture, material, 14, width, height, 0, 0x4090c);
    movie->texture->methods->Attach(movie->texture, movie, true);
    Material_1402AAAD0(movie, material);
    Stream_1402AAD90(movie);
    movie->length = Length_1412960E8(movie->stream) < 0 ? 0 : Length_1412960E8(movie->stream);
    movie->texture->methods->Download(movie->texture, nullptr, 0, 0);
    return true;
}
