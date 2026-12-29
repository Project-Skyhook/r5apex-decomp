// VGUI: constructs a vgui::Label control and registers its default handlers (narrow-string text).
#include <intrin.h>
#include "tier0/platform.h"


namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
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

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), bool key = false)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 7 : 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Color { byte r,g,b,a; };
struct Image
{
    struct Table
    {
        void* slots[5];
        void (*SetColor)(Image*, unsigned);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void Prepare_1404AB2C0(Label*);
extern "C" Image* Image_Init_1404FE4C0(void*, const char*);
extern "C" void SetText_1404FEE10(Image*, const char*, bool, bool);
extern "C" int AddImage_1404AC660(Label*, Image*, int);
extern "C" void Panel_Init_1404C1920(Label*, void*, const char*);
extern "C" Methods g_Methods_14137B380;
extern "C" const char* ClassName_1404AA9A0();
static bool g_MessagesRegistered_1696CC800;
static bool g_AnimationsRegistered_1696CC7F0;
static bool g_VariablesRegistered_1696CC7F4;
static bool g_Text_1696CC7F1, g_Hotkey_1696CC7F2, g_Vars_1696CC7F3;
extern "C" void Text_1404AE3C4();
extern "C" void Hotkey_1404AE3D0();
extern "C" void Vars_1404AE3DC();
}

// @decomp va=0x1404aaa00 symbol=Label_Init_1404AAA00 status=cleaned name=Label::Label subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Label* Label_Init_1404AAA00(Label* self, void* parent, const char* name, const char* text)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_14137B380;
    if (!g_MessagesRegistered_1696CC800)
    {
        g_MessagesRegistered_1696CC800 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC7F0)
    {
        g_AnimationsRegistered_1696CC7F0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC7F4)
    {
        g_VariablesRegistered_1696CC7F4 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
        entry->className = ClassName_1404AA9A0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    Install(g_Text_1696CC7F1, "Label", "SetText", Text_1404AE3C4, true);
    Install(g_Hotkey_1696CC7F2, "Label", "Hotkey", Hotkey_1404AE3D0);
    Install(g_Vars_1696CC7F3, "Label", "DialogVariables", Vars_1404AE3DC, true);
    self->images = nullptr;
    _WriteBarrier();
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    self->font = nullptr;
    self->style = 0;
    self->target = -1;
    Prepare_1404AB2C0(self);
    void* memory = Memory()->Allocate(0x3c0);
    auto image = memory ? Image_Init_1404FE4C0(memory, text) : nullptr;
    self->text = image;
    Color color;
    color.r = 0; color.g = 0; color.b = 0; color.a = 0;
    image->methods->SetColor(image, *reinterpret_cast<unsigned*>(&color));
    SetText_1404FEE10(self->text, text, false, false);
    auto methods = self->methods;
    u16 hotkey;
    if (*text == '#')
        hotkey = methods->FindWide(self, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text));
    else
        hotkey = methods->FindNarrow(self, text);
    methods->SetHotkey(self, hotkey);
    self->currentWrap = self->wrap;
    self->currentCenter = self->center;
    self->methods->Layout(self, false, false);
    self->methods->Repaint(self);
    self->index = AddImage_1404AC660(self, self->text, 0);
    return self;
}
