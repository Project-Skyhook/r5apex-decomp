// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <string.h>
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqui_frame_scheme.cpp ---
namespace src_m0 {
// Source Engine vgui: vgui::Frame::ApplySchemeSettings implementation.

namespace
{
struct Color;
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* (*Border)(Scheme*, const char*);
        int (*GetFont)(Scheme*, const char*, bool);
        void* slot4;
        Color* (*ColorFor)(Scheme*, Color*, const char*, Color);
    }* methods;
};
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<volatile unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};

struct Image
{
    struct Methods
    {
        void* reserved[2];
        void (*GetSize)(Image*, int&, int&);
        void* slot3;
        void (*SetSize)(Image*, int, int);
        void (*SetColor)(Image*, Color);
        void* unused[32];
        void (*SetFont)(Image*, int);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots1[26];
        bool (*IsProportional)(Panel*);
        void* slots28[38];
        void (*SetBgColor)(Panel*, Color);
        void* slots67[5];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slot73;
        void (*SetBorder)(Panel*, void*);
        void* slots75[17];
        Color* (*GetColorOrDefault)(Panel*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(Panel*, Color*, const char*, Scheme*);
        void* slots94[160];
        void (*SetFont)(Panel*, int);
    }* methods;

    byte reserved[0xb8];
    struct Override
    {
        void* name;
        Color* value;
        byte reserved[6];
        bool active;
    }* overrides;
    s64 capacity, grow;
    int count;
    byte pad[8];
    Color background;
    byte pad1[0x2da - 0xe8];
    Color titleBg, disabledBg, text, disabledText, focusBg, inactiveBg;
    byte pad2[6];
    Image* title;
    byte pad3[0x48];
    Panel* buttons[4];
    byte pad4[0x10];
    float transition, focusTransition;
    int insetX, insetY, titleX;
    byte pad5[12];
    int font;
    byte flags, style;

    FORCEINLINE void Apply(Color& target, const Color& value)
    {
        for (int i = 0; i < count; ++i)
            if (overrides[i].active && overrides[i].value == &target)
                return;
        target = value;
    }
};
extern "C" void ApplyPanelScheme_1404C98C0(Panel*, Scheme*);
extern "C" double ParseDouble_1411B2F0C(const char*);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" void SetTitleVisible_1404A5640(Panel*, bool);
}

// @decomp va=0x1404A6860 symbol=Frame_ApplyScheme_1404A6860 status=cleaned name=vgui::Frame::ApplySchemeSettings subsys=vgui_and_input
extern "C" void Frame_ApplyScheme_1404A6860(Panel* self, Scheme* scheme)
{
    ApplyPanelScheme_1404C98C0(self, scheme);
    {
        union { Color color; int height; };
        self->Apply(self->text, *self->methods->GetColor(self, &color, "FrameTitleBar.TextColor", scheme));
        self->Apply(self->titleBg, *self->methods->GetColor(self, &color, "FrameTitleBar.BgColor", scheme));
        self->Apply(self->disabledText, *self->methods->GetColor(self, &color, "FrameTitleBar.DisabledTextColor", scheme));
        self->Apply(self->disabledBg, *self->methods->GetColor(self, &color, "FrameTitleBar.DisabledBgColor", scheme));

        const char* name = (self->style & 8)
            ? scheme->methods->GetResourceString(scheme, "FrameTitleBar.SmallFont")
            : scheme->methods->GetResourceString(scheme, "FrameTitleBar.Font");
        int font = self->font;
        if (!font)
        {
            if (!name || !*name)
                name = "Default";
            font = scheme->methods->GetFont(scheme, name, self->methods->IsProportional(self));
        }
        self->title->methods->SetFont(self->title, font);
        {
            Image* title = self->title;
            int width;
            title->methods->GetSize(title, width, height);
            title->methods->SetSize(title, width, height);
        }

        int symbols = (self->style & 8)
            ? scheme->methods->GetFont(scheme, "MarlettSmall", self->methods->IsProportional(self))
            : scheme->methods->GetFont(scheme, "Marlett", self->methods->IsProportional(self));
        self->buttons[0]->methods->SetFont(self->buttons[0], symbols);
        self->buttons[1]->methods->SetFont(self->buttons[1], symbols);
        self->buttons[2]->methods->SetFont(self->buttons[2], symbols);
        self->buttons[3]->methods->SetFont(self->buttons[3], symbols);
        self->transition = static_cast<float>(ParseDouble_1411B2F0C(scheme->methods->GetResourceString(scheme, "Frame.TransitionEffectTime")));
        self->focusTransition = static_cast<float>(ParseDouble_1411B2F0C(scheme->methods->GetResourceString(scheme, "Frame.FocusTransitionEffectTime")));
        self->Apply(self->focusBg, *scheme->methods->ColorFor(scheme, &color, "Frame.BgColor", self->background));
        self->Apply(self->inactiveBg, *scheme->methods->ColorFor(scheme, &color, "Frame.OutOfFocusBgColor", self->focusBg));
    }
    if (auto inset = scheme->methods->GetResourceString(scheme, "Frame.ClientInsetX"))
        self->insetX = ParseInteger_1411ADD80(inset);
    if (auto inset = scheme->methods->GetResourceString(scheme, "Frame.ClientInsetY"))
        self->insetY = ParseInteger_1411ADD80(inset);
    if (auto inset = scheme->methods->GetResourceString(scheme, "Frame.TitleTextInsetX"))
        self->titleX = ParseInteger_1411ADD80(inset);
    self->methods->SetBgColor(self, self->focusBg);
    self->methods->SetBorder(self, scheme->methods->Border(scheme, "FrameBorder"));
    SetTitleVisible_1404A5640(self, (self->flags & 4) != 0);
}
} // namespace src_m0

