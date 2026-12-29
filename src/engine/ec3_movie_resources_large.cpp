// Source Engine engine: Movie_ReleaseResources implementation.
#include "tier0/platform.h"

namespace
{

struct Material
{
    struct VTable
    {
        void *pad[13];
        void (*Release)(Material *);
        void* slots[77];
        void (*DeleteIfUnreferenced)(Material *);
    } *vtable;
};

struct Texture
{
    struct VTable
    {
        void *pad[15];
        void (*Release)(Texture *, int);
        void (*SetRegenerator)(Texture *, void *, bool);
        void *pad2[13];
        void (*DeleteIfUnreferenced)(Texture *);
    } *vtable;
};


struct MovieResources
{
    Material* material;
    bool borrowed;
    Texture* textures[4];
};

extern "C" void* g_MaterialSystem_14D40B378;

static FORCEINLINE void ClearTexture(Texture*& texture)
{
    if (!texture)
        return;
    texture->vtable->SetRegenerator(texture, nullptr, true);
    if (texture && g_MaterialSystem_14D40B378)
    {
        texture->vtable->Release(texture, -1);
        texture->vtable->DeleteIfUnreferenced(texture);
        texture = nullptr;
    }
}
}

// @decomp va=0x1402aebf0 symbol=Movie_ReleaseResources status=cleaned name=Movie_ReleaseResources subsys=engine_core
extern "C" DECOMP_NOINLINE void Movie_ReleaseResources(MovieResources* movie)
{
    if (movie->material && g_MaterialSystem_14D40B378)
    {
        if (!movie->borrowed)
        {
            movie->material->vtable->Release(movie->material);
            movie->material->vtable->DeleteIfUnreferenced(movie->material);
        }
        movie->material = nullptr;
    }
    ClearTexture(movie->textures[0]);
    ClearTexture(movie->textures[1]);
    ClearTexture(movie->textures[2]);
    ClearTexture(movie->textures[3]);
}
