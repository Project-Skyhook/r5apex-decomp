// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Movie { char name[256]; int frame; u32 flags; };
struct Pixel { u8 rgb[3]; };
struct Rect { int x, y, width, height; };
struct Format { const char* name; u8 bytes; byte pad[6]; byte flags; };
extern "C"
{
extern bool Disabled_14B37D96A;
extern void (*Enter_1412969C0)(void*);
extern void (*Leave_1412969B0)(void*);
extern byte Lock_15FA75EB8[];
extern byte Commands_15FA82B10[];
extern Object* Materials_14D40B378;
extern Object* Surface_14D40B340;
extern Object* Allocator_14D40B538;
extern Object* Writer_14C119A60;
extern u16 Stream_14171A088;
extern Format Formats_141716900[];
void Command_14046EDF0(void*, const char*, int, s64);
Object* CreateAllocator_140462930();
void Error_140295820(const char*, ...);
const char* Format_140210860(const char*, ...);
void Save_14027FAC0(Movie*, bool, const char*, int, int, Pixel*);
int Size_1401BFCD0(int, int, int, int, int, int);
void* Clear_14119FFD0(void*, int, size_t);
}
static FORCEINLINE Object* GetAllocator()
{
    if (!Allocator_14D40B538)
        Allocator_14D40B538 = CreateAllocator_140462930();
    return Allocator_14D40B538;
}

static DECOMP_NOINLINE void Capture_140280490(void*, int, int, int width, int height, Pixel* pixels, int format)
{
    if (Disabled_14B37D96A)
    {
        int bytes = Size_1401BFCD0(width, height, 1, 1, format, 0);
        Clear_14119FFD0(pixels, 0, bytes);
        return;
    }
    bool drawing = Call<0x60, bool>(Surface_14D40B340);
    if (drawing)
        Call<0x258, void>(Materials_14D40B378);
    auto* context = Call<0x3f0, Object*>(Materials_14D40B378);
    Rect rect = {0, 0, width, height};
    const auto& info = Formats_141716900[s64(format) + 1];
    int bytes = (info.flags & 1) ? 0 : info.bytes;
    Call<0x418, void>(context, &rect, &rect, pixels, format, width * bytes);
    if (drawing)
        Call<0x258, void>(Materials_14D40B378);
    Call<8, void>(context);
}
}

// Keep the general pixel-format path available alongside the movie writer.
extern "C" __declspec(dllexport) DECOMP_NOINLINE void MovieFrame_CapturePixels(void* self, int x, int y, int width, int height, Pixel* pixels, int format)
{
    Capture_140280490(self, x, y, width, height, pixels, format);
}

struct MovieAllocation {};
FORCEINLINE void* operator new[](size_t bytes, MovieAllocation)
{
    return Call<8, void*>(GetAllocator(), bytes);
}

// @decomp va=0x14027fc30 symbol=MovieFrame_14027FC30 status=cleaned name=MovieFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void MovieFrame_14027FC30(void* self, Movie* movie)
{
    int frame = movie->frame;
    if (Disabled_14B37D96A)
        return;
    if (!movie->name[0])
    {
        Enter_1412969C0(Lock_15FA75EB8);
        Command_14046EDF0(Commands_15FA82B10, "endmovie\n", 0, -1);
        Leave_1412969B0(Lock_15FA75EB8);
        return;
    }
    int width;
    // The unused receiver home slot holds the height returned by the materials interface.
    int& height = *reinterpret_cast<int*>(&self);
    Call<0x1c8, void>(Materials_14D40B378, &width, &height);
    Pixel* pixels = new (MovieAllocation{}) Pixel[_mm_cvtsi128_si32(_mm_cvtsi32_si128(width)) * height];
    if (!pixels)
        Error_140295820("Couldn't allocate bitmap header to snapshot.\n");
    Capture_140280490(nullptr, 0, 0, width, height, pixels, 3);
    if (reinterpret_cast<const u8*>(&movie->flags)[0] & 1)
        Save_14027FAC0(movie, false, Format_140210860("%s%04d.tga", movie->name, frame), width, height, pixels);
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(movie->flags >> 4)) & 1)
        Save_14027FAC0(movie, true, Format_140210860("%s%04d.jpg", movie->name, frame), width, height, pixels);
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(movie->flags >> 1)) & 1)
        Call<0x60, void>(Writer_14C119A60, Stream_14171A088, pixels);
    auto* alloc = GetAllocator();
    auto* methods = alloc->methods;
    auto* base = reinterpret_cast<Object*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(alloc))));
    reinterpret_cast<void (*)(Object*, void*)>(methods[5])(base, reinterpret_cast<Pixel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(pixels)))));
}