// --- Merged from zqui_label_scheme.cpp ---
namespace src_m1 {
namespace
{
struct Scheme
{
    struct Table
    {
        void* slot;
        const char* (*Resource)(Scheme*, const char*);
        void* gap;
        int (*Font)(Scheme*, const char*, bool);
    }* methods;
};
struct Image
{
    struct Table
    {
        void* pad[2];
        void (*Content)(Image*, int&, int&);
        void* gap;
        void (*SetSize)(Image*, int, int);
    }* methods;
    byte pad[0x320];
    bool dirty;
};
struct Panels
{
    struct Table
    {
        void* pad[12];
        void (*Size)(Panels*, void*, int&, int&);
        void* gap[44];
        void (*Priority)(Panels*, void*, int);
    }* methods;
};
struct Entry { Image* image; s64 data; };
struct Label
{
    struct Table
    {
        void* (*Handle)(Label*);
        void* pad[26];
        bool (*Proportional)(Label*);
        void* gap[38];
        void (*Background)(Label*, u32);
        void (*Foreground)(Label*, u32);
        void* gap2[25];
        u32* (*Color)(Label*, u32*, const char*, Scheme*);
        void* gap3[151];
        void (*Disabled1)(Label*, u32);
        void (*Disabled2)(Label*, u32);
        void* gap4[3];
        bool (*RuiFont)(Label*, const char*);
        void* slot;
        void (*RuiHeight)(Label*, int);
        void* slot2;
        void (*SetFont)(Label*, int);
        int (*Font)(Label*);
    }* methods;
    byte pad[0x280];
    Image* image;
    Entry* entries;
    s64 capacity, grow;
    int count;
    int gap;
    int x, y;
    byte gap2[8];
    u32 selected;
    int index, style;
    byte gap3[0x14];
    const char* font;
    const char* xbox;
    int xboxFont;
    byte gap4[2];
    bool wrap, center, unused, wide, doWide, tall, doTall;
    byte gap5[3];
    u16 rui;
    int height;
};
static FORCEINLINE u32 Get(Label* self, const char* name, Scheme* scheme)
{
    u32 temp;
    return *self->methods->Color(self, &temp, name, scheme);
}
extern "C" Panels* panels_14D40B358;
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" void Base_1404C98C0(Label*, Scheme*);
extern "C" void Wrap_140500DC0(Image*);
extern "C" void Layout_1404AE230(Label*);
}

// @decomp va=0x1404ACC20 symbol=Label_Scheme_1404ACC20 status=cleaned name=vgui::Label::ApplySchemeSettings subsys=vgui_and_input
extern "C" void Label_Scheme_1404ACC20(Label* self, Scheme* scheme)
{
    Base_1404C98C0(self, scheme);
    if (!self->rui)
        self->methods->RuiFont(self, scheme->methods->Resource(scheme, "Label.RuiFont"));
    if (!self->height)
        self->methods->RuiHeight(self, ParseInteger_1411ADD80(scheme->methods->Resource(scheme, "Label.RuiFontHeight")));
    if (self->font && !self->methods->RuiFont(self, self->font))
        self->methods->SetFont(self, scheme->methods->Font(scheme, self->font, self->methods->Proportional(self)));
    if (!self->methods->Font(self))
        self->methods->SetFont(self, scheme->methods->Font(scheme, "Default", self->methods->Proportional(self)));
    self->xboxFont = self->xbox ? scheme->methods->Font(scheme, self->xbox, self->methods->Proportional(self)) : 0;
    if (!self->wrap && !self->center)
    {
        int w, h;
        self->image->methods->Content(self->image, w, h);
        self->image->methods->SetSize(self->image, w, h);
        self->image->dirty = false;
    }
    else
    {
        int w, h;
        auto panels = panels_14D40B358;
        panels->methods->Size(panels, self->methods->Handle(self), w, h);
        w -= self->x;
        self->image->methods->SetSize(self->image, w, h);
        Wrap_140500DC0(self->image);
    }
    self->doWide = self->wide;
    self->doTall = self->tall;
    Layout_1404AE230(self);
    for (int i = 0; i < self->count; ++i)
        if (self->entries[i].image && i != self->index)
            self->entries[i].image = nullptr;
    auto color = Get(self, "Label.DisabledFgColor1", scheme);
    self->methods->Disabled1(self, color);
    color = Get(self, "Label.DisabledFgColor2", scheme);
    self->methods->Disabled2(self, color);
    color = Get(self, "Label.BgColor", scheme);
    self->methods->Background(self, color);
    switch (self->style)
    {
    case 1: color = Get(self, "Label.TextDullColor", scheme); self->methods->Foreground(self, color); break;
    case 2: color = Get(self, "Label.TextBrightColor", scheme); self->methods->Foreground(self, color); break;
    default: color = Get(self, "Label.TextColor", scheme); self->methods->Foreground(self, color); break;
    }
    self->selected = Get(self, "Label.SelectedTextColor", scheme);
    auto panels = panels_14D40B358;
    panels->methods->Priority(panels, self->methods->Handle(self), ParseInteger_1411ADD80(scheme->methods->Resource(scheme, "Label.CursorPriority")));
}
} // namespace src_m1

