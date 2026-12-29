#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Symbol
{
    int name;
    int reserved;
};

struct KeyValues
{
    u32 key;
    void* string;
    void* wideString;
    void* extra;
    u64 data;
    unsigned short type;
    unsigned short nameHigh;
    unsigned reserved;
    KeyValues* next;
    KeyValues* child;
    KeyValues* chain;
    u64 unused;
};
struct KeyValuesSystem
{
    struct Methods
    {
        void* pad;
        KeyValues* (*alloc)(KeyValuesSystem*, size_t);
        void (*free)(KeyValuesSystem*, KeyValues*);
        void* unused;
        const char* (*getName)(KeyValuesSystem*, int);
        void* reserved[5];
        int (*symbol)(KeyValuesSystem*, int*, const char*, bool);
    }* methods;
};
}
extern "C" KeyValuesSystem g_keyValues_141F105C0;
extern "C" char* g_fileSystem_14D4ECC48;
extern "C" void* g_surfaceProps_14171F278;
extern "C" void LoadSurfaceFile_140BD6320(const char*, void*, char*);
extern "C" void Warn_140464C60(const char*, ...);
extern "C" bool Load_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void DestroyKeyValues_140473210(KeyValues*);
extern "C" int Compare_140466D30(const char*, const char*);

// @decomp va=0x140bd6430 symbol=LoadSurfaceManifest_140BD6430 status=cleaned name=LoadSurfaceManifest subsys=particles
extern "C" DECOMP_NOINLINE void LoadSurfaceManifest_140BD6430(void* = nullptr, Symbol storage = {})
{
    char* fileSystem = g_fileSystem_14D4ECC48;
    void* surfaces = g_surfaceProps_14171F278;
    const char* path = "scripts/surfaceproperties_manifest.txt";
    auto& system = g_keyValues_141F105C0;
    KeyValues* root = system.methods->alloc(&system, sizeof(KeyValues));
    if (root)
    {
        root->key &= 0xff000000;
        reinterpret_cast<byte*>(&root->key)[3] = 0;
        root->type = 0;
        root->nameHigh = 0;
        root->child = nullptr;
        root->next = nullptr;
        root->chain = nullptr;
        root->string = nullptr;
        root->wideString = nullptr;
        root->extra = nullptr;
        int& name = storage.name;
        name = -1;
        int symbol = system.methods->symbol(&system, &name, path, true);
        root->key &= 0xff000000u;
        root->key |= name & 0xffffff;
        reinterpret_cast<byte*>(&root->key)[3] = symbol;
        root->nameHigh = symbol >> 8;
    }
    else
        root = nullptr;
    void* fs = fileSystem ? fileSystem + 8 : nullptr;
    if (Load_140473670(root, fs, path, "GAME", nullptr))
    {
        if (!root)
            return;
        for (KeyValues* kv = root->child; kv; kv = kv->next)
        {
            int key = (kv->nameHigh << 8) | reinterpret_cast<byte*>(&kv->key)[3];
            if (Compare_140466D30(system.methods->getName(&system, key), "file"))
                continue;
            const char* text = GetString_140474AE0(kv, nullptr, "");
            text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(text))));
            LoadSurfaceFile_140BD6320(text, surfaces, fileSystem);
        }
    }
    else
        Warn_140464C60("Unable to load manifest file '%s'\n", path);
    if (root)
    {
        DestroyKeyValues_140473210(root);
        system.methods->free(&system, root);
    }
}
