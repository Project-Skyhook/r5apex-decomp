#include "tier0/platform.h"

namespace
{
struct Resource
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(Resource*);
    }* methods;
};

extern "C" void* g_RenderSystem_14D40B378;
extern "C" void* g_RenderOwnerMethods_141425EF0[];

struct ResourceRef
{
    Resource* resource;
    bool borrowed;

    FORCEINLINE void Release()
    {
        if (resource && g_RenderSystem_14D40B378)
        {
            if (!borrowed)
                resource->methods->Release(resource);
            resource = nullptr;
        }
    }
};

struct RenderOwner
{
    void** methods;
    byte pad[0x1a93e0];
    ResourceRef first, second;
    byte reserved[0x98];
    ResourceRef third;
};
}

// @decomp va=0x1407349c0 symbol=ReleaseResources_1407349C0 status=cleaned name=ReleaseResources subsys=client_entities
extern "C" void ReleaseResources_1407349C0(RenderOwner* self)
{
    self->methods = g_RenderOwnerMethods_141425EF0;
    self->third.Release();
    self->second.Release();
    self->first.Release();
}