// --- Merged from zqui_list_scheme.cpp ---
namespace src_m2 {
// Source Engine vgui: vgui::ListPanel::ApplySchemeSettings implementation.

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* (*Border)(Scheme*, const char*);
        int (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<volatile unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};

struct Image
{
    struct Methods
    {
        void* reserved[5];
        void (*SetColor)(Image*, Color);
        void* unused[32];
        void (*SetFont)(Image*, int);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots1[26];
        bool (*IsProportional)(Panel*);
        void* slots28[38];
        void (*SetBgColor)(Panel*, Color);
        void* slots67[5];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slot73;
        void (*SetBorder)(Panel*, void*);
        void* slots75[17];
        Color* (*GetColorOrDefault)(Panel*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(Panel*, Color*, const char*, Scheme*);
        void* slots94[186];
        void (*SetFont)(Panel*, int);
    }* methods;
    byte reserved[0x358 - 8];
    Image* image;
    void* unused;
    Panel* child;
    byte pad[0x385 - 0x370];
    byte flags;
    byte pad2[0x3cc - 0x386];
    float maxScrollVelocity, joystickDeadZone;
    byte pad3[8];
    Color text, disabledText, selectedText, disabledSelectedText, selectedBg, mouseOverBg;
    byte pad4[12];
    Image* emptyImage;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[57];
        void (*SetCursorPriority)(PanelManager*, void*, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void ApplyPanelScheme_1404C98C0(Panel*, Scheme*);
extern "C" double ParseDouble_1411B2F0C(const char*);
extern "C" int ParseInteger_1411ADD80(const char*);
}

// @decomp va=0x1404b47e0 symbol=ListPanel_ApplyScheme_1404B47E0 status=cleaned name=vgui::ListPanel::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ApplyScheme_1404B47E0(Panel* self, Scheme* scheme)
{
    self->child->methods->InvalidateLayout(self->child, true, false);
    ApplyPanelScheme_1404C98C0(self, scheme);
    {
        Color color;
        self->methods->SetBgColor(self, *self->methods->GetColor(self, &color, "ListPanel.BgColor", scheme));
        self->methods->SetBorder(self, scheme->methods->Border(scheme, "ButtonDepressedBorder"));
        auto childMethods = self->child->methods;
        Color bg = *self->methods->GetColor(self, &color, "ListPanel.BgColor", scheme);
        childMethods->SetBgColor(self->child, bg);
        self->text = *self->methods->GetColor(self, &color, "ListPanel.TextColor", scheme);
        self->disabledText = *self->methods->GetColorOrDefault(self, &color, "ListPanel.DisabledTextColor", self->text, scheme);
        self->selectedText = *self->methods->GetColorOrDefault(self, &color, "ListPanel.SelectedTextColor", self->text, scheme);
        self->disabledSelectedText = *self->methods->GetColorOrDefault(self, &color, "ListPanel.DisabledSelectedTextColor", self->text, scheme);
        self->mouseOverBg = *self->methods->GetColor(self, &color, "ListPanel.MouseOverBgColor", scheme);
        self->selectedBg = *self->methods->GetColor(self, &color, "ListPanel.SelectedBgColor", scheme);
        auto emptyMethods = self->emptyImage->methods;
        Color empty = *self->methods->GetColor(self, &color, "ListPanel.EmptyListInfoTextColor", scheme);
        emptyMethods->SetColor(self->emptyImage, empty);
    }
    if (!(self->flags & 1))
    {
        self->methods->SetFont(self, scheme->methods->GetFont(scheme, "Default", self->methods->IsProportional(self)));
        auto emptyMethods = self->emptyImage->methods;
        int font = scheme->methods->GetFont(scheme, "Default", self->methods->IsProportional(self));
        emptyMethods->SetFont(self->emptyImage, font);
        auto methods = self->image->methods;
        font = scheme->methods->GetFont(scheme, "Default", self->methods->IsProportional(self));
        methods->SetFont(self->image, font);
    }
    self->joystickDeadZone = float(ParseDouble_1411B2F0C(scheme->methods->GetResourceString(scheme, "ListPanel.JoystickDeadZone")));
    float velocity = (float)ParseDouble_1411B2F0C(scheme->methods->GetResourceString(scheme, "ListPanel.MaxScrollVel"));
    self->maxScrollVelocity = velocity;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    int priority = ParseInteger_1411ADD80(scheme->methods->GetResourceString(scheme, "ListPanel.CursorPriority"));
    methods->SetCursorPriority(manager, self->methods->Handle(self), priority);
}
} // namespace src_m2

// --- Merged from zqui_load_borders.cpp ---
namespace src_m3 {
namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

struct KeyValues
{
    unsigned symbol;
    byte reserved[0x24];
    byte type, unused;
    u16 symbolHigh;
    int extra;
    KeyValues* peer;
    KeyValues* child;
};
struct System
{
    struct Methods
    {
        void* slots[4];
        const char* (*Name)(System*, unsigned);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[52];
        int (*Texture)(Surface*, bool);
    }* methods;
};
extern "C" System keys_141F105C0;
extern "C" Surface* surface_14D410958;
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* String_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Compare_140466D30(const char*, const char*);
struct Scheme;
struct Border
{
    struct Methods
    {
        void* slots[6];
        void (*Apply)(Border*, Scheme*, KeyValues*);
        void* slot7;
        void (*SetName)(Border*, const char*);
    }* methods;
};
extern "C" Border::Methods border_141399490, image_141398A20, scalable_141398E30;
struct ImageBorder : Border
{
    byte reserved[0x10];
    void* name;
    int mode, texture;
    byte pad[8];
    void* image;
    byte tail[8];
};
struct ScalableBorder : Border
{
    int insets[4];
    void* name;
    int mode;
    int offsets[4];
    int texture;
    byte reserved[8];
    void* image;
    byte flags;
    byte color[4];
};
struct PlainBorder : Border
{
    int insets[4];
    void* name;
    u64 lines[8];
    int type;
};
struct Entry
{
    Border* border;
    int symbol;
    bool alias;
};
struct Scheme
{
    struct Methods
    {
        void* slots[2];
        Border* (*GetBorder)(Scheme*, const char*);
    }* methods;
    byte reserved[0x48];
    KeyValues* settings;
    byte gap[0x20];
    Entry* data;
    s64 capacity, grow;
    int count;
    Border* base;
    KeyValues* borders;

