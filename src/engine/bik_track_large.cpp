// Source Engine: Selects an active audio/video track slot for a Bink movie instance.
#include "tier0/platform.h"

struct Track
{
    unsigned slot;
    char pad[12];
    void *stream, *sample, *decoder, *buffer;
};

struct TrackEntry
{
    Track *track;
    u64 links;
};

struct MovieSystem
{
    byte pad[0x38];
    TrackEntry *tracks;
};

struct TrackProvider
{
    struct VTable
    {
        void *pad[32];
        void (*Get)(TrackProvider *, int, void **, void **, void **, void **);
    } *vtable;
};

extern TrackProvider *g_Provider_14D40B2F0;
extern "C" void InitTrack_1402AF030(Track *);

// @decomp va=0x1402b0eb0 symbol=CBik_SetTrack_1402B0EB0 status=cleaned name=CBik::vfunc_13 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_SetTrack_1402B0EB0(MovieSystem *self, u16 index, u16 slot)
{
    if (index == 0xffff || slot >= 10)
        return false;

    Track *track = self->tracks[index].track;
    auto *provider = g_Provider_14D40B2F0;
    if (provider)
    {
        track->slot = slot;
        provider->vtable->Get(provider, slot, &track->stream, &track->sample, &track->decoder, &track->buffer);
        InitTrack_1402AF030(self->tracks[index].track);
        return true;
    }
    return false;
}
