// VGUI: constructs a vgui::CheckButton control and registers its default handlers.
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
    unsigned short index1, index2, index3, index4, flags, reserved;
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
    message.type1 = key ? 5 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = message.index2 = 0;
    message.index3 = message.index4 = 0;
    message.flags = message.reserved = 0;
    AddMessage_1402227B0(map, &message);
}

struct Color
{
    byte r, g, b, a;
    Color(byte red=0, byte green=0, byte blue=0, byte alpha=0) : r(red), g(green), b(blue), a(alpha) {}

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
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
    Color colors[4];
};
struct Memory
{
    virtual void unused() = 0;
    virtual void* alloc(size_t) = 0;
};
extern "C" Memory* g_Allocator_14D40B538;
extern "C" Memory* GetAllocator_140462930();
extern "C" void ToggleButton_Init_140501920(Toggle*, void*, const char*, const char*);
struct Image
{
    void* methods;
    byte pad[8];
    int width, height;
    byte pad2[0x1c];
    int maxWidth;
    byte pad3[0x18];
    byte flags;
    byte pad4[0x36f];
    unsigned colors[5];
    Toggle* owner;
};
extern "C" void InitImage_1404FE4C0(Image*, const wchar_t*);
extern "C" void* g_Image_141371A10;
extern "C" Methods g_Methods_141371B60;
extern "C" const char* ClassName_140281BA0();
static bool g_MessagesRegistered_1696CC6F9;
static bool g_AnimationsRegistered_1696CC6FB;
static bool g_VariablesRegistered_1696CC6FA;
extern "C" void Checked_140496C60();
static bool g_Checked_1696CC6F8;
}

// @decomp va=0x14049a740 symbol=CheckButton_Init_14049A740 status=cleaned name=CheckButton::CheckButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Toggle* CheckButton_Init_14049A740(Toggle* self, void* parent, const char* name, const char* text)
{
    ToggleButton_Init_140501920(self, parent, name, text);
    self->methods = &g_Methods_141371B60;
    if (!g_MessagesRegistered_1696CC6F9)
    {
        g_MessagesRegistered_1696CC6F9 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CheckButton");
        entry->className = ClassName_140281BA0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "ToggleButton");
    }

    if (!g_AnimationsRegistered_1696CC6FB)
    {
        g_AnimationsRegistered_1696CC6FB = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CheckButton");
        entry->className = ClassName_140281BA0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "ToggleButton");
    }

    if (!g_VariablesRegistered_1696CC6FA)
    {
        g_VariablesRegistered_1696CC6FA = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CheckButton");
        entry->className = ClassName_140281BA0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "ToggleButton");
    }

    Install(g_Checked_1696CC6F8, "CheckButton", "CheckButtonChecked", Checked_140496C60, "panel");
    *reinterpret_cast<unsigned*>(&self->colors[0]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[1]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[2]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[3]) = 0;
    self->alignment = 3;
    self->methods->update(self);
    Memory* memory = g_Allocator_14D40B538;
    self->checkable = true;
    if (!memory)
        g_Allocator_14D40B538 = memory = GetAllocator_140462930();
    Image* mark = (Image*)memory->alloc(sizeof(Image));
    if (mark)
    {
        InitImage_1404FE4C0(mark, L"g");
        mark->methods = &g_Image_141371A10;
        mark->colors[0] = 0;
        mark->colors[1] = 0;
        mark->colors[2] = 0;
        mark->colors[3] = 0;
        mark->owner = self;
        mark->colors[4] = 0;
        mark->width = 20;
        mark->height = 13;
        _WriteBarrier();
        mark->flags |= 1;
        mark->maxWidth = 20;
    }
    else
        mark = nullptr;
    self->mark = mark;
    if (self->textIndex != 1)
    {
        self->methods->ensure(self, 1);
        if (self->textIndex >= 0)
            self->images[self->textIndex].image = nullptr;
        self->images[1].image = self->text;
        self->textIndex = 1;
    }
    mark = self->mark;
    self->methods->ensure(self, 0);
    if (self->images[0].image != mark || self->images[0].spacing != 6)
    {
        self->images[0].image = mark;
        self->images[0].spacing = 6;
        self->methods->layout(self, false, false);
    }
    self->colors[0] = Color(196, 181, 80, 255);
    self->colors[1] = Color(130, 130, 130, 255);
    self->colors[2] = Color(62, 70, 55, 255);
    return self;
}