    template<bool alias> static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            if (!alias)
            {
                return prior - prior % nGrowSize + nGrowSize;
            }
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template<bool alias> FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc<alias>(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Entry*& storage = data;
        if (storage)
            data = static_cast<Entry*>(Memory()->Reallocate(storage, capacity * sizeof(Entry)));
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            data = static_cast<Entry*>(Memory()->Allocate(bytes));
        }
    }

    template<bool alias> FORCEINLINE int Append()
    {
        int index = count;
        s64 needed = index + 1;
        if (needed - capacity > 0)
            EnsureCapacity<alias>(needed);
        ++count;
        return index;
    }
};
static FORCEINLINE Border* Build(KeyValues* key)
{
    Border* result = nullptr;
    const char* kind = String_140474AE0(key, "bordertype", nullptr);
    if (kind && *kind)
    {
        if (!Compare_140466D30(kind, "image"))
        {
            auto border = static_cast<ImageBorder*>(Memory()->Allocate(sizeof(ImageBorder)));
            if (border)
            {
                border->methods = &image_141398A20;
                border->name = nullptr;
                border->mode = 1;
                border->image = nullptr;
                border->texture = surface_14D410958->methods->Texture(surface_14D410958, false);
            }
            else
                border = nullptr;
            result = border;
        }
        else if (!Compare_140466D30(kind, "scalable_image"))
        {
            auto border = static_cast<ScalableBorder*>(Memory()->Allocate(sizeof(ScalableBorder)));
            if (border)
            {
                border->methods = &scalable_141398E30;
                border->color[0] = 0;
                border->color[1] = 0;
                border->color[2] = 0;
                border->color[3] = 0;
                border->insets[0] = 0;
                border->insets[1] = 0;
                border->insets[2] = 0;
                border->insets[3] = 0;
                border->name = nullptr;
                border->mode = 1;
                border->offsets[0] = 0;
                border->offsets[1] = 0;
                border->offsets[2] = 0;
                border->offsets[3] = 0;
                border->image = nullptr;
                border->texture = surface_14D410958->methods->Texture(surface_14D410958, false);
            }
            else
                border = nullptr;
            result = border;
        }
        else
            kind = nullptr;
    }
    if (!kind || !*kind)
    {
        auto border = static_cast<PlainBorder*>(Memory()->Allocate(sizeof(PlainBorder)));
        if (border)
        {
            border->methods = &border_141399490;
            border->insets[0] = 0;
            border->insets[1] = 0;
            border->insets[2] = 0;
            border->insets[3] = 0;
            border->name = nullptr;
            border->type = 0;
            memset(border->lines, 0, sizeof(border->lines));
        }
        else
            border = nullptr;
        result = border;
    }
    return result;
}
}

// @decomp va=0x140526780 symbol=LoadBorders_140526780 status=cleaned name=vgui::Scheme::LoadBorders subsys=vgui_and_input
extern "C" void LoadBorders_140526780(Scheme* self)
{
    self->borders = Find_1404744E0(self->settings, "Borders", true);
    for (auto key = self->borders ? self->borders->child : nullptr; key; key = key->peer)
    {
        if (key->type == 1)
            continue;
        int index = self->Append<false>();
        auto border = Build(key);
        unsigned symbol = (key->symbolHigh << 8) | (key->symbol >> 24);
        const char* name = keys_141F105C0.methods->Name(&keys_141F105C0, symbol);
        border->methods->SetName(border, name);
        border->methods->Apply(border, self, key);
        self->data[index].border = border;
        self->data[index].alias = false;
        self->data[index].symbol = key->symbol & 0xffffff;
    }
    for (auto key = self->borders ? self->borders->child : nullptr; key; key = key->peer)
    {
        if (key->type != 1)
            continue;
        auto border = self->methods->GetBorder(self, String_140474AE0(key, nullptr, ""));
        int index = self->Append<true>();
        self->data[index].border = border;
        self->data[index].alias = true;
        self->data[index].symbol = key->symbol & 0xffffff;
    }
    self->base = self->methods->GetBorder(self, "BaseBorder");
}
} // namespace src_m3

