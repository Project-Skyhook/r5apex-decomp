// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        byte pad[0x130 - 0xc8];
        void (*SetVisible)(Panel*, bool);
        byte gap[0x470 - 0x138];
        void (*Enable)(Panel*, bool);
    }* methods;
    byte pad[0x76e - 8];
    bool pending;
    byte reserved[0x7c0 - 0x76f];
    double released;
    double pressed;
    byte gap[0x18];
    bool deferred;
    bool waiting;
    byte spare[2];
    float delay;
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
struct Engine
{
    struct Methods
    {
        void* pad[23];
        void (*Command)(Engine*, const char*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* pad[74];
        void (*Enable)(Surface*, bool);
    }* methods;
};
struct Settings
{
    byte pad[0x404];
    bool timed;
    bool pause;
};
struct Delay
{
    byte pad[0x68];
    float value;
};
extern "C" Delay* Delay_142332F08;
extern "C" Settings* Settings_14D4DCFC0;
extern "C" Panel* Root_14D4DCFE8;
extern "C" Engine* Engine_14D415040;
extern "C" Surface* Surface_14D40B3B0;
extern "C" bool Pending_14D4152BD;
extern "C" bool Active_14D4D975E;
extern "C" bool Paused_14D4D975F;
extern "C" void* Context_14D4151F0;
extern "C" void* OnPause_1417203E8;
extern "C" byte PanelType_1428825B0[];
extern "C" byte RuiPanelType_14288DCF8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, byte*, byte*, int);
extern "C" void Notify_141055BF0(void*, void*, void*, int, void*, void*);
extern "C" double Time_140466C00();
extern "C" void Finish_14094AF70(Panel*);

static FORCEINLINE void SetDetent(Panel* self, bool visible)
{
    auto* panel = Find(self, "DetentText");
    auto* rui = DynamicCast_14119FA5C(panel, 0, PanelType_1428825B0, RuiPanelType_14288DCF8, 0);
    rui->methods->SetVisible(rui, visible);
}

static FORCEINLINE void DisableUI(Panel* self, Panel::Methods* methods)
{
    methods->Enable(self, false);
    Surface_14D40B3B0->methods->Enable(Surface_14D40B3B0, false);
    Root_14D4DCFE8->methods->Enable(Root_14D4DCFE8, false);
}
}

// @decomp va=0x14094b110 symbol=ShowDetent_14094B110 status=cleaned name=ShowDetent subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ShowDetent_14094B110(Panel* self)
{
    self->pending = false;
    Pending_14D4152BD = false;
    if (Delay_142332F08->value > 0.0f)
    {
        if (Settings_14D4DCFC0->pause)
        {
            self->waiting = true;
            self->pressed = Time_140466C00();
            SetDetent(self, true);
            Engine_14D415040->methods->Command(Engine_14D415040, "setpause nomsg");
            if (OnPause_1417203E8)
                Notify_141055BF0(Context_14D4151F0, OnPause_1417203E8, nullptr, 0, nullptr, nullptr);
        }
        else
        {
            auto* methods = self->methods;
            Paused_14D4D975F = false;
            self->deferred = true;
            Active_14D4D975E = true;
            DisableUI(self, methods);
        }
        self->delay = Settings_14D4DCFC0->timed ? Delay_142332F08->value : 0.0f;
    }
    else
    {
        Finish_14094AF70(self);
        Engine_14D415040->methods->Command(Engine_14D415040, "unload_level_loadscreen");
        Paused_14D4D975F = false;
    }
}
