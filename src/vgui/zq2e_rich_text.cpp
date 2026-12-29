#include <intrin.h>
#include <string.h>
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
extern "C" void* MessageMapManager_1404D4770();
extern "C" Messages* MessageMap_Find_1404D4190(void*, const char*);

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
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" Variables* VariableMap_Find_1404D4540(void*, const char*);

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
    byte reserved[12];
};

extern "C" int UtlVec96_AddToTail(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr, int type = 2)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), panel);
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? type : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    UtlVec96_AddToTail(map, &message);
}

struct RichTextCommon;
struct Methods;
struct ScrollBar
{
    struct Table
    {
        void* slots[38];
        void (*Visible)(ScrollBar*, bool);
        void* slots2[15];
        void (*SetTarget)(ScrollBar*, RichTextCommon*);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}
extern "C" ScrollBar* ConstructScrollBar_1404E39A0(void*, RichTextCommon*, const char*, bool);
struct Surface
{
    struct Table
    {
        void* slots[53];
        void (*ScreenSize)(Surface*, int*, int*);
        void* other[64];
        void (*BaseSize)(Surface*, int*, int*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
struct Vector
{
    void* data;
    s64 capacity, grow;
    int size;
    FORCEINLINE void Init()
    {
        data = nullptr;
        capacity = 0;
        grow = 0;
        size = 0;
    }
};
struct Format
{
    unsigned color;
    int index;
    float start;
    float duration;
    void* data;
    int flags;
};
extern "C" void AddFormat_1404E1AF0(Vector*, Format*);
extern "C" void RichTextCommon_GotoTextEndScroll(RichTextCommon*);
extern "C" void RichTextCommon__vfunc_299_w5g(RichTextCommon*);
struct RichTextCommon
{
    Methods* methods;
    byte unused[0x90];
    unsigned flags;
    byte pad[0x58];
    int cursor;
    byte rest[0x188];
    ScrollBar* bar;
    bool dirty, recalc, scroll, hide, drawing;
    Vector text, lines, formats;
    bool selectable;
    byte gap[11];
    int selection;
    bool selecting, dragging;
    int first, last, position, maxChars;
    int start, end;
    u16 mode, state;
    int fontSize;
    int font;
    char material[32];
    void* other;
    void* target;
    Vector panels;
    int offset;
    unsigned color;
    int insetX, insetY;
    void* handle;
    int left, top, width, height;
    bool scrollbarVisible;
    byte extra[11];
    int count;
};
extern "C" const volatile float g_FadeTime_1415BC4B8;
static FORCEINLINE void InitialFormat(RichTextCommon* self)
{
    Format format;
    format.start = 0.0f;
    format.duration = g_FadeTime_1415BC4B8;
    static_cast<volatile Format&>(format).color = self->color;
    format.index = 0;
    format.flags = 0;
    AddFormat_1404E1AF0(&self->formats, &format);
}
extern "C" void Panel_Init_1404C1920(RichTextCommon*, void*, const char*);
extern "C" Methods g_Methods_141387828;
extern "C" const char* ClassName_1404D9D10();
static bool g_MessagesRegistered_1696CCA86;
static bool g_AnimationsRegistered_1696CCAD0;
static bool g_VariablesRegistered_1696CCAA0;
static bool g_DoCutSelected_1696CCAA3;
extern "C" void DoCutSelected_1404E1C90();
static bool g_DoCopySelected_1696CCAC0;
extern "C" void DoCopySelected_1404E1C78();
static bool g_SetText_1696CCAC1;
extern "C" void SetText_1404E1C9C();
static bool g_ScrollBarSliderMoved_1696CCAB4;
extern "C" void ScrollBarSliderMoved_1404E1C84();
static bool g_ClickPanel_1696CCA87;
extern "C" void ClickPanel_1404E1CA8();
}

// @decomp va=0x1404da2f0 symbol=RichTextCommon_Init_1404DA2F0 status=cleaned name=RichTextCommon::RichTextCommon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE RichTextCommon* RichTextCommon_Init_1404DA2F0(RichTextCommon* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_141387828;
    if (!g_MessagesRegistered_1696CCA86)
    {
        g_MessagesRegistered_1696CCA86 = true;
        auto entry = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "RichTextCommon");
        entry->className = ClassName_1404D9D10;
        entry->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCAD0)
    {
        g_AnimationsRegistered_1696CCAD0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RichTextCommon");
        entry->className = ClassName_1404D9D10;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCAA0)
    {
        g_VariablesRegistered_1696CCAA0 = true;
        auto entry = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "RichTextCommon");
        entry->className = ClassName_1404D9D10;
        entry->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "Panel");
    }

    PanelMessage message;
    Install(message, g_DoCutSelected_1696CCAA3, "RichTextCommon", "DoCutSelected", DoCutSelected_1404E1C90);
    Install(message, g_DoCopySelected_1696CCAC0, "RichTextCommon", "DoCopySelected", DoCopySelected_1404E1C78);
    Install(message, g_SetText_1696CCAC1, "RichTextCommon", "SetText", SetText_1404E1C9C, "text", 8);
    Install(message, g_ScrollBarSliderMoved_1696CCAB4, "RichTextCommon", "ScrollBarSliderMoved", ScrollBarSliderMoved_1404E1C84);
    Install(message, g_ClickPanel_1696CCA87, "RichTextCommon", "ClickPanel", ClickPanel_1404E1CA8, "index", 2);
    self->text.Init();
    self->lines.Init();
    self->formats.Init();
    self->other = nullptr;
    self->panels.Init();
    self->color = 0;
    self->count = 0;
    self->drawing = false;
    self->start = 0;
    self->end = 0;
    self->mode = 0;
    memcpy(self->material, "drawtext_vgui_outlined", 23);
    auto allocator = g_MemAlloc_14D40B538;
    self->fontSize = 16;
    self->selectable = true;
    self->width = 0;
    self->height = 0;
    self->selection = 0;
    self->selecting = false;
    self->dragging = false;
    if (!allocator)
        g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    void* memory = allocator->Allocate(0x2c8);
    auto bar = memory ? ConstructScrollBar_1404E39A0(memory, self, "ScrollBar", true) : nullptr;
    self->bar = bar;
    bar->methods->SetTarget(bar, self);
    self->scrollbarVisible = true;
    self->maxChars = 65536;
    AddActionSignalTarget_1404C8680(self, self);
    self->first = -1;
    self->last = -1;
    static_cast<volatile RichTextCommon*>(self)->cursor = 3;
    self->left = 0;
    self->top = 0;
    self->mode = 0;
    self->state = 0;
    RichTextCommon_GotoTextEndScroll(self);
    union
    {
        byte rgba[4];
        unsigned color;
        int width;
    } temp;
    temp.rgba[0] = temp.rgba[1] = temp.rgba[2] = temp.rgba[3] = 0;
    self->color = temp.color;
    RichTextCommon__vfunc_299_w5g(self);
    int x, y;
    if (byte(self->flags >> 12) & 1)
    {
        int baseWidth, baseHeight, height;
        g_Surface_14D40B3B0->methods->BaseSize(g_Surface_14D40B3B0, &baseWidth, &baseHeight);
        g_Surface_14D40B3B0->methods->ScreenSize(g_Surface_14D40B3B0, &temp.width, &height);
        float scale = float(temp.width) / float(baseWidth);
        y = int(scale);
        x = int(3.0f * scale);
    }
    else { x = 3; y = 1; }
    self->insetX = x;
    self->insetY = y;
    InitialFormat(self);
    self->dirty = false;
    self->recalc = true;
    self->scroll = true;
    self->hide = false;
    return self;
}
