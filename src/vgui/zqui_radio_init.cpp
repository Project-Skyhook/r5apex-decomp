// VGUI: constructs a vgui::RadioButton control and registers its default handlers.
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
    unsigned short index1;
    unsigned short index2;
    unsigned short index3;
    unsigned short index4;
    unsigned short flags;
    byte reservedLo, reservedHi;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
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
    message.type1 = key ? 2 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = message.index2 = 0;
    message.index3 = message.index4 = 0;
    message.flags = message.reservedLo = message.reservedHi = 0;
    AddMessage_1402227B0(map, &message);
}

struct Toggle;
struct Image;
struct Methods
{
    void* pad[5];
    void (*update)(Toggle*);
    void* pad1[0x42];
    void (*layout)(Toggle*, bool, bool);
    void* pad2[0xcd];
    void (*ensure)(Toggle*, int);
};
struct ImageSlot
{
    Image* image;
    short spacing;
    byte pad[6];
};
struct Toggle
{
    Methods* methods;
    byte pad[0x278];
    int alignment;
    int unused;
    Image* text;
    ImageSlot* images;
    byte pad1[0x2c];
    int textIndex;
    byte pad2[0x68];
    int activation;
    byte pad3[0x140];
    bool checkable;
    byte pad4[3];
    Image* mark;
    int tabPosition;
    unsigned checked[1];
    int group;
};
struct Memory
{
    virtual void unused() = 0;
    virtual void* alloc(size_t) = 0;
};
extern "C" Memory* g_Allocator_14D40B538;
extern "C" Memory* GetAllocator_140462930();
static FORCEINLINE Memory* Allocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
extern "C" void ToggleButton_Init_140501920(Toggle*, void*, const char*, const char*);
struct Color
{
    byte r, g, b, a;
};
struct ImageMethods
{
    void* slots[26];
    void (*update)(Image*, unsigned);
};
struct Image
{
    ImageMethods* methods;
    int x, y, width, height;
    Color color;
    Toggle* owner;
    unsigned colors[5];
};
extern "C" ImageMethods g_ImageMethods_141379DE8;
extern "C" ImageMethods g_RadioImageMethods_141385A08;
extern "C" Methods g_Methods_141385B28;
extern "C" const char* ClassName_1404D8BC0();
static bool g_MessagesRegistered_1696CCA60;
static bool g_AnimationsRegistered_1696CCA79;
static bool g_VariablesRegistered_1696CCA68;
extern "C" void Checked_140496C00();
static bool g_Checked_1696CCA78;
}

// @decomp va=0x1404d8e50 symbol=RadioButton_Init_1404D8E50 status=cleaned name=RadioButton::RadioButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Toggle* RadioButton_Init_1404D8E50(Toggle* self, void* parent, const char* name, const char* text)
{
    ToggleButton_Init_140501920(self, parent, name, text);
    self->methods = &g_Methods_141385B28;
    if (!g_MessagesRegistered_1696CCA60)
    {
        g_MessagesRegistered_1696CCA60 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "RadioButton");
        entry->className = ClassName_1404D8BC0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "ToggleButton");
    }

    if (!g_AnimationsRegistered_1696CCA79)
    {
        g_AnimationsRegistered_1696CCA79 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RadioButton");
        entry->className = ClassName_1404D8BC0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "ToggleButton");
    }

    if (!g_VariablesRegistered_1696CCA68)
    {
        g_VariablesRegistered_1696CCA68 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "RadioButton");
        entry->className = ClassName_1404D8BC0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "ToggleButton");
    }

    Install(g_Checked_1696CCA78, "RadioButton", "RadioButtonChecked", Checked_140496C00, "tabposition");
    self->checked[0] = 0;
    self->alignment = 3;
    self->methods->update(self);
    Image* mark = (Image*)Allocator()->alloc(sizeof(Image));
    if (mark)
    {
        volatile Color white = {255, 255, 255, 255};
        unsigned packed = *reinterpret_cast<const volatile unsigned*>(&white);
        mark->methods = &g_ImageMethods_141379DE8;
        *reinterpret_cast<__unaligned unsigned long long*>(&mark->height) = 0;
        mark->x = 0;
        mark->y = 0;
        mark->width = 0;
        *reinterpret_cast<volatile unsigned*>(&mark->color) = packed;
        static_cast<volatile Image*>(mark)->methods->update(mark, packed);
        mark->methods = &g_RadioImageMethods_141385A08;
        mark->colors[0] = 0;
        mark->colors[1] = 0;
        mark->colors[2] = 0;
        mark->colors[3] = 0;
        mark->owner = self;
        mark->colors[4] = 0;
        mark->width = 20;
        mark->height = 13;
    }
    else
        mark = nullptr;

    self->mark = mark;
    self->tabPosition = 0;
    self->group = 0;
    if (self->textIndex != 1)
    {
        self->methods->ensure(self, 1);
        if (self->textIndex >= 0)
            self->images[self->textIndex].image = nullptr;
        self->images[1].image = self->text;
        mark = self->mark;
        self->textIndex = 1;
    }
    self->methods->ensure(self, 0);
    if (self->images[0].image != mark || self->images[0].spacing != 0)
    {
        self->images[0].image = mark;
        self->images[0].spacing = 0;
        self->methods->layout(self, false, false);
    }
    self->activation = 1;
    return self;
}
