// Source Engine engine: CModelLoader__UnloadModel implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(Material*);
    }* methods;
};
struct BrushResource
{
    struct Methods
    {
        void* reserved[15];
        void (*Release)(BrushResource*, int);
    }* methods;
};
struct BrushData
{
    byte reserved[0x178];
    BrushResource* resource;
};
struct Model
{
    byte reserved0[4];
    char name[0x104];
    unsigned flags;
    int checkedFrame, type;
    byte reserved1[0x24];
    void* keyValues;
    union
    {
        Material* sprite;
        BrushData* brush;
        u16 handle;
    };
    int spriteFrames;
    byte reserved2[12];
    void* spriteData;
};
struct ModelLoader
{
    byte reserved0[0x68];
    void* models;
    size_t capacity;
    ptrdiff_t grow;
    int modelCount;
    void* lastModel;
    byte reserved1[0x70];
    byte brushResources[0x188];
};
struct ModelCache
{
    struct Methods
    {
        void* reserved[11];
        void (*Release)(ModelCache*, u16);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* reserved[46];
        void (*ReleaseSprite)(Game*, void*);
    }* methods;
};
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[124];
        void (*ReleaseBrushData)(MaterialSystem*);
    }* methods;
};
struct ModelRenderer
{
    struct Methods
    {
        void* reserved[31];
        void (*ClearInstances)(ModelRenderer*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[13];
        void (*Invalidate)(FileSystem*, const char*, const char*);
    }* methods;
};
struct KeySystem
{
    struct Methods
    {
        void* reserved[2];
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" Game* g_Game_14B37C3C0;
static Allocator* g_Allocator_14D40B538;
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" ModelRenderer* g_ModelRenderer_14D40B330;
extern "C" void* g_MapMaterialData_14B37DA68;
extern "C" byte g_MapLoadState_14B37D980[0xe8];
extern "C" FileSystem* g_FileSystem_14171A598;
extern "C" KeySystem g_Keys_141F105C0;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ClearBrushResources_14027B910(void*);
extern "C" void UnloadBrushModel_140255FC0(ModelLoader*, Model*);
extern "C" void ClearMapMaterialData_14024B750();
extern "C" void FreeMapMaterialData_14024BB50();
extern "C" void DestroyKeyValues_140473210(void*);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140256480 symbol=UnloadModel_140256480 status=cleaned name=CModelLoader__UnloadModel subsys=engine_core
extern "C" DECOMP_NOINLINE void UnloadModel_140256480(ModelLoader* loader, Model* model)
{
    switch (model->type)
    {
    case 1:
    {
        model->flags &= ~1u;
        model->brush->resource->methods->Release(model->brush->resource, -1);
        MaterialSystem* materials = g_Materials_14D40B378;
        model->brush->resource = nullptr;
        materials->methods->ReleaseBrushData(materials);
        {
            void* storage = loader->brushResources;
            if (storage)
                ClearBrushResources_14027B910(storage);
        }
        g_ModelRenderer_14D40B330->methods->ClearInstances(g_ModelRenderer_14D40B330);
        UnloadBrushModel_140255FC0(loader, model);
        if (g_MapMaterialData_14B37DA68)
        {
            ClearMapMaterialData_14024B750();
            FreeMapMaterialData_14024BB50();
            g_MapMaterialData_14B37DA68 = nullptr;
        }
        loader->lastModel = nullptr;
        loader->modelCount = 0;
        if (loader->grow >= 0)
        {
            if (loader->models)
            {
                Allocator* allocator = GetAllocator();
                allocator->methods->Free(allocator, loader->models);
                loader->models = nullptr;
            }
            loader->capacity = 0;
        }
        memset(loader->brushResources, 0, sizeof(loader->brushResources));
        memset(g_MapLoadState_14B37D980, 0, sizeof(g_MapLoadState_14B37D980));
        {
            char path[260];
            if (model->name != path)
            {
                CopyText_1411BD6D0(path, model->name, sizeof(path));
                path[sizeof(path) - 1] = 0;
            }
            g_FileSystem_14171A598->methods->Invalidate(g_FileSystem_14171A598, path, "GAME");
        }
        break;
    }
    case 2:
        model->flags &= ~1u;
        if (model->flags & 4)
        {
            if (model->sprite)
            {
                model->sprite->methods->Release(model->sprite);
                model->sprite = nullptr;
            }
            model->flags &= ~4u;
        }
        if (g_Game_14B37C3C0 && model->spriteData)
            g_Game_14B37C3C0->methods->ReleaseSprite(g_Game_14B37C3C0, model->spriteData);
        {
            void* data = model->spriteData;
            Allocator* allocator = GetAllocator();
            allocator->methods->Free(allocator, data);
        }
        model->spriteData = nullptr;
        model->spriteFrames = 0;
        break;
    case 3:
        model->flags &= ~1u;
        g_ModelCache_14D40B328->methods->Release(g_ModelCache_14D40B328, model->handle);
        model->type = 4;
        model->handle = 0xffff;
        break;
    }

    if (void* keyValues = model->keyValues)
    {
        DestroyKeyValues_140473210(keyValues);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, keyValues);
        model->keyValues = nullptr;
    }
    model->checkedFrame = 0;
}
