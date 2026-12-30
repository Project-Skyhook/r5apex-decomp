#include "tier0/platform.h"
#include <cstring>

struct AviBitmapInfo
{
    u32 size;
    s32 width, height;
    u16 planes, bitCount;
    u32 compression, imageSize;
    s32 xPelsPerMeter, yPelsPerMeter;
    u32 colorsUsed, colorsImportant;
    u32 color;
};

struct AviClip
{
    bool valid;
    byte pad01[3];
    int width, height;
    void* file;
    byte audioFormat[18];
    int frames, rate;
    void *video, *compressed, *audio, *bits;
    void *dc, *bitmap;
    AviBitmapInfo info;
    AviBitmapInfo *header;
    u16 prev, next;
    int reserved;
};
static_assert(offsetof(AviClip, header) == 0x98, "AVI bitmap info pointer");

// @decomp va=0x1402a9420 symbol=ResetClip_1402A9420 status=cleaned name=ResetClip subsys=engine_core
extern "C" DECOMP_NOINLINE void ResetClip_1402A9420(AviClip* self)
{
    memset(self->audioFormat, 0, sizeof(self->audioFormat));
    memset(&self->info, 0, sizeof(self->info));
    self->header = &self->info;
    self->valid = false;
    self->width = self->height = 0;
    self->file = nullptr;
    self->frames = 0;
    self->rate = 1;
    self->audio = self->compressed = self->video = nullptr;
    self->bitmap = self->dc = self->bits = nullptr;
    self->header->size = 40;
    self->header->planes = 1;
    self->header->bitCount = 24;
    self->header->compression = 0;
    self->header->xPelsPerMeter = 10000;
    self->header->yPelsPerMeter = 10000;
    self->header->colorsUsed = 0;
    self->header->colorsImportant = 0;
}

struct AviList
{
    AviClip *clips;
    s64 capacity, grow;
    u16 head, tail, freeHead, count;
};

struct AviSystem
{
    void *vtable;
    void *window;
    AviList list;
};

extern "C" __declspec(dllimport) unsigned long AVIStreamRelease(void *);
extern "C" __declspec(dllimport) unsigned long AVIFileRelease(void *);
extern "C" __declspec(dllimport) int DeleteObject(void *);
extern "C" __declspec(dllimport) int DeleteDC(void *);
extern "C" void UnlinkClip_1402AC740(AviList *, u16);

// @decomp va=0x1402abe90 symbol=CAvi_FinishAVI_1402ABE90 status=cleaned name=CAvi::FinishAVI subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_FinishAVI_1402ABE90(AviSystem *self, u16 index)
{
    if (index == 0xffff)
        return;

    AviList &list = self->list;
    AviClip &clip = list.clips[index];
    if (clip.video)
    {
        AVIStreamRelease(clip.video);
        clip.video = nullptr;
    }
    if (clip.compressed)
    {
        AVIStreamRelease(clip.compressed);
        clip.compressed = nullptr;
    }
    if (clip.audio)
    {
        AVIStreamRelease(clip.audio);
        clip.audio = nullptr;
    }
    if (clip.file)
    {
        AVIFileRelease(clip.file);
        clip.file = nullptr;
    }
    if (clip.bitmap)
        DeleteObject(clip.bitmap);
    if (clip.dc)
        DeleteDC(clip.dc);

    ResetClip_1402A9420(&clip);
    UnlinkClip_1402AC740(&list, index);
    list.clips[index].next = list.freeHead;
    list.freeHead = index;
}
