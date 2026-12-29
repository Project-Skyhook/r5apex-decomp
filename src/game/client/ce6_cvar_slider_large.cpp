#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CvarSlider_Init.
// ---------------------------------------------------------------------------

namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)())
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = 0;
    message.type1 = 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct Slider
{
    Methods* methods;
    byte pad[0x348];
    bool modified;
};
extern "C" void Slider_Init_1404EC620(Slider*, void*, const char*);
extern "C" void SetRange_140922910(Slider*, float, float, const char*, bool);
extern "C" void Moved_140229290();
extern "C" void Apply_1404A8198();
static bool g_Moved_1696E976A;
static bool g_Apply_1696E976B;
extern "C" Methods g_Methods_14147D090;
extern "C" void* Create_140922630();
static bool g_MessagesRegistered_1696E97A1;
static bool g_AnimationsRegistered_1696E97B6;
static bool g_VariablesRegistered_1696E97B4;
}

// @decomp va=0x140922690 symbol=CvarSlider_Init_140922690 status=cleaned name=CvarSlider_Init subsys=client_entities
extern "C" DECOMP_NOINLINE Slider* CvarSlider_Init_140922690(Slider* self)
{
    Slider_Init_1404EC620(self, nullptr, nullptr);
    self->methods = &g_Methods_14147D090;
    if (!g_MessagesRegistered_1696E97A1)
    {
        g_MessagesRegistered_1696E97A1 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CCvarSlider");
        entry->factory = Create_140922630;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Slider");
    }

    if (!g_AnimationsRegistered_1696E97B6)
    {
        g_AnimationsRegistered_1696E97B6 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CCvarSlider");
        entry->factory = Create_140922630;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Slider");
    }

    if (!g_VariablesRegistered_1696E97B4)
    {
        g_VariablesRegistered_1696E97B4 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CCvarSlider");
        entry->factory = Create_140922630;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Slider");
    }

    Install(g_Moved_1696E976A, "CCvarSlider", "SliderMoved", Moved_140229290);
    Install(g_Apply_1696E976B, "CCvarSlider", "ApplyChanges", Apply_1404A8198);
    SetRange_140922910(self, 0.0f, 1.0f, "", false);
    self->modified = false;
    AddActionSignalTarget_1404C8680(self, self);
    return self;
}
