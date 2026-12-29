#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct RuiState { unsigned handle; };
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
    byte pad[0x280 - 8];
    RuiState rui;
    byte content[0x76e - 0x284];
    bool pending;
    byte reserved[0x7c0 - 0x76f];
    double released;
    double pressed;
    byte gap[0x18];
    bool deferred;
    bool waiting;
    byte spare[2];
    float delay;
    Panel* overlay;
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
struct Settings
{
    const char text[256];
    const char alternate[256];
    byte pad[0x204];
    bool timed;
    bool pause;
};
extern "C" Settings* Settings_14D4DCFC0;
extern "C" byte PanelType_1428825B0[];
extern "C" byte RuiPanelType_14288DCF8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, byte*, byte*, int);
extern "C" double Time_140466C00();

struct Input
{
    struct Methods
    {
        void* pad[19];
        bool (*Alternate)(Input*);
    }* methods;
};
struct RuiSlot { void* instance; byte pad[32]; };
struct Lookup { void* instance; void* data; };
extern "C" Input Input_1422D0710;
extern "C" RuiSlot Slots_1646E4688[];
extern "C" void SetText_1409386A0(RuiState*, Panel*, const char*, const char*);
extern "C" bool EnsureRui_140937EF0(RuiState*, Panel*);
extern "C" void* (*FindField_14D4109F0)(Lookup*, const char*, void*, u8);
}

// @decomp va=0x14094d220 symbol=DisplayTime_14094D220 status=cleaned name=DisplayTime subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void DisplayTime_14094D220(Panel* self)
{
    if (!self->overlay)
    {
        auto* child = Find(self, "DetentText");
        self->overlay = DynamicCast_14119FA5C(child, 0, PanelType_1428825B0, RuiPanelType_14288DCF8, 0);
        if (!self->overlay)
            return;
    }
    self->overlay->methods->SetVisible(self->overlay, true);
    bool alternate = Input_1422D0710.methods->Alternate(&Input_1422D0710);
    auto* panel = self->overlay;
    const char* field = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>("detentText"))));
    auto* settings = Settings_14D4DCFC0;
    auto* state = &panel->rui;
    SetText_1409386A0(state, panel, field, alternate ? settings->alternate : settings->text);

    float elapsed = float(Time_140466C00() - self->pressed);
    auto* rui = &self->overlay->rui;
    if (!EnsureRui_140937EF0(rui, self->overlay) || rui->handle == ~0u)
        return;
    auto* instance = Slots_1646E4688[rui->handle & 0xfff].instance;
    if (!instance)
        return;
    Lookup lookup;
    lookup.instance = instance;
    lookup.data = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    auto* value = static_cast<float*>(FindField_14D4109F0(&lookup, "displayTime", nullptr, 5));
    if (value)
        *value = elapsed;
}
