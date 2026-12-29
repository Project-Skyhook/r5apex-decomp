#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Color32
{
    u8 _color[4];
    Color32() {}
    Color32(u8 r, u8 g, u8 b, u8 a)
    {
        _color[0] = r; _color[1] = g; _color[2] = b; _color[3] = a;
    }
    Color32& operator=(const Color32& o)
    {
        *reinterpret_cast<u32*>(_color) = *reinterpret_cast<const u32*>(o._color);
        return *this;
    }
};

struct Button
{
    struct Methods
    {
        void* pad[38];
        void (*Show)(Button*, bool);
    }* methods;
    byte base[0x98 - 8];
    int flags;
    byte gap[0x101 - 0x9c];
    bool active;
    byte pad[0x46b - 0x102];
    byte state[12];
    int ids[3];
};
struct Section
{
    void* data;
    u64 fields[25];
    int count;
};
struct CBaseModFooterPanel
{
    struct Methods { void* slot; }* methods;
    byte base[0x68-8];
    void* handle;
    byte padding[0x714 - 0x70];
    int index;
    Section sections[3];
    Button* buttons[6];
    void* data;
    int count;
    int capacity;
    u64 growth;
    void* items;
    void* current;
    Color32 colors[2];
    bool hidden;
    int selected[2];
};
// Reuse the unused third argument home slot for the color temporaries.
union Caption { const char* name; Color32 color; };
struct Text
{
    void* methods;
    byte prefix;
    char text[0x10f];
};
struct Manager
{
    struct Methods
    {
        void* pad[82];
        void (*Enable)(Manager*, void*, bool);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
static_assert(sizeof(Button)==0x488 && sizeof(Text)==0x118 && offsetof(CBaseModFooterPanel, buttons)==0x9a0, "footer layout");
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" Manager* Manager_14D40B358;
extern "C" Button::Methods ButtonMethods_1414825C8;
extern "C" const char* ButtonName_14093DC00();
extern "C" void* ConstructCBaseModFrame_140927140(CBaseModFooterPanel*, void*, const char*, bool, bool);
extern "C" void Enable_1404CDFD0(CBaseModFooterPanel*, bool);
extern "C" void SetTitle_140927810(CBaseModFooterPanel*, const char*, bool);
extern "C" Text* StudioLog_CtorFormat(Text*, const char*, ...);
extern "C" void* Button_Init_140496FF0(Button*, CBaseModFooterPanel*, const char*, const char*, void*, const char*);
static bool ButtonMessages_1696E97DD;
static bool ButtonAnimations_1696E98CB;
static bool ButtonVariables_1696E9AF3;
extern "C" CBaseModFooterPanel::Methods Methods_141488B30;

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

extern "C" const char* FooterName_140926E00();
static bool g_MessagesRegistered_1696E9B77;
static bool g_AnimationsRegistered_1696E9B0B;
static bool g_VariablesRegistered_1696E9B83;
}

// @decomp va=0x14093df50 symbol=ConstructCBaseModFooterPanel_14093DF50 status=cleaned name=CBaseModFooterPanel_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CBaseModFooterPanel* ConstructCBaseModFooterPanel_14093DF50(CBaseModFooterPanel* self, void* parent, Caption name)
{
    ConstructCBaseModFrame_140927140(self, parent, "FooterPanel", false, false);
    self->methods = &Methods_141488B30;

    if (!g_MessagesRegistered_1696E9B77)
    {
        g_MessagesRegistered_1696E9B77 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseModFooterPanel");
        entry->className = FooterName_140926E00;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseModFrame");
    }

    if (!g_AnimationsRegistered_1696E9B0B)
    {
        g_AnimationsRegistered_1696E9B0B = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFooterPanel");
        entry->className = FooterName_140926E00;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFrame");
    }

    if (!g_VariablesRegistered_1696E9B83)
    {
        g_VariablesRegistered_1696E9B83 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseModFooterPanel");
        entry->className = FooterName_140926E00;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseModFrame");
    }

    // The initialization walks each section with two cursors. The
    // identity conversion retains the second cursor relative to the first.
    Section* section = self->sections;
    byte* cursor = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(section)))) + 0x30;
    for (int i = 0; i < 3; ++i)
    {
        u64* field = reinterpret_cast<u64*>(cursor);
        section->data = nullptr;
        ++section;
        field[-5] = 0;
        field[-4] = 0;
        field[-3] = 0;
        field[-2] = 0;
        field[-1] = 0;
        field[0] = 0;
        field[1] = 0;
        field[2] = 0;
        field[3] = 0;
        field[4] = 0;
        field[5] = 0;
        field[6] = 0;
        field[7] = 0;
        field[8] = 0;
        field[9] = 0;
        field[10] = 0;
        field[11] = 0;
        field[12] = 0;
        field[13] = 0;
        field[14] = 0;
        field[15] = 0;
        field[16] = 0;
        field[17] = 0;
        field[18] = 0;
        field[19] = 0;
        *reinterpret_cast<int*>(cursor + 0xa0) = 0;
        cursor += sizeof(Section);
    }
    auto* manager = Manager_14D40B358;
    *reinterpret_cast<u32*>(&self->colors[0]) = 0;
    *reinterpret_cast<u32*>(&self->colors[1]) = 0;
    manager->methods->Enable(manager, self->handle, true);
    Enable_1404CDFD0(self, true);
    SetTitle_140927810(self, "", false);
    self->data = nullptr;
    self->count = 0;
    self->capacity = 16;
    self->growth = 16;
    self->items = nullptr;
    self->current = nullptr;
    name.color._color[0] = 255;
    name.color._color[1] = 255;
    name.color._color[2] = 255;
    name.color._color[3] = 255;
    self->colors[0] = name.color;
    name.color._color[0] = 255;
    name.color._color[1] = 255;
    name.color._color[2] = 255;
    name.color._color[3] = 255;
    self->colors[1] = name.color;

    self->index = 0;

    for (int i = 0; i < 6; ++i)
    {
        if (!Memory_14D40B538)
            Memory_14D40B538 = CreateAllocator_140462930();
        auto* item = static_cast<Button*>(Memory_14D40B538->Alloc(sizeof(Button)));
        if (item)
        {
            // Two format buffers share a stack block with a 16-byte prefix.
            struct LabelTexts { void* reserved[2]; Text values[2]; } labels;
            auto* label = StudioLog_CtorFormat(&labels.values[0], "Btn%d", i);
            auto* id = StudioLog_CtorFormat(&labels.values[1], "Btn%d", i);
            Button_Init_140496FF0(item, self, id->text, label->text, nullptr, nullptr);
            item->methods = &ButtonMethods_1414825C8;

            if (!ButtonMessages_1696E97DD)
            {
                ButtonMessages_1696E97DD = true;
                auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CFooterBitmapButton");
                entry->className = ButtonName_14093DC00;
                entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Button");
            }

            if (!ButtonAnimations_1696E98CB)
            {
                ButtonAnimations_1696E98CB = true;
                auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CFooterBitmapButton");
                entry->className = ButtonName_14093DC00;
                entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Button");
            }

            if (!ButtonVariables_1696E9AF3)
            {
                ButtonVariables_1696E9AF3 = true;
                auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CFooterBitmapButton");
                entry->className = ButtonName_14093DC00;
                entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Button");
            }

            *reinterpret_cast<__unaligned u64*>(item->state) = 0;
            *reinterpret_cast<__unaligned u32*>(item->state + 8) = 0;
            _ReadWriteBarrier();
            item->flags |= 8;
            item->ids[0] = -1;
            item->ids[1] = -1;
            item->ids[2] = -1;
        }
        else
            item = nullptr;
        self->buttons[i] = item;
        item->methods->Show(item, false);
        self->buttons[i]->active = true;
    }
    self->selected[0] = 0;
    self->selected[1] = 0;
    self->hidden = false;
    return self;
}
