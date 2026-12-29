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
struct Entity
{
    byte pad[0xb43];
    bool stretch;
};
struct Entry
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Entry Entries_141F33F58[];
struct Handle
{
    u32 value;
    FORCEINLINE Entity* Get() const
    {
        if (value == 0xffffffff)
            return nullptr;
        Entry& entry = Entries_141F33F58[value & 0xffff];
        if (entry.serial == (value >> 16))
            return entry.entity;
        return nullptr;
    }
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte padding[0x2fc - 8];
    Handle target;
    int reserved;
    int height, width;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
}

// @decomp va=0x14074faa0 symbol=FitImage_14074FAA0 status=cleaned name=FitImage subsys=client_entities
extern "C" DECOMP_NOINLINE void FitImage_14074FAA0(Panel* __restrict self, int imageWidth, int imageHeight)
{
    // Each dimension query writes a separate pair of measurements.
    struct Scratch { int a, b, c, d; } m;
    int w, h;
    auto target = self->target;
    if (target.Get() && target.Get()->stretch)
    {
        self->width = self->Width(w, m.a);
        self->height = self->Height(m.b, h);
        return;
    }

    float panelAspect = float(self->Width(w, m.b)) / float(self->Height(m.c, h));
    float imageAspect = float(imageWidth) / float(imageHeight);
    if (imageAspect > panelAspect)
    {
        self->width = self->Width(m.a, m.d);
        self->height = int(float(self->Width(w, h)) / imageAspect);
    }
    else if (panelAspect > imageAspect)
    {
        self->width = int(float(self->Height(m.d, m.a)) * imageAspect);
        self->height = self->Height(h, w);
    }
    else
    {
        self->width = self->Width(m.a, m.d);
        self->height = self->Height(h, w);
    }
}
