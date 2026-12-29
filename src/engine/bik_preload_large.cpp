// Source Engine: CBik::Preload registers and caches .bik movie assets by stripped filename.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

struct MovieAsset
{
    char *path;
    s64 capacity, grow, length;
    void *data;
    byte pad[80];
};

struct AssetList
{
    MovieAsset *assets;
    s64 capacity, grow;
    int count;
};

struct MovieLibrary
{
    struct VTable
    {
        void *pad[66];
        void *(*Find)(MovieLibrary *, const char *);
    } *vtable;
    byte pad[0x60];
    AssetList list;
};

extern "C" void Remove_1402B2FB0(AssetList *, int);

static FORCEINLINE const char *FileName(const char *path)
{
    if (!path || !*path)
        return path;

    const char *name = path + strlen(path) - 1;
    while (name > path && name[-1] != '\\' && name[-1] != '/')
        --name;
    return name;
}


struct FileReader
{
    struct VTable
    {
        void *pad[14];
        bool (*Read)(FileReader *, const char *, const char *, void **, size_t, size_t, void *);
    } *vtable;
};

struct FileSystem
{
    struct VTable
    {
        void *pad[17];
        char *(*Resolve)(FileSystem *, const char *, const char *, char *, size_t, int, int *);
    } *vtable;
    FileReader reader;
};

extern FileSystem *g_FileSystem_14D40B390;
extern "C" int Format_14047CBE0(char *, size_t, const char *, ...);
extern "C" int Append_1402B2E40(AssetList *);
extern "C" void SetPath_14047FA30(MovieAsset *, const char *, size_t);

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
        strncat(path, ".bik", count)[511] = 0;
}

// @decomp va=0x1402b23d0 symbol=CBik_Preload_1402B23D0 status=cleaned name=CBik::Preload subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_Preload_1402B23D0(MovieLibrary *self, const char *path, const char *pathID)
{
    if (self->vtable->Find(self, path))
        return true;

    char relative[512];
    Format_14047CBE0(relative, sizeof(relative), "%s", path);
    DefaultExtension(relative);

    char full[512];
    int type;
    if (!g_FileSystem_14D40B390->vtable->Resolve(g_FileSystem_14D40B390, relative, pathID, full, sizeof(full), 1, &type))
        return false;

    const char *name = FileName(full);
    int index = Append_1402B2E40(&self->list);
    auto *asset = &self->list.assets[index];
    SetPath_14047FA30(asset, name, name ? strlen(name) + 1 : 0);
    auto *data = &self->list.assets[index].data;
    FileReader *reader = &g_FileSystem_14D40B390->reader;
    if (!reader->vtable->Read(reader, full, nullptr, data, 0, 0, nullptr))
    {
        Remove_1402B2FB0(&self->list, index);
        return false;
    }
    return true;
}
