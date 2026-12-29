// Source Engine: Destroys a Bink movie instance, deleting locks and releasing materials/textures.

#include "tier0/platform.h"
#include <windows.h>

struct Material
{
    struct VTable
    {
        void *pad[13];
        void (*Release)(Material *);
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


struct PlaneRegenerator
{
    void *vtable;
    byte data[16];
};

struct Movie
{
    Material *material;
    bool borrowed;
    Texture *textures[4];
    byte pad[0xd0];
    PlaneRegenerator regenerators[4];
    byte reserved[8];
    CRITICAL_SECTION videoLock;
    CRITICAL_SECTION audioLock;
    byte tail[8];
};

extern void *g_MaterialSystem_14D40B378;
extern void *g_RegeneratorVTable_14133C6D8[];
extern "C" void SizedDelete_14117FCF0(void *, size_t);

static FORCEINLINE void ReleaseMovieTexture(Texture *&texture)
{
    if (texture && g_MaterialSystem_14D40B378)
    {
        texture->vtable->Release(texture, -1);
        texture->vtable->DeleteIfUnreferenced(texture);
        texture = nullptr;
    }
}

// @decomp va=0x1402adad0 symbol=Movie_Destroy_1402ADAD0 status=cleaned name=Movie_Destroy_1402ADAD0 subsys=engine_core
extern "C" DECOMP_NOINLINE Movie * Movie_Destroy_1402ADAD0(Movie *movie)
{
    DeleteCriticalSection(&movie->audioLock);
    DeleteCriticalSection(&movie->videoLock);
    movie->regenerators[3].vtable = g_RegeneratorVTable_14133C6D8;
    movie->regenerators[2].vtable = g_RegeneratorVTable_14133C6D8;
    movie->regenerators[1].vtable = g_RegeneratorVTable_14133C6D8;
    movie->regenerators[0].vtable = g_RegeneratorVTable_14133C6D8;
    ReleaseMovieTexture(movie->textures[3]);
    ReleaseMovieTexture(movie->textures[2]);
    ReleaseMovieTexture(movie->textures[1]);
    ReleaseMovieTexture(movie->textures[0]);
    if (movie->material && g_MaterialSystem_14D40B378)
    {
        if (!movie->borrowed)
            movie->material->vtable->Release(movie->material);
        movie->material = nullptr;
    }
    SizedDelete_14117FCF0(movie, sizeof(Movie));
    return movie;
}