// --- Merged from zqui_menuitem_wide.cpp ---
namespace src_m4 {
// VGUI: constructs a vgui::MenuItem control and registers its default handlers (wide-string text).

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
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct Button
{
    Methods* methods;
    byte pad[0x318];
    u16 flags;
    byte pad2[0xe];
    int activation;
    byte gapToImages[0x1c];
    void* images[4];
    byte pad3[0x10];
    struct State
    {
        void* data;
        long long capacity;
        long long grow;
        int count;
    } states[7];
};
extern "C" Methods g_Methods_141370EA0;
extern "C" const char* ClassName_140496F80();
extern "C" void Label_Init_1404AAE00(Button*, void*, const char*, const wchar_t*);
extern "C" void SetupButton_140497820(Button*);

static bool g_MessagesRegistered_1696CC6E2;
static bool g_AnimationsRegistered_1696CC6E1;
static bool g_VariablesRegistered_1696CC6E8;
extern "C" void PressButton_14049A320();
static bool g_PressButton_1696CC6D5;
extern "C" void Hotkey_14049A308();
static bool g_Hotkey_1696CC6D6;
extern "C" void SetAsDefaultButton_14049A314();
static bool g_SetAsDefaultButton_1696CC6D4;
extern "C" void SetAsCurrentDefaultButton_14049A32C();
static bool g_SetAsCurrentDefaultButton_1696CC6D7;
extern "C" void SetState_140496C48();
static bool g_SetState_1696CC6E0;

extern "C"
{
// The wide constructor takes the same optional target and command as the narrow overload.
static DECOMP_NOINLINE Button* Button_Wide_140497440(Button* self, void* parent, const char* name, const wchar_t* text, void*, const char*)
{
    Label_Init_1404AAE00(self, parent, name, text);
    self->methods = &g_Methods_141370EA0;
    if (!g_MessagesRegistered_1696CC6E2)
    {
        g_MessagesRegistered_1696CC6E2 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
    }

    if (!g_AnimationsRegistered_1696CC6E1)
    {
        g_AnimationsRegistered_1696CC6E1 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
    }

    if (!g_VariablesRegistered_1696CC6E8)
    {
        g_VariablesRegistered_1696CC6E8 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Button");
        entry->className = ClassName_140496F80;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
    }

    Install(g_PressButton_1696CC6D5, "Button", "PressButton", PressButton_14049A320);
    Install(g_Hotkey_1696CC6D6, "Button", "Hotkey", Hotkey_14049A308);
    Install(g_SetAsDefaultButton_1696CC6D4, "Button", "SetAsDefaultButton", SetAsDefaultButton_14049A314, "state");
    Install(g_SetAsCurrentDefaultButton_1696CC6D7, "Button", "SetAsCurrentDefaultButton", SetAsCurrentDefaultButton_14049A32C, "state");
    Install(g_SetState_1696CC6E0, "Button", "SetState", SetState_140496C48, "state");
    self->flags = 0;
    self->images[0] = nullptr;
    self->images[1] = nullptr;
    self->images[2] = nullptr;
    self->images[3] = nullptr;
    for (auto* next = self->states; next != self->states + 7; ++next)
    {
        auto& state = *next;
        state.data = nullptr;
        state.capacity = 0;
        state.grow = 0;
        state.count = 0;
    }
    SetupButton_140497820(self);
    return self;
}
}

struct MenuItem : Button
{
    byte gap[16];
    void* subMenu;
    bool checkable;
    byte pad3[0x1f];
    void* icon;
    void* check;
};
extern "C" Methods g_Methods_14137FF08;
extern "C" const char* ClassName_1404BC400();
extern "C" void SetupMenuItem_1404BCD20(MenuItem*);
static bool g_MessagesRegistered_1696CC8E1;
static bool g_AnimationsRegistered_1696CC8F0;
static bool g_VariablesRegistered_1696CC901;
extern "C" void MenuClose_1404BDBB0();
static bool g_MenuClose_1696CC8E2;
extern "C" void ArmItem_140496BE8();
static bool g_ArmItem_1696CC900;
extern "C" void DisarmItem_140496C54();
static bool g_DisarmItem_1696CC8E3;
extern "C" void KeyModeSet_140496BF4();
static bool g_KeyModeSet_1696CC8E8;
}

