// @decomp-ltcg
#include <string.h>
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
extern "C" Object* Surface_14D40B3B0;
struct Panel
{
    void** methods;
    byte pad[0x204 - 8];
    int alpha;
    byte gap[0x2e8 - 0x208];
    byte caption[0x20];
    char file[260];
    char sound[64];
    byte spare[12];
    float delay, deadline;
    byte data[8];
    int mode, state, option;
    bool looping;
    byte unused[2];
    bool centered;
    byte reserved[2];
    bool skip, background;
    byte tail[12];
};
struct Clock { double realtime; };
extern "C" Object* Manager_14D40B358;
extern "C" Object* Root_14D4EC358;
extern "C" Object* Allocator_14D40B538;
extern "C" Clock* Globals_14171F448;
extern "C" int AudioMode_1655B9644;
extern "C" int AudioFlags_1655B9648;
extern "C" Object* InitMemory_140462930();
extern "C" Panel* Construct_1407508C0(void*, int, int, int, int);
extern "C" void Assign_14047FA30(void*, const char*, size_t);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" bool Load_140750FF0(Panel*, const char*);
extern "C" void Audio_14095B480(const char*);
extern "C" void Start_140956660(int);
}

// @decomp va=0x140751e80 symbol=OpenMovie_140751E80 status=cleaned name=OpenMovie subsys=client_entities
extern "C" DECOMP_NOINLINE bool OpenMovie_140751E80(int x, int y, int height, int width,
    const char* file, const char* caption, const char* sound, int mode, int option,
    float delay, bool looping, bool centered, int, bool skip, bool background)
{
    Object* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = InitMemory_140462930();
    void* memory = Call<8, void*>(allocator, sizeof(Panel));
    Panel* self = memory ? Construct_1407508C0(memory, x, y, width, height) : nullptr;
    if (!self)
        return false;
    self->mode = mode;
    self->centered = centered;
    if (caption && *caption)
    {
        auto* text = self->caption;
        Assign_14047FA30(text, caption, caption ? strlen(caption) + 1 : 0);
    }

    self->looping = looping;
    self->option = option;
    self->background = background;
    if (file)
        Format_14047CBE0(self->file, 260, "%s", file);
    if (sound)
        Format_14047CBE0(self->sound, 64, "%s", sound);
    if (skip)
        self->skip = true;
    if (!Load_140750FF0(self, file))
    {
        Call<0x128, void>(self, 1);
        return false;
    }

    auto* clock = Globals_14171F448;
    self->delay = delay;
    self->deadline = float(delay + clock->realtime);
    self->alpha = 0;
    Call<0x130, void>(self, true);
    Call<0x1f0, void>(self, true);
    Object* surface = Surface_14D40B3B0;
    auto** methods = surface->methods;
    using SetPanel = void (*)(Object*, void*, bool);
    reinterpret_cast<SetPanel>(methods[0x1d8 / 8])(surface, Call<0, void*>(self), false);
    void* root = Call<8, void*>(Root_14D4EC358, 7);
    void* handle = Call<0, void*>(self);
    Object* manager = Manager_14D40B358;
    auto** ops = manager->methods;
    using GetZ = int (*)(Object*, void*);
    using SetZ = void (*)(Object*, void*, int);
    reinterpret_cast<SetZ>(ops[0x88 / 8])(manager, handle,
        reinterpret_cast<GetZ>(ops[0x90 / 8])(manager, root) - 1);
    if (self->sound[0])
    {
        AudioMode_1655B9644 = 2;
        AudioFlags_1655B9648 = 8;
        Audio_14095B480(self->sound);
        Start_140956660(1);
    }
    return true;
}
