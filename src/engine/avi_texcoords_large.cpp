// Source Engine: Retrieves normalized texture coordinate ranges for an AVI clip.
#include "tier0/platform.h"

struct Texture
{
    struct VTable
    {
        void *pad[3];
        int (*Width)(Texture *);
        int (*Height)(Texture *);
    } *vtable;
};

struct Video
{
    byte pad[0x18];
    Texture *texture;
    byte pad2[0x18];
    int width, height;
};

struct VideoEntry
{
    Video *video;
    u64 links;
};

struct VideoSystem
{
    byte pad[0x40];
    VideoEntry *entries;
};

// @decomp va=0x1402ac560 symbol=CAvi_GetTexCoordRange_1402AC560 status=cleaned name=CAvi::GetTexCoordRange subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_GetTexCoordRange_1402AC560(VideoSystem *self, u16 index, float *u, volatile float *v)
{
    if (index != 0xffff)
    {
        Video *video = self->entries[index].video;
        if (!video->texture)
        {
            *u = *v = 1.0f;
            return;
        }

        int width = video->texture->vtable->Width(video->texture);
        int height = video->texture->vtable->Height(video->texture);
        if (width)
            *u = float(video->width) / width;
        else
            *u = 0;
        if (height)
            *v = float(video->height) / height;
        else
            *v = 0;
    }
    else
        *u = *v = 1.0f;
}
