#include <new>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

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

struct Color
{
    byte value[4];
    Color(unsigned rgba)
    {
        value[0] = byte(rgba);
        value[1] = byte(rgba >> 8);
        value[2] = byte(rgba >> 16);
        value[3] = byte(rgba >> 24);
    }
    Color& operator=(const Color& rhs)
    {
        *reinterpret_cast<unsigned*>(value) = *reinterpret_cast<const unsigned*>(rhs.value);
        return *this;
    }
};
struct ImagePanel : Panel
{
    void* image;
    const char* name;
    size_t imageWidth, imageHeight;
    size_t reserved0;
    union
    {
        u64 colors;
        struct { Color fillColor, drawColor; };
    };
    int imageFlags;
    bool tiled;
    int alignment;
    int x, y, w, h;
    float scale;
    int frame;
};
extern "C" void ApplyColor_140496CA0(Panel*, Color*, const char*);
extern "C" Panel::Methods g_ImagePanelMethods_14137A100;
extern "C" void* CreateImagePanel_1404A90B0();
static bool g_MessagesRegistered_1696CC7D8;
static bool g_AnimationsRegistered_1696CC7BA;
static bool g_VariablesRegistered_1696CC7D9;
}

// @decomp va=0x1404a9110 symbol=ImagePanel_Init_1404A9110 status=cleaned name=vgui::ImagePanel::ImagePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ImagePanel* ImagePanel_Init_1404A9110(ImagePanel* self, Panel* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_ImagePanelMethods_14137A100;

    if (!g_MessagesRegistered_1696CC7D8)
    {
        g_MessagesRegistered_1696CC7D8 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ImagePanel");
        entry->factory = CreateImagePanel_1404A90B0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC7BA)
    {
        g_AnimationsRegistered_1696CC7BA = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ImagePanel");
        entry->factory = CreateImagePanel_1404A90B0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC7D9)
    {
        g_VariablesRegistered_1696CC7D9 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ImagePanel");
        entry->factory = CreateImagePanel_1404A90B0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    // Initialize both color slots before applying the panel defaults.
    new (&self->colors) u64(0);
    self->image = nullptr;
    self->name = nullptr;
    self->imageWidth = 0;
    self->imageHeight = 0;
    self->reserved0 = 0;
    self->x = 0;
    self->y = 0;
    self->w = 0;
    self->h = 0;
    self->fillColor = Color(0);
    Color white(0);
    for (int i = 0; i < 4; ++i)
        white.value[i] = 255;
    self->drawColor = white;
    self->imageFlags = 0;
    self->tiled = false;
    self->alignment = 0;
    self->methods->Repaint(self);
    ApplyColor_140496CA0(self, &self->fillColor, "fillcolor_override");
    ApplyColor_140496CA0(self, &self->drawColor, "drawcolor_override");
    new (&self->scale) float(1.0f);
    new (&self->frame) int(0);
    self->flags &= ~16;
    return self;
}
