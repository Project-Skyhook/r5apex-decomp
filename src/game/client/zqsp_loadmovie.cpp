// @decomp-flags /fp:precise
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
struct Subtitles
{
    void** methods;
    byte pad[0x284 - 8];
    float time;
    byte spare[0x41c - 0x288];
    bool ready;
};
struct Movie
{
    byte pad[0x2d4];
    u16 handle;
    void* material;
    int height, width;
    byte data[0x40c - 0x2e8];
    char sound[64];
    float u, v, started;
    byte gap[0x474 - 0x458];
    bool loop;
    byte spare[2];
    bool centered, extra, playing, captions;
    int frame;
    Subtitles* subtitles;
};
struct Variable { byte pad[0x6c]; int value; };
struct Clock { double realtime; };
struct Display { byte pad[12]; float pixelAspect, correction; };
extern "C"
{
extern Object* Allocator_14D40B538;
extern Object* Player_14C119A68;
extern Object* Video_14D40B2F0;
extern Object* System_14D40B378;
extern Variable* Option_1422E01B8;
extern Variable* Subtitles_1422E0EE8;
extern Variable* Force_160695998;
extern Clock* Globals_14171F448;
Object* InitMemory_140462930();
int Format_14047CBE0(char*, int, const char*, ...);
int Width_1404C8C90(Movie*);
int Height_1404C8D40(Movie*);
Subtitles* Init_1407465E0(void*, Movie*, const char*, int, bool);
double Time_140466C00();
}

static FORCEINLINE int CaptionSetting()
{
    auto setting = _mm_cvtsi64_si128((s64)Subtitles_1422E0EE8);
    return reinterpret_cast<Variable*>(_mm_cvtsi128_si64(setting))->value;
}
}

// @decomp va=0x140750ff0 symbol=LoadMovie_140750FF0 status=cleaned name=MoviePanel::Load subsys=client_entities
extern "C" DECOMP_NOINLINE bool LoadMovie_140750FF0(Movie* self, const char* file)
{
    if (!file || !*file)
        return false;
    if (self->handle != 0xffff)
    {
        Call<0x48, void>(Player_14C119A68, self->handle);
        self->handle = 0xffff;
        self->material = nullptr;
    }

    int flags = (self->loop ? 1 : 0) | (self->sound[0] ? 8 : 0);
    if ((Option_1422E01B8->value && self->centered) || self->extra)
        flags |= 2;
    char name[260];
    Format_14047CBE0(name, 260, "VideoBIKMaterial%i", Call<0x200, int>(Video_14D40B2F0));
    self->handle = Call<0x40, u16>(Player_14C119A68, name, file, "GAME", flags);
    if (self->handle == 0xffff)
        return false;
    Object* player = Player_14C119A68;
    self->playing = true;
    self->frame = 0;
    int width, height;
    Call<0x130, void>(player, self->handle, &width, &height);
    Call<0x128, void>(Player_14C119A68, self->handle, &self->u, &self->v);
    void* texture = Call<0x120, void*>(Player_14C119A68, self->handle);
    Object* system = System_14D40B378;
    self->material = texture;
    Display* display = Call<0x1d8, Display*>(system);
    float screen = float(Width_1404C8C90(self)) / Height_1404C8D40(self) * display->pixelAspect;
    float movie = float(width) / height;
    int drawHeight;
    if (movie > screen)
    {
        self->width = Width_1404C8C90(self);
        drawHeight = int(Width_1404C8C90(self) / display->correction / movie);
        self->height = drawHeight;
    }
    else
    {
        self->width = screen > movie ? int(Height_1404C8D40(self) * movie * display->correction) : Width_1404C8C90(self);
        drawHeight = Height_1404C8D40(self);
        self->height = drawHeight;
    }

    if (!self->centered && (self->captions || CaptionSetting() || Force_160695998->value > 0))
    {
        if (self->subtitles)
            Call<0x128, void>(self->subtitles, 1);
        Object* allocator = Allocator_14D40B538;
        if (!allocator)
            Allocator_14D40B538 = allocator = InitMemory_140462930();
        void* memory = Call<8, void*>(allocator, sizeof(Subtitles));
        Subtitles* subtitles = memory ? Init_1407465E0(memory, self, file, drawHeight, self->captions) : nullptr;
        self->subtitles = subtitles;
        if (subtitles->ready)
            subtitles->time = float(Time_140466C00());
    }
    self->started = float(Globals_14171F448->realtime);
    return true;
}
