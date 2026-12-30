// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
};
struct PanelAPI
{
    struct Methods
    {
        void* pad00[53];
        void (*SetVisible)(PanelAPI*, void*, bool);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* pad00[119];
        void (*Notify)(Surface*);
    }* methods;
};
extern "C" PanelAPI* g_Panel_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panel::Methods g_EnginePanelMethods_141339C30;
extern "C" void BasePanel_Init_14049E5B0(Panel*);
extern "C" void Panel_SetFlag_1404CE0C0(Panel*, bool);
}

// @decomp va=0x140281ea0 symbol=EnginePanel_Init status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE Panel* EnginePanel_Init(Panel* self)
{
    BasePanel_Init_14049E5B0(self);
    self->methods = &g_EnginePanelMethods_141339C30;

    auto api = g_Panel_14D40B358;
    api->methods->SetVisible(api, self->methods->Handle(self), true);
    auto surface = g_Surface_14D40B3B0;
    surface->methods->Notify(surface);
    Panel_SetFlag_1404CE0C0(self, true);
    return self;
}