// @decomp va=0x1404bc9f0 symbol=MenuItem_Wide_1404BC9F0 status=cleaned name=MenuItem::MenuItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuItem* MenuItem_Wide_1404BC9F0(MenuItem* self, void* parent, const char* name, const wchar_t* text, void* subMenu, bool checkable)
{
    Button_Wide_140497440(self, parent, name, text, nullptr, nullptr);
    self->methods = &g_Methods_14137FF08;
    if (!g_MessagesRegistered_1696CC8E1)
    {
        g_MessagesRegistered_1696CC8E1 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "MenuItem");
        entry->className = ClassName_1404BC400;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Button");
    }

    if (!g_AnimationsRegistered_1696CC8F0)
    {
        g_AnimationsRegistered_1696CC8F0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "MenuItem");
        entry->className = ClassName_1404BC400;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Button");
    }

    if (!g_VariablesRegistered_1696CC901)
    {
        g_VariablesRegistered_1696CC901 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "MenuItem");
        entry->className = ClassName_1404BC400;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Button");
    }

    Install(g_MenuClose_1696CC8E2, "MenuItem", "MenuClose", MenuClose_1404BDBB0);
    Install(g_ArmItem_1696CC900, "MenuItem", "ArmItem", ArmItem_140496BE8);
    Install(g_DisarmItem_1696CC8E3, "MenuItem", "DisarmItem", DisarmItem_140496C54);
    Install(g_KeyModeSet_1696CC8E8, "MenuItem", "KeyModeSet", KeyModeSet_140496BF4);
    self->subMenu = subMenu;
    self->checkable = checkable;
    self->activation = 2;
    self->check = nullptr;
    self->icon = nullptr;
    SetupMenuItem_1404BCD20(self);
    return self;
}
} // namespace src_m4

// --- Merged from zqui_panel_deleted.cpp ---
namespace src_m5 {
namespace {
struct KeyValues;
struct Client {
    struct Methods {
        void* slots[5];
        void (*Repaint)(Client*);
        void* slots6[7];
        void (*InternalFocusChanged)(Client*, bool);
        void* slots14[4];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[6];
        bool (*IsPopup)(Panel*);
        void* slots7[38];
        Panel* (*GetParent)(Panel*);
        void* slots46[2];
        bool (*HasParent)(Panel*, Panel*);
        const char* (*Name)(Panel*);
        void* slots50[2];
        void (*SendMessage)(Panel*, KeyValues*, Panel*);
        void* slots53[3];
        bool (*IsMouseInputEnabled)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    Panel* root;
    byte pad[0x4f8];
    Panel* keyFocus;
    Panel* previous;
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x1a];
    u16 flags;
    int reserved;
    Panel* subtree;
    Panel* listener;
    Panel** listeners;
    s64 capacity, grow;
    int count;
    byte pad4a[0x4c];
    int current;
    int next;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;
    byte pad2[0x10];
    int first;
    byte gap[0x2c];
    int debug;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[16];
        void (*DPrintf)(VGui*, const char*, ...);
        void* slots17[6];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
}

extern "C" void (*OnFocusChanged_14D410968)(Panel*, Panel*);
extern "C" void SetCapture_14051D730(Input*, Panel*);
extern "C" void RemovePanel_14051C860(Input*, Panel*, InputContext*);
static FORCEINLINE void Remove(InputContext& context, Panel* panel)
{
    int index = -1;
    for (int i = 0; i < context.count; ++i)
    {
        if (context.listeners[i] == panel)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
        return;
    int n = context.count;
    s64 move = n - index - 1;
    if (move > 0)
    {
        memmove(&context.listeners[index], &context.listeners[index + 1], move * sizeof(Panel*));
        n = context.count;
    }
    context.count = n - 1;
}

// @decomp va=0x14051ca10 symbol=Input_Deleted_14051CA10 status=cleaned name=vgui::Input::PanelDeleted subsys=vgui_and_input
extern "C" void Input_Deleted_14051CA10(Input* self, Panel* panel)
{
    for (int i = self->first; i != -1; i = self->contexts[i].next)
    {
        auto& ctx = self->contexts[i];
        if (ctx.keyFocus == panel)
        {
            if (self->debug > 0)
                vgui_1641E5740.methods->DPrintf(&vgui_1641E5740, "removing kb focus %s\n",
                    ctx.keyFocus ? ctx.keyFocus->methods->Name(ctx.keyFocus) : "(no name)");
            ctx.keyFocus = nullptr;
            if (OnFocusChanged_14D410968)
                OnFocusChanged_14D410968(panel, nullptr);
        }
        if (ctx.over == panel)
            ctx.over = nullptr;
        if (ctx.previous == panel)
            ctx.previous = nullptr;
        if (ctx.focus == panel)
            ctx.focus = nullptr;
        if (ctx.capture == panel)
        {
            SetCapture_14051D730(self, nullptr);
            ctx.capture = nullptr;
        }
        if (ctx.modal == panel)
            self->Current()->modal = nullptr;
        if (ctx.listener == panel)
            ctx.listener = nullptr;
        if (ctx.subtree == panel)
        {
            ctx.subtree = nullptr;
            ctx.flags = 0;
        }
        Remove(ctx, panel);
    }
    RemovePanel_14051C860(self, panel, &self->fallback);
}
} // namespace src_m5

// --- Merged from zqui_panel_get.cpp ---
namespace src_m6 {
namespace
{

struct Color { byte r,g,b,a; };
struct KeyValues
{
    byte pad[24];
    union
    {
        int value;
        Color color;
    };
    byte gap[12];
    byte type;
};
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void SetBool(KeyValues* keys, const char* name, bool number)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->value = number ? 1 : 0;
        key->type = 2;
    }
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, int number)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->value = number;
        key->type = 2;
    }
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, const char* text)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
        SetString_140474FD0(key, text);
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, Color color)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->type = 6;
        reinterpret_cast<byte*>(&key->value)[0] = reinterpret_cast<byte*>(&color)[0];
        reinterpret_cast<byte*>(&key->value)[1] = reinterpret_cast<byte*>(&color)[1];
        reinterpret_cast<byte*>(&key->value)[2] = reinterpret_cast<byte*>(&color)[2];
        reinterpret_cast<byte*>(&key->value)[3] = reinterpret_cast<byte*>(&color)[3];
    }
}
struct Screen
{
    struct Table
    {
        void* slots[53];
        void (*Size)(Screen*, int&, int&);
    }* methods;
};
extern "C" Screen* screen_14D40B3B0;
struct Panels
{
    struct Table
    {
        void* pad[3];
        void (*Pos)(Panels*, void*, int&, int&);
        void* gap[8];
        void (*Size)(Panels*, void*, int&, int&);
        void* pad2[5];
        int (*Z)(Panels*, void*);
    }* methods;
};
struct Manager
{
    struct Table
    {
        void* pad[15];
        void* slot;
        int (*Scale)(Manager*, int, int);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Manager* manager_14D40B3A8;

struct Tip
{
    struct Table
    {
        void* slots[2];
        const char* (*Get)(Tip*);
    }* methods;
};
struct Symbol
{
    byte pad[8];
    u16 pool, offset;
};
extern "C" Symbol* symbols_141F0A878;
extern "C" char** pools_141F0A8B0;
struct Override
{
    const char* name;
    void* data;
    Color color;
    u16 symbol;
    bool active;
};
struct Text
{
    char* data;
    s64 capacity, grow, length;
};
extern "C" void Grow_1401C8320(Text*, s64);
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* gap[21];
        int (*Tab)(Panel*);
        void* gap2[2];
        const char* (*Name)(Panel*);
        int (*Scheme)(Panel*);
        bool (*Proportional)(Panel*);
        void* gap3[11];
        bool (*Visible)(Panel*);
        void* gap4[23];
        bool (*Enabled)(Panel*);
    }* methods;
    byte pad[0x38];
    Tip* tooltip;
    byte gap[0x28];
    Text field;
    byte gap2[0x30];
    Override* overrides;
    size_t capacity, grow;
    int count;
    byte gap3[0x1c];
    u16 flags;
    byte corner : 4;
    byte gap4[5];
    byte resize : 4;
    byte gap5[15];
    const char* sibling;
    byte siblingCorner, pinCorner;
    byte gap6[0x116];
    byte rounded;
    FORCEINLINE void Scale(int& value)
    {
        auto manager = manager_14D40B3A8;
        value = manager->methods->Scale(manager, methods->Scheme(this), value);
    }
};
}

