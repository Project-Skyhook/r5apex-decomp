// Source Engine: Finalizes and closes an active AVI clip slot in CAvi.
#include "tier0/platform.h"

struct AviClip
{
    byte pad[16];
    void *file;
    byte pad2[32];
    void *video, *compressed, *audio;
    byte pad3[8];
    void *dc, *bitmap;
    byte pad4[56];
    u16 prev, next;
    int reserved;
};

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
extern "C" void ResetClip_1402A9420(AviClip *);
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
