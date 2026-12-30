#include "tier0/platform.h"

namespace
{
struct Scheme
{
    byte pad00[0xc8];
    void* customPanel;
};
struct PanelAPI
{
    struct Methods
    {
        void* pad00[12];
        void (*GetSize)(PanelAPI*, void*, int*, int*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* pad00[23];
        void (*GetProportionalBase)(Surface*, int*, int*);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* pad00[9];
        Scheme* (*GetScheme)(Manager*, int);
        void* pad50[1];
        int (*Scale)(Manager*, int);
        int (*Normalize)(Manager*, int);
        void* pad68[5];
        Surface* (*GetSurface)(Manager*);
    }* methods;
};
extern "C" PanelAPI* g_Panel_14D410960;
extern "C" float Floor_141201848(float);
}

static FORCEINLINE int Normalize(Manager* self, Scheme* scheme, int value)
{
    void* panel = scheme->customPanel;
    if (!panel)
        return self->methods->Normalize(self, value);
    int w, h, bw, bh;
    auto api = g_Panel_14D410960;
    api->methods->GetSize(api, panel, &w, &h);
    int height = h;
    auto surface = self->methods->GetSurface(self);
    surface->methods->GetProportionalBase(surface, &bw, &bh);
    return int(Floor_141201848((float(bh) / float(height)) * float(value)));
}

// @decomp va=0x140523880 symbol=SchemeManager_NormalizeValue status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int SchemeManager_NormalizeValue(Manager* self, int id, int value)
{
    Scheme* scheme = self->methods->GetScheme(self, id);
    if (!scheme)
        return self->methods->Normalize(self, value);
    return Normalize(self, scheme, value);
}

// @decomp va=0x140523780 symbol=SchemeManager_ScaleValue status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int SchemeManager_ScaleValue(Manager* self, Scheme* scheme, int value)
{
    void* panel = scheme->customPanel;
    if (!panel)
        return self->methods->Scale(self, value);
    int w, h, bw, bh;
    auto api = g_Panel_14D410960;
    api->methods->GetSize(api, panel, &w, &h);
    int height = h;
    auto surface = self->methods->GetSurface(self);
    surface->methods->GetProportionalBase(surface, &bw, &bh);
    return int(Floor_141201848((float(height) / float(bh)) * float(value)));
}
