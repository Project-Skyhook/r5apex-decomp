// Source Engine: Loads particles/particles_manifest.txt KeyValues and collects referenced particle file paths.

#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    unsigned name : 24;
    unsigned nameLow : 8;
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
struct Allocator
{
    struct Methods
    {
        void* pad[5];
        void (*free)(Allocator*, void*);
    }* methods;
};
struct FileName
{
    char* text;
    s64 capacity;
    s64 grow;
    s64 length;
};
struct FileList
{
    FileName* memory;
    s64 capacity;
    s64 grow;
    int count;
};
}
extern "C" KeyValuesSystem g_keyValues_141F105C0;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" char* g_fileSystem_14D40B390;
extern "C" bool Load_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void Destroy_140473210(KeyValues*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" __declspec(noalias) void SetString_14047FA30(FileName*, const char*, size_t);
extern "C" void Grow_1401E2C00(FileList*);

// @decomp va=0x140235cd0 symbol=GetParticleManifest_140235CD0 status=cleaned name=GetParticleManifest_140235CD0 subsys=engine_core
extern "C" DECOMP_NOINLINE void GetParticleManifest_140235CD0(FileList* files)
{
    const char* path = "particles/particles_manifest.txt";
    auto& system = g_keyValues_141F105C0;
    KeyValues* root = system.methods->alloc(&system, sizeof(KeyValues));
    if (root)
    {
        root->name = 0;
        root->nameLow = 0;
        root->type = 0;
        root->nameHigh = 0;
        root->child = nullptr;
        root->next = nullptr;
        root->chain = nullptr;
        root->string = nullptr;
        root->wideString = nullptr;
        root->extra = nullptr;
        int name = -1;
        int symbol = system.methods->symbol(&system, &name, path, true);
        root->name = name;
        root->nameLow = symbol;
        root->nameHigh = symbol >> 8;
    }
    else
        root = nullptr;
    void* fs = g_fileSystem_14D40B390 ? g_fileSystem_14D40B390 + 8 : nullptr;
    if (Load_140473670(root, fs, path, "GAME", nullptr) && root)
    {
        for (KeyValues* kv = root->child; kv; kv = kv->next)
        {
            int key = (kv->nameHigh << 8) | kv->nameLow;
            if (Compare_140466D30(system.methods->getName(&system, key), "file"))
                continue;
            const char* text = GetString_140474AE0(kv, nullptr, "");
            FileName temp;
            temp.text = nullptr;
            temp.capacity = 0;
            temp.grow = 0;
            temp.length = 0;
            SetString_14047FA30(&temp, text, text ? strlen(text) + 1 : 0);
            int index = files->count;
            Grow_1401E2C00(files);
            FileName* entry = files->memory + index;
            char* src = temp.text;
            entry->text = nullptr;
            entry->capacity = 0;
            entry->grow = 0;
            entry->length = 0;
            const char* value;
            if (!temp.length)
                value = "";
            else
                value = src;
            SetString_14047FA30(entry, value, value ? strlen(value) + 1 : 0);
            if (temp.grow >= 0 && src)
            {
                if (!g_allocator_14D40B538)
                    g_allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_allocator_14D40B538->methods->free(g_allocator_14D40B538, src);
            }
        }
    }
    if (root)
    {
        Destroy_140473210(root);
        system.methods->free(&system, root);
    }
}
