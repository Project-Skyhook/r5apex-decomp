// Source Engine: Retrieves normalized texture coordinate ranges for a Bink video slot.
#include "tier0/platform.h"
#include <windows.h>
#include <intrin.h>

struct VideoLockGuard
{
    CRITICAL_SECTION *lock;
    VideoLockGuard(CRITICAL_SECTION *p) : lock(p) { EnterCriticalSection(lock); }
    ~VideoLockGuard() { LeaveCriticalSection(lock); }
};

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
    byte pad[0x10];
    Texture *texture;
    byte pad2[0xbc];
    int width, height;
    byte pad3[0x8c];
    CRITICAL_SECTION lock;
};

struct VideoEntry
{
    Video *video;
    u64 links;
};

struct VideoSystem
{
    void *vtable;
    VideoEntry *entries;
};

// @decomp va=0x1402b1cf0 symbol=CBik_GetTexCoordRange_1402B1CF0 status=cleaned name=CBik::vfunc_37 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_GetTexCoordRange_1402B1CF0(VideoSystem *self, u16 index, float *u, float *v)
{
    if (index != 0xffff)
    {
        Video *video = self->entries[index].video;
        VideoLockGuard guard(&video->lock);
        if (!video->texture)
        {
            *u = *v = 1.0f;
            return;
        }

        int width = video->texture->vtable->Width(video->texture);
        int height = video->texture->vtable->Height(video->texture);
        *u = width ? float(video->width) / width : 0.0f;
        _ReadWriteBarrier();
        *v = height ? float(video->height) / height : 0.0f;
    }
    else
        *u = *v = 1.0f;
}
