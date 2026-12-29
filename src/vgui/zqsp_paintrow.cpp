#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
        void* gap[6];
        void (*GetAbsPos)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Surface
{
    struct Methods
    {
        void* pad[13];
        void (*SetColor)(Surface*, u32);
        void* gap[2];
        void (*FillRect)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* Surface_14D40B3B0;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x810 - 0x8];
        int (*Count)(Panel*, int);
        byte pad818[0x828 - 0x818];
        int (*Flags)(Panel*, int, int);
        byte pad830[0x838 - 0x830];
        Panel* (*GetChild)(Panel*, int);
    }* methods;
    byte pad[0x310 - 8];
    int absX, absY;
    int reserved;
    int id;
    u32 color;
    Panel* owner;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetAbsPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetAbsPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE int Width() { int w, h; GetSize(w, h); return w; }
};
extern "C" void BasePaint_1404ABBC0(Panel*);
}

// @decomp va=0x1404e63b0 symbol=PaintRow_1404E63B0 status=cleaned name=PaintRow subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintRow_1404E63B0(Panel* self)
{
    BasePaint_1404ABBC0(self);
    int x, y, w, h;
    self->GetPos(x, y);
    self->GetSize(w, h);
    y = h - 2;
    Surface_14D40B3B0->methods->SetColor(Surface_14D40B3B0, self->color);
    auto* surface = Surface_14D40B3B0;
    surface->methods->FillRect(surface, 1, y, self->Width() - 2, y + 1);

    int count = self->owner->methods->Count(self->owner, self->id);
    for (int i = 0; i < count; ++i)
    {
        auto* child = self->methods->GetChild(self, i);
        if (child && !(self->owner->methods->Flags(self->owner, self->id, i) & 1))
        {
            int ax, ay;
            self->GetAbsPos(ax, ay);
            child->absX = ax;
            child->absY = ay;
        }
    }
}
