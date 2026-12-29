#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyClientShadowManager.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct ShadowTexture
{
    struct Methods
    {
        void* reserved[15];
        void (*ChangeReferences)(ShadowTexture*, int);
        void* reserved80[14];
        void (*DeleteIfUnused)(ShadowTexture*);
    }* methods;
};
struct VectorStorage
{
    void* data;
    s64 capacity;
    s64 growSize;
};
struct ClientShadowManager
{
    void** methods;
    byte reserved08[8];
    ShadowTexture* fallback;
    ShadowTexture* primary[16];
    byte reserved98[0x20];
    ShadowTexture* secondary[32];
    ShadowTexture* depth;
    ShadowTexture* color;
    byte reserved1C8[8];
    VectorStorage updates;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void* g_MaterialSystem_14D40B378;
extern "C" void* g_ClientGameSystemVTable_1413EA028[];
extern "C" void ClearUpdates_1406B3480(VectorStorage*);
extern "C" void DestroyClientGameSystem_14083B410(ClientShadowManager*);

FORCEINLINE void ReleaseTexture(ShadowTexture*& material, int change = -1)
{
    if (material && g_MaterialSystem_14D40B378)
    {
        material->methods->ChangeReferences(material, change);
        material->methods->DeleteIfUnused(material);
        material = nullptr;
    }
}
}

// @decomp va=0x1405cf100 symbol=DestroyClientShadowManager_1405CF100 status=cleaned name=DestroyClientShadowManager subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientShadowManager_1405CF100(ClientShadowManager* owner)
{
    VectorStorage& storage = owner->updates;
    ClearUpdates_1406B3480(&storage);
    if (storage.growSize >= 0)
    {
        void* data = storage.data;
        if (data)
        {
            Allocator* allocator = g_pMemAlloc;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                data = storage.data;
                g_pMemAlloc = allocator;
            }
            allocator->methods->Free(allocator, data);
            storage.data = nullptr;
        }
        storage.capacity = 0;
    }

    ReleaseTexture(owner->color);
    ReleaseTexture(owner->depth);
    s64 remaining = 32;
    ShadowTexture** material = owner->secondary + remaining;
    do
    {
        --material;
        --remaining;
        ReleaseTexture(*material);
    } while (remaining);

    remaining = 16;
    material = owner->primary + remaining;
    do
    {
        --material;
        --remaining;
        ReleaseTexture(*material);
    } while (remaining);

    ReleaseTexture(owner->fallback, static_cast<int>(remaining) - 1);
    owner->methods = g_ClientGameSystemVTable_1413EA028;
    DestroyClientGameSystem_14083B410(owner);
}
