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
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x778 - 0x8];
        void (*SetValue)(Panel*, int);
        int (*GetValue)(Panel*);
        byte pad788[0x8d0 - 0x788];
        void (*UpdateFirst)(Panel*);
        void (*UpdateLast)(Panel*);
    }* methods;
    byte pad[0x2e8 - 8];
    Panel** items;
    byte gap[0x10];
    int count;
    byte reserved[0x388 - 0x304];
    Panel* viewport;
    void* unused;
    Panel* scroll;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetBounds(int& x, int& y, int& w, int& h)
    {
        GetPos(x, y);
        GetSize(w, h);
    }
};
extern "C" int FirstVisible_140943590(Panel*, bool);
extern "C" int LastVisible_140943710(Panel*, bool);
}

// @decomp va=0x140942170 symbol=ScrollTo_140942170 status=cleaned name=ScrollTo subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ScrollTo_140942170(Panel* self, u16 index)
{
    if (index >= self->count)
        return;

    int x, y, w, h, vx, vy, vw, vh;
    self->items[index]->GetBounds(x, y, w, h);
    self->viewport->GetBounds(vx, vy, vw, vh);
    int first = FirstVisible_140943590(self, false);
    int last = LastVisible_140943710(self, false);
    int delta;
    if (index > first)
    {
        if (index < last)
            return;
        delta = y - vh + h;
        int px, py;
        self->items[0]->GetPos(px, py);
        delta = py - delta > 0 ? py : delta;
    }
    else
        delta = y;

    self->scroll->methods->SetValue(self->scroll,
        self->scroll->methods->GetValue(self->scroll) + delta);
    for (int i = 0; i < self->count; ++i)
    {
        int px, py;
        self->items[i]->GetPos(px, py);
        self->items[i]->SetPos(px, py - delta);
    }
    self->methods->UpdateFirst(self);
    self->methods->UpdateLast(self);
}
