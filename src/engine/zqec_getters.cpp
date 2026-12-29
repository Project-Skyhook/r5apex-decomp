// Engine movie playback: CBik and CAvi track, dimension, frame, and rate accessors.
#include "tier0/platform.h"

namespace
{
struct Movie
{
    byte pad[0x3c];
    int x, y, width, height;
    byte pad2[0x90];
    int rate, frames;
    byte pad3[0x15];
    bool active;
};

struct Avi
{
    byte pad[0x40];
    int rate, frames;
};

template <typename T>
struct Entry
{
    T *object;
    u64 links;
};

struct MovieSystem
{
    void *vtable;
    Entry<Movie> *entries;
};

struct AviSystem
{
    byte pad[0x40];
    Entry<Avi> *entries;
};
}

struct MovieTrack
{
    byte pad[0x1c0];
    int value;
    byte pad2[0x5ec];
};

// @decomp va=0x1402b1c00 symbol=MovieTrackValue_1402B1C00 status=cleaned name=CBik::GetTrackValue subsys=engine_core
extern "C" NOINLINE int MovieTrackValue_1402B1C00(MovieTrack *tracks, byte index)
{
    return tracks[index].value;
}

// @decomp va=0x1402b1e30 symbol=Read_x_1402B1E30 status=cleaned name=CBik::GetX subsys=engine_core
extern "C" NOINLINE int Read_x_1402B1E30(MovieSystem *self, u16 index)
{
    return self->entries[index].object->x;
}

// @decomp va=0x1402b1e50 symbol=Read_y_1402B1E50 status=cleaned name=CBik::GetY subsys=engine_core
extern "C" NOINLINE int Read_y_1402B1E50(MovieSystem *self, u16 index)
{
    return self->entries[index].object->y;
}

// @decomp va=0x1402b1e70 symbol=Read_width_1402B1E70 status=cleaned name=CBik::GetWidth subsys=engine_core
extern "C" NOINLINE int Read_width_1402B1E70(MovieSystem *self, u16 index)
{
    return self->entries[index].object->width;
}

// @decomp va=0x1402b1e90 symbol=Read_height_1402B1E90 status=cleaned name=CBik::GetHeight subsys=engine_core
extern "C" NOINLINE int Read_height_1402B1E90(MovieSystem *self, u16 index)
{
    return self->entries[index].object->height;
}

// @decomp va=0x1402b1fb0 symbol=Read_rate_1402B1FB0 status=cleaned name=CBik::GetFrameRate subsys=engine_core
extern "C" NOINLINE int Read_rate_1402B1FB0(MovieSystem *self, u16 index)
{
    if (index == 0xffff)
        return -1;
    return self->entries[index].object->rate;
}

// @decomp va=0x1402b1fe0 symbol=Read_frames_1402B1FE0 status=cleaned name=CBik::GetFrameCount subsys=engine_core
extern "C" NOINLINE int Read_frames_1402B1FE0(MovieSystem *self, u16 index)
{
    if (index == 0xffff)
        return -1;
    return self->entries[index].object->frames;
}

// @decomp va=0x1402b2380 symbol=Read_active_1402B2380 status=cleaned name=CBik::IsActive subsys=engine_core
extern "C" NOINLINE bool Read_active_1402B2380(MovieSystem *self, u16 index)
{
    if (index == 0xffff)
        return false;
    return self->entries[index].object->active;
}

// @decomp va=0x1402ac690 symbol=Read_rate_1402AC690 status=cleaned name=CAvi::GetFrameRate subsys=engine_core
extern "C" NOINLINE int Read_rate_1402AC690(AviSystem *self, u16 index)
{
    if (index != 0xffff)
        return self->entries[index].object->rate;
    return 1;
}

// @decomp va=0x1402ac6c0 symbol=Read_frames_1402AC6C0 status=cleaned name=CAvi::GetFrameCount subsys=engine_core
extern "C" NOINLINE int Read_frames_1402AC6C0(AviSystem *self, u16 index)
{
    if (index != 0xffff)
        return self->entries[index].object->frames;
    return 1;
}

