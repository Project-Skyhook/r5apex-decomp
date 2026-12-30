// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Panel
{
    void** methods;
    byte reserved[0x47c];
    bool active;
    byte pad[3];
    bool visible;
};

template<int Slot, class Result = void, class... Args>
static FORCEINLINE Result Call(Panel* self, Args... args)
{
    using Method = Result (*)(Panel*, Args...);
    return reinterpret_cast<Method>(self->methods[Slot / 8])(self, args...);
}

struct Input
{
    struct Methods
    {
        void* reserved[4];
        void* (*GetFocus)(Input*);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* reserved[0x270 / 8];
        Panel* (*FindPanel)(PanelManager*, void*, const char*);
    }* methods;
};

extern "C" Input* g_Input_14D40B3B8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void BaseFocus_140498650(Panel*);
extern "C" void SetState_1409499F0(Panel*, int);
}

// @decomp va=0x140948f70 symbol=UpdateClientPanelFocus_140948F70 status=cleaned name=UpdateClientPanelFocus subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateClientPanelFocus_140948F70(Panel* self)
{
    BaseFocus_140498650(self);
    self->visible = true;
    auto input = g_Input_14D40B3B8;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    Panel* panel = methods->FindPanel(manager, input->methods->GetFocus(input), "ClientDLL");
    if ((panel && !Call<0x238, bool>(panel, self)) || !Call<0x1f8, bool>(self))
        return;
    Call<0x5d8>(self);
    if (self->active)
        return;
    if (!Call<0x230, bool>(self))
        SetState_1409499F0(self, 4);
    if (Call<0x170, Panel*>(self))
        Call<0x5e8>(Call<0x170, Panel*>(self), self);
    else
        Call<0x5d8>(self);
}
