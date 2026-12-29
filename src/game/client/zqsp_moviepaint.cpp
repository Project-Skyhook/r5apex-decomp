// @decomp-flags /fp:precise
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
extern "C" Object* Manager_14D40B358;
extern "C" Object* Video_14D40B2F0;
struct Panel
{
    void** methods;
    byte pad[0x2e0 - 8];
    float u0, v0, u1, v1;
    int reserved;
    int width, height;
    byte spare;
    bool centered;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        auto** ops = m->methods;
        using SizeFn = void (*)(Object*, void*, int*, int*);
        reinterpret_cast<SizeFn>(ops[0x60 / 8])(m, Call<0, void*>(this), &w, &h);
    }

};
extern "C" void Update_14092C890(Panel*, u16);
extern "C" void Draw_14092CC40(void*, float, float, float, float, float, float, float, float);
extern "C" void Execute_1409507E0(void*);
struct Queue
{
    void* methods;
    byte* buffer;
    unsigned offset;
};
struct Command
{
    decltype(&Draw_14092CC40) fn;
    void* texture;
    float x0, y0, x1, y1, u0, v0, u1, v1;
};
extern "C" int (*Queued_14C1DF2F8)();
extern "C" Queue* (*Reserve_14C1DF318)(void (*)(void*), unsigned, int);
extern "C" void (*Commit_14C1DF328)(unsigned);
}

// @decomp va=0x14092cea0 symbol=PaintMovie_14092CEA0 status=cleaned name=PaintMovie subsys=client_entities
extern "C" DECOMP_NOINLINE bool PaintMovie_14092CEA0(Panel* self, u16 movie)
{
    if (movie == 0xffff)
        return false;
    if (self->u1 == 0.f || self->v1 == 0.f)
        Update_14092C890(self, movie);
    if (!Video_14D40B2F0)
        return false;
    if (Call<0x118, bool>(Video_14D40B2F0, movie) && !Call<0xe8, bool>(Video_14D40B2F0, movie))
        return false;
    if (Video_14D40B2F0)
    {
        int y = 0;
        int w1, h1, w2, h2;
        self->GetSize(w1, h1);
        int width = w1;
        self->GetSize(w2, h2);
        int height = h2;
        if (self->centered && (self->width != width || self->height != height))
        {
            y = (height - self->height) / 2;
            Call<0x70, void>(Surface_14D40B3B0, 0, 0, 0, 255);
            Call<0x80, void>(Surface_14D40B3B0, 0, 0, width, height);
        }

        void* texture = Call<0x120, void*>(Video_14D40B2F0, movie);
        float x0 = 0.f;
        float x1 = float(self->width - 1);
        float y0 = float(y);
        float y1 = float(y + self->height - 1);
        float u0 = self->u0, v0 = self->v0;
        float u1 = self->u1 - 1.f / width, v1 = self->v1 - 1.f / height;
        if (Queued_14C1DF2F8())
        {
            Queue* queue = Reserve_14C1DF318(Execute_1409507E0, sizeof(Command), 7);
            Command* cmd = reinterpret_cast<Command*>(queue->buffer + queue->offset);
            cmd->fn = Draw_14092CC40;
            cmd->texture = texture;
            cmd->x0 = x0;
            cmd->y0 = y0;
            cmd->x1 = x1;
            cmd->y1 = y1;
            cmd->u0 = u0;
            cmd->v0 = v0;
            cmd->u1 = u1;
            cmd->v1 = v1;
            Commit_14C1DF328(sizeof(Command));
        }
        else
            Draw_14092CC40(texture, x0, y0, x1, y1, u0, v0, u1, v1);
        return true;
    }
    return false;
}