// @decomp va=0x1404CBD80 symbol=Panel_GetSettings_1404CBD80 status=cleaned name=vgui::Panel::GetSettings subsys=vgui_and_input
extern "C" void Panel_GetSettings_1404CBD80(Panel* self, KeyValues* keys)
{
    Set(keys, "ControlName", self->methods->Name(self));
    auto& field = self->field;
    if (!field.length)
    {
        field.length = 1;
        _ReadWriteBarrier();
        if (field.capacity < 1)
        {
            Grow_1401C8320(&field, 1 - field.capacity);
            if (field.capacity < 1)
                field.length = field.capacity;
        }
        *field.data = 0;
    }
    Set(keys, "fieldName", field.data);
    int sw, sh, x, y, w, h;
    screen_14D40B3B0->methods->Size(screen_14D40B3B0, sw, sh);
    auto panels = panels_14D40B358;
    panels->methods->Pos(panels, self->methods->Handle(self), x, y);
    if (self->methods->Proportional(self))
    {
        self->Scale(x);
        self->Scale(y);
    }
    if (self->flags & 4)
    {
        char buffer[32];
        x = sw - x;
        Format_14047CBE0(buffer, sizeof(buffer), "r%d", x);
        Set(keys, "xpos", buffer);
    }
    else if (self->flags & 8)
    {
        char buffer[32];
        x = x + sw / 2;
        Format_14047CBE0(buffer, sizeof(buffer), "c%d", x);
        Set(keys, "xpos", buffer);
    }
    else if (self->flags & 512)
    {
        char buffer[32];
        x = x / sw;
        Format_14047CBE0(buffer, sizeof(buffer), "%%%d", x);
        Set(keys, "xpos", buffer);
    }
    else
        Set(keys, "xpos", x);
    if (self->flags & 16)
    {
        char buffer[32];
        y = sh - y;
        Format_14047CBE0(buffer, sizeof(buffer), "r%d", y);
        Set(keys, "ypos", buffer);
    }
    else if (self->flags & 32)
    {
        char buffer[32];
        y = y + sh / 2;
        Format_14047CBE0(buffer, sizeof(buffer), "c%d", y);
        Set(keys, "ypos", buffer);
    }
    else if (self->flags & 1024)
    {
        char buffer[32];
        y = y / sh;
        Format_14047CBE0(buffer, sizeof(buffer), "%%%d", y);
        Set(keys, "ypos", buffer);
    }
    else
        Set(keys, "ypos", y);
    if (self->tooltip && strlen(self->tooltip->methods->Get(self->tooltip)))
        Set(keys, "tooltiptext", self->tooltip->methods->Get(self->tooltip));
    panels = panels_14D40B358;
    panels->methods->Size(panels, self->methods->Handle(self), w, h);
    if (self->methods->Proportional(self))
    {
        self->Scale(w);
        self->Scale(h);
    }
    panels = panels_14D40B358;
    int z = panels->methods->Z(panels, self->methods->Handle(self));
    if (z)
        Set(keys, "zpos", z);
    if (self->flags & 64)
    {
        char buffer[32];
        w = sw - w;
        Format_14047CBE0(buffer, sizeof(buffer), "f%d", w);
        Set(keys, "wide", buffer);
    }
    else if (self->flags & 2048)
    {
        char buffer[32];
        w = w / sw;
        Format_14047CBE0(buffer, sizeof(buffer), "%%%d", w);
        Set(keys, "wide", buffer);
    }
    else
        Set(keys, "wide", w);
    if (self->flags & 4096)
    {
        char buffer[32];
        h = h / sh;
        Format_14047CBE0(buffer, sizeof(buffer), "%%%d", h);
        Set(keys, "tall", buffer);
    }
    else
        Set(keys, "tall", h);
    Set(keys, "AutoResize", self->resize);
    Set(keys, "PinCorner", self->corner);
    Set(keys, "RoundedCorners", self->rounded);
    Set(keys, "pin_to_sibling", self->sibling);
    Set(keys, "pin_corner_to_sibling", self->pinCorner);
    Set(keys, "pin_to_sibling_corner", self->siblingCorner);
    SetBool(keys, "visible", self->methods->Visible(self));
    SetBool(keys, "enabled", self->methods->Enabled(self));
    Set(keys, "tabPosition", self->methods->Tab(self));
    for (int i = 0; i < self->count; ++i)
    {
        auto& item = self->overrides[i];
        if (!item.active)
            continue;
        if (item.symbol != 0xffff)
        {
            auto& sym = symbols_141F0A878[item.symbol];
            Set(keys, item.name, pools_141F0A8B0[sym.pool] + sym.offset + 18);
        }
        else
            Set(keys, item.name, item.color);
    }
}
} // namespace src_m6

