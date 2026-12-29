// Source Engine: Removes a movie asset entry from the Bink asset list and frees storage.
#include "tier0/platform.h"
#include <string.h>
struct MovieAllocator
{
    struct VTable
    {
        void *pad[5];
        void (*Free)(MovieAllocator *, void *);
    } *vtable;
};

extern MovieAllocator *g_Allocator_14D40B538;
extern "C" MovieAllocator *GetAllocator_140462930();

struct AssetStorage
{
    void *data;
    s64 capacity, grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            auto *allocator = g_Allocator_14D40B538;
            auto *storage = data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                storage = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable->Free(allocator, storage);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct MovieAsset
{
    AssetStorage path;
    s64 length;
    AssetStorage buffer;
    byte pad[64];
};

struct AssetList
{
    MovieAsset *assets;
    s64 capacity, grow;
    int count;
};

// @decomp va=0x1402b2fb0 symbol=RemoveMovieAsset_1402B2FB0 status=cleaned name=RemoveMovieAsset subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveMovieAsset_1402B2FB0(AssetList *self, int index)
{
    MovieAsset &asset = self->assets[index];
    asset.buffer.Purge();
    asset.length = 0;
    asset.path.Purge();

    s64 remaining = self->count - index - 1;
    if (remaining > 0)
        memmove(&self->assets[index], &self->assets[index + 1], remaining * sizeof(MovieAsset));
    --self->count;
}
