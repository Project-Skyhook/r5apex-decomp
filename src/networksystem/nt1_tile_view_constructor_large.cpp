// Source Engine networksystem: TileViewPanelEx_Construct implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* pad000[38];
        void (*SetVisible)(Panel*, bool);
        void* pad138[15];
        void (*AddActionSignalTarget)(Panel*, Panel*);
    }* methods;
    byte reserved008[0x2a0];
    Panel* scrollBar;
    unsigned selection;
};

using Factory = const char* (*)();

struct MessageMap
{
    byte reserved[0x28];
    MessageMap* base;
    Factory factory;
};

struct AnimationMap
{
    byte reserved[0x20];
    AnimationMap* base;
    Factory factory;
};

struct VariableMap
{
    byte reserved[0x28];
    VariableMap* base;
    byte padding[0x40];
    Factory factory;
};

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

struct Allocator
{
    struct Methods
    {
        void* reserved;
        Panel* (*Allocate)(Allocator*, size_t);
    }* methods;
};

static bool g_MessageMapRegistered_1696A9E0B;
static bool g_AnimationMapRegistered_1696A9E19;
static bool g_VariableMapRegistered_1696A9E1B;
static bool g_ScrollMessageRegistered_1696A9E0A;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Panel::Methods g_TileViewPanelVTable_1413403B8;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);
extern "C" Panel* ScrollBar_Init_1404E39A0(Panel*, Panel*, const char*, bool);
extern "C" const char* sub_1402c3570();
extern "C" void* GetMessages_1404D4770();
extern "C" MessageMap* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" AnimationMap* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" VariableMap* FindVariables_1404D4540(void*, const char*);
extern "C" void ScrollBarSliderMoved_1402CF9D0();
extern "C" void AddMessage_1402227B0(MessageMap*, PanelMessage*);
extern "C" Allocator* GetAllocator_140462930();
}

// @decomp va=0x1402c3580 symbol=TileViewPanelEx_Construct_1402C3580 status=cleaned name=TileViewPanelEx_Construct subsys=network
extern "C" DECOMP_NOINLINE Panel* TileViewPanelEx_Construct_1402C3580(Panel* self, Panel* parent)
{
    Panel_Init_1404C1920(self, parent, "View Panel");
    self->methods = &g_TileViewPanelVTable_1413403B8;

    if (!g_MessageMapRegistered_1696A9E0B)
    {
        g_MessageMapRegistered_1696A9E0B = true;
        auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TileViewPanelEx");
        entry->factory = sub_1402c3570;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }
    if (!g_AnimationMapRegistered_1696A9E19)
    {
        g_AnimationMapRegistered_1696A9E19 = true;
        auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "TileViewPanelEx");
        entry->factory = sub_1402c3570;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }
    if (!g_VariableMapRegistered_1696A9E1B)
    {
        g_VariableMapRegistered_1696A9E1B = true;
        auto* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "TileViewPanelEx");
        entry->factory = sub_1402c3570;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }
    if (!g_ScrollMessageRegistered_1696A9E0A)
    {
        g_ScrollMessageRegistered_1696A9E0A = true;
        PanelMethod method{ScrollBarSliderMoved_1402CF9D0, 0, 0, 0};
        auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TileViewPanelEx");
        PanelMessage message;
        message.name = "ScrollBarSliderMoved";
        message.method = method;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(entry, &message);
    }

    auto* allocator = g_Allocator_14D40B538;
    self->scrollBar = nullptr;
    self->selection = 0;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    auto* storage = allocator->methods->Allocate(allocator, 0x2c8);
    auto* scrollBar = storage ? ScrollBar_Init_1404E39A0(storage, self, "VerticalScrollBar", true) : nullptr;
    self->scrollBar = scrollBar;
    scrollBar->methods->AddActionSignalTarget(scrollBar, self);
    scrollBar = self->scrollBar;
    scrollBar->methods->SetVisible(scrollBar, true);
    return self;
}