// --- Merged from zqui_panel_resize.cpp ---
namespace src_m7 {
namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}

static FORCEINLINE int Get(KeyValues* keys, const char* name, int fallback = 0)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : fallback;
}

struct Panels
{
    struct Table
    {
        void* pad[3];
        void (*Pos)(Panels*, void*, int&, int&);
        void* gap[8];
        void (*Size)(Panels*, void*, int&, int&);
    }* methods;
};
struct Manager
{
    struct Table
    {
        void* pad[15];
        int (*Scale)(Manager*, int, int);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Manager* manager_14D40B3A8;
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* pad[25];
        int (*Scheme)(Panel*);
        bool (*Proportional)(Panel*);
        void* gap[18];
        Panel* (*Parent)(Panel*);
    }* methods;
    byte pad[0xe4];
    short x, y, dx, dy;
    byte gap[6];
    byte corner : 4;
    byte gap2[5];
    byte resize : 4;
    FORCEINLINE void Size(int& w, int& h)
    {
        auto panels = panels_14D40B358;
        panels->methods->Size(panels, methods->Handle(this), w, h);
    }
};
static FORCEINLINE void Override(Panel* self, KeyValues* keys, const char* name, int& offset)
{
    if (FindKey_1404744E0(keys, name, false))
    {
        auto manager = manager_14D40B3A8;
        offset = manager->methods->Scale(manager, self->methods->Scheme(self), Get(keys, name));
    }
}
}

// @decomp va=0x1404C9D50 symbol=Panel_Resize_1404C9D50 status=cleaned name=vgui::Panel::ApplyAutoResizeSettings subsys=vgui_and_input
extern "C" void Panel_Resize_1404C9D50(Panel* self, KeyValues* keys)
{
    int x, y, w, h;
    auto panels = panels_14D40B358;
    panels->methods->Pos(panels, self->methods->Handle(self), x, y);
    self->Size(w, h);
    int resize = Get(keys, "AutoResize");
    int corner = Get(keys, "PinCorner", 10);
    int pw = w, ph = h;
    auto parent = self->methods->Parent(self);
    if (parent)
        parent->Size(pw, ph);
    int px = 0, py = 0, dx = 0, dy = 0;
    switch (corner)
    {
    case 0:
        px = x; py = y;
        dx = x - pw + w; dy = y - ph + h;
        break;
    case 1:
        px = w - pw + x; py = y;
        dx = x; dy = y - ph + h;
        break;
    case 2:
        px = x; py = h - ph + y;
        dx = x - pw + w; dy = y;
        break;
    case 3:
        px = w - pw + x; py = h - ph + y;
        dx = x; dy = y;
        break;
    }
    if (self->methods->Proportional(self))
    {
        Override(self, keys, "PinnedCornerOffsetX", px);
        Override(self, keys, "PinnedCornerOffsetY", py);
        Override(self, keys, "UnpinnedCornerOffsetX", dx);
        Override(self, keys, "UnpinnedCornerOffsetY", dy);
    }
    else
    {
        px = Get(keys, "PinnedCornerOffsetX", px);
        py = Get(keys, "PinnedCornerOffsetY", py);
        dx = Get(keys, "UnpinnedCornerOffsetX", dx);
        dy = Get(keys, "UnpinnedCornerOffsetY", dy);
    }
    self->corner = corner;
    self->resize = resize;
    self->x = px;
    self->y = py;
    self->dx = resize ? dx : 0;
    self->dy = resize ? dy : 0;
}
} // namespace src_m7
