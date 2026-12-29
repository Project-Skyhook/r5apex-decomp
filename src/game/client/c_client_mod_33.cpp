// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <float.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqui_hud_slidertext.cpp ---
namespace src_m0 {
namespace
{
struct Handle { unsigned id; };
struct Button
{
    struct Methods
    {
        void* slots[203];
        bool (*Visible)(Button*);
    }* methods;
    byte pad[0x278];
    Handle handle;
};
struct Setting { byte pad[0x68]; float number; int integer; };
struct Slot { Setting* data; u64 extra; };
struct Variable { void* methods; Slot slots[4]; };
struct Slider
{
    byte pad[0x2e0];
    Button* button;
    byte gap[0x2c];
    int mode;
    byte reserved[24];
    Variable* variable;
};
struct Entry { void* value; byte pad[32]; };
struct Target { void* value; u64 flags; };
extern "C" byte empty_1423323C0[];
extern "C" int slot_14D4DCF8C;
extern "C" void Format_1404FE3F0(char*, const char*, ...);
extern "C" bool Valid_140937EF0(Handle*, Button*);
extern "C" Entry entries_1646E4688[];
extern "C" const char** (*Field_14D4109F0)(Target*, const char*, void*, byte);
extern "C" char fallback_141721B90[];
extern "C" byte strings_1647148A8[];
extern "C" const char* Acquire_1407A1BF0(void*, const char*);
extern "C" void Release_1407A1D70(void*, const char*);
static FORCEINLINE bool Bound(Variable* var)
{
    return var && var->methods != empty_1423323C0;
}
}

// @decomp va=0x14094FF80 symbol=Hud_SliderText_14094FF80 status=cleaned name=HudSlider::UpdateButtonText subsys=hud_and_rui
extern "C" void Hud_SliderText_14094FF80(Slider* self, float value)
{
    if (!self->button || !self->button->methods->Visible(self->button) || !self->mode)
        return;
    char text[16];
    auto var = self->variable;
    switch (self->mode)
    {
    case 1:
        Format_1404FE3F0(text, "%d", Bound(var) ? var->slots[slot_14D4DCF8C].data->integer : int(value));
        break;
    case 2:
        Format_1404FE3F0(text, "%.1f", Bound(var) ? var->slots[slot_14D4DCF8C].data->number : value);
        break;
    case 3:
        Format_1404FE3F0(text, "%d%%", int((Bound(var) ? var->slots[slot_14D4DCF8C].data->number : value) * 100.0f));
        break;
    default:
        *text = 0;
    }

    auto handle = &self->button->handle;
    if (!Valid_140937EF0(handle, self->button) || handle->id == ~0u)
        return;
    auto object = entries_1646E4688[handle->id & 0xfff].value;
    if (!object)
        return;
    Target target = {object, u64(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)))};
    if (auto field = Field_14D4109F0(&target, "buttonText", nullptr, 1))
    {
        const char* replacement;
        if (!*text)
            replacement = fallback_141721B90 + 25;
        else
        {
            replacement = Acquire_1407A1BF0(strings_1647148A8, text);
            if (!replacement)
                replacement = fallback_141721B90;
        }
        if (u64(*field) - u64(fallback_141721B90) >= 26)
            Release_1407A1D70(strings_1647148A8, *field);
        *field = replacement;
    }
}
} // namespace src_m0

// --- Merged from zqui_hud_text.cpp ---
namespace src_m1 {
// HUD panels: updates text buffers with CUtlMemory growth.

extern "C" size_t strlen(const char*);
namespace
{
struct StringBuffer
{
    char* data;
    s64 capacity;
    s64 growSize;
    s64 length;
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void UtlMem1_Grow(StringBuffer*, s64);
extern "C" void CUtlString_SetDirect(StringBuffer*, const char*, s64);

FORCEINLINE void ResetText(StringBuffer* text, const char* value)
{
    text->length = 0;
    if (text->capacity < 0)
    {
        UtlMem1_Grow(text, -text->capacity);
        if (text->capacity < 0)
            text->length = text->capacity;
    }
    if (text->growSize >= 0)
    {
        if (text->data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc();
            g_Allocator_14D40B538->Free(text->data);
            text->data = nullptr;
        }
        text->capacity = 0;
    }
    if (value)
        CUtlString_SetDirect(text, value, strlen(value) + 1);
}
}

// @decomp va=0x140948cb0 symbol=Hud_SetText_140948CB0 status=cleaned name=Hud_SetText_948CB0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetText_140948CB0(byte* __restrict self, const char* value)
{
    ResetText(reinterpret_cast<StringBuffer*>(self + 0x520), value);
}

// @decomp va=0x14094dff0 symbol=Hud_SetText_14094DFF0 status=cleaned name=Hud_SetText_94DFF0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetText_14094DFF0(byte* __restrict self, const char* value)
{
    ResetText(reinterpret_cast<StringBuffer*>(self + 0x340), value);
}
} // namespace src_m1

// --- Merged from zqui_hud_widget.cpp ---
namespace src_m2 {
namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[18];
    const char* (*Name)(Label*);
    void* slots25[47];
    void (*Layout)(Label*, bool, bool);
    void* slots3[66];
    void (*Resize)(Label*);
    void* slots140[53];
    bool (*IsLabel)(Label*);
    bool (*IsButton)(Label*);
    void* slots195[6];
    bool (*IsTextEntry)(Label*);
    bool (*IsRichText)(Label*);
    void* slots203[36];
    void (*EntryText)(Label*, const char*);
    void (*RichText)(Label*, const char*);
    void* slots241[15];
    void (*SetHotkey)(Label*, u16);
    void* slots4[4];
    void (*Scroll)(Label*);
    void* slots262[10];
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
struct Image;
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
    byte pad3[0x1e];
    bool fit, autoWidth, reserved;
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    SetText_1404FEE10(label->text, token, args, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Widget {
    byte pad[0x28];
    Label* panel;
};
extern "C" void Text_1404AB740(Label*, const char*, const char**, s64);
extern "C" void Resize_140500DC0(Image*);
extern "C" void Refresh_1405010A0(Image*);
extern "C" void Button_1404AE190(Label*);
extern "C" void Update_1404C40C0(Label*);
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140980c10 symbol=Hud_Widget_140980C10 status=cleaned name=HudWidget::SetText subsys=hud_and_rui
extern "C" void Hud_Widget_140980C10(Widget* self, const char* token, const char** args, s64 count)
{
    if (self->panel->methods->IsLabel(self->panel))
    {
        auto label = self->panel;
        if (!count)
            Update(label, token, nullptr, 0);
        else
            Text_1404AB740(label, token, args, count);
        label->methods->Resize(label);
        if (label->fit || label->autoWidth)
            Resize_140500DC0(label->text);
        Refresh_1405010A0(label->text);
        return;
    }
    bool entry = self->panel->methods->IsTextEntry(self->panel);
    auto panel = self->panel;
    if (entry)
    {
        if (!count)
            panel->methods->EntryText(panel, token);
    }
    else if (panel->methods->IsButton(panel))
    {
        auto label = self->panel;
        if (!count)
            Update(label, token, nullptr, 0);
        else
            Text_1404AB740(label, token, args, count);
        Button_1404AE190(label);
    }
    else if (self->panel->methods->IsRichText(self->panel))
    {
        auto label = self->panel;
        if (count)
            Error_1408DDB70("RichText vgui widgets don't support args.");
        else
        {
            label->methods->RichText(label, token);
            Update_1404C40C0(label);
            label->methods->Scroll(label);
        }
    }
    else
        Error_1408DDB70("No textEntry, label, or button element with name '%s'.", self->panel->methods->Name(self->panel));
}
} // namespace src_m2

// --- Merged from zqui_option_button.cpp ---
namespace src_m3 {
// Destroys a HUD option button, releasing its target, caption, label array, and option list.

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct Text
{
    BufferCleanup::Buffer storage;
    s64 size;

    FORCEINLINE void Destroy()
    {
        size = 0;
        BufferCleanup::Purge(storage);
    }
};

struct Option
{
    Text label, value;
    int flags;

    FORCEINLINE void Destroy()
    {
        value.Destroy();
        label.Destroy();
    }
};

struct OptionList : List
{
    FORCEINLINE Option& operator[](int i)
    {
        return static_cast<Option*>(storage.data)[i];
    }

    FORCEINLINE void Clear()
    {
        for (int i = count - 1; i >= 0; --i)
            (*this)[i].Destroy();
        count = 0;
        BufferCleanup::Purge(storage);
    }
};

struct OptionButton
{
    void** methods;
    byte base[0x4a0];
    int selected;
    byte gap[0x6c];
    void* target;
    Text caption;
    void* reserved;
    OptionList options;
    Text labels[10];
};
extern "C" void* Methods_141488110[];
extern "C" void DeleteTarget_14117FCF0(void*, int);
extern "C" void Button_Destroy_1404979A0(OptionButton*);
}

// @decomp va=0x140944ca0 symbol=OptionButton_Destroy_140944CA0 status=cleaned name=OptionButton_Dtor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void OptionButton_Destroy_140944CA0(OptionButton* self)
{
    self->methods = Methods_141488110;
    if (self->target)
    {
        DeleteTarget_14117FCF0(self->target, 16);
        self->target = nullptr;
    }
    for (size_t i = 10; i > 0;)
        self->labels[--i].Destroy();
    self->options.Clear();
    BufferCleanup::Purge(self->options.storage);
    self->caption.Destroy();
    Button_Destroy_1404979A0(self);
}
} // namespace src_m3

// --- Merged from zqui_option_toggle.cpp ---
namespace src_m4 {
// Updates a video options toggle button between enabled/disabled and unavailable states.

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct Text
{
    BufferCleanup::Buffer storage;
    s64 size;

    FORCEINLINE void Destroy()
    {
        size = 0;
        BufferCleanup::Purge(storage);
    }
};

struct Option
{
    Text label, value;
    int flags;

    FORCEINLINE void Destroy()
    {
        value.Destroy();
        label.Destroy();
    }
};

struct OptionList : List
{
    FORCEINLINE Option& operator[](int i)
    {
        return static_cast<Option*>(storage.data)[i];
    }

    FORCEINLINE void Clear()
    {
        _ReadBarrier();
        for (int i = count - 1; i >= 0; --i)
            (*this)[i].Destroy();
        count = 0;
        BufferCleanup::Purge(storage);
    }
};

struct OptionButton
{
    void** methods;
    byte base[0x4a0];
    int selected;
    byte gap[0x6c];
    void* target;
    Text caption;
    void* reserved;
    OptionList options;
    Text labels[10];
};
struct VideoOptions
{
    byte base[0x448];
    OptionButton* toggle;
};
extern "C" int AppendHudRecord_140950310(OptionList*);
extern "C" void SetText_14047FA30(Text*, const char*, int);

template<size_t N>
static FORCEINLINE void AddOption(OptionButton* button, const char (&label)[N])
{
    auto& options = button->options;
    int index = AppendHudRecord_140950310(&options);
    SetText_14047FA30(&options[index].label, label, N);
    SetText_14047FA30(&options[index].value, "", 1);
}
}

// @decomp va=0x1409ac890 symbol=UpdateToggle_1409AC890 status=cleaned name=VideoOptions_UpdateToggle subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateToggle_1409AC890(VideoOptions* self, bool enabled)
{
    auto button = self->toggle;
    if (enabled)
    {
        _ReadBarrier();
        if (button->options.count != 2)
        {
            button->selected = 0;
            button->options.Clear();
            AddOption(self->toggle, "#gameui_disabled");
            AddOption(self->toggle, "#gameui_enabled");
        }
    }
    else if (button->options.count != 1)
    {
        button->selected = 0;
        button->options.Clear();
        AddOption(self->toggle, "#gameui_unavailable");
    }
}
} // namespace src_m4

// --- Merged from zqui_vsync.cpp ---
namespace src_m5 {
// Populates video options VSync modes based on restriction flags and vendor capabilities.

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct Text
{
    BufferCleanup::Buffer storage;
    s64 size;

    FORCEINLINE void Destroy()
    {
        size = 0;
        BufferCleanup::Purge(storage);
    }
};

struct Option
{
    Text label, value;
    int flags;

    FORCEINLINE void Destroy()
    {
        value.Destroy();
        label.Destroy();
    }
};

struct OptionList : List
{
    FORCEINLINE Option& operator[](int i)
    {
        return static_cast<Option*>(storage.data)[i];
    }

    FORCEINLINE void Clear()
    {
        _ReadBarrier();
        for (int i = count - 1; i >= 0; --i)
            (*this)[i].Destroy();
        count = 0;
        BufferCleanup::Purge(storage);
    }
};

struct OptionButton
{
    struct Methods
    {
        void* slots[321];
        void (*SetDisabled)(OptionButton*, bool);
    }* methods;
    byte base[0x148];
    struct Listener
    {
        struct Methods
        {
            void* reserved;
            void (*Notify)(Listener*, int);
        }* methods;
    }* listeners[2];
    byte gap1[0x300];
    unsigned flags;
    byte gap2[0x44];
    int selected;
    byte gap[0x6c];
    void* target;
    Text caption;
    void* reserved;
    OptionList options;
    Text labels[10];

    FORCEINLINE void Select(int index)
    {
        if (selected != index)
        {
            selected = index;
            for (int i = 0; i < 2; ++i)
            {
                auto listener = listeners[i];
                if (listener)
                    listener->methods->Notify(listener, 3);
            }
        }
    }
};
struct VideoOptions
{
    byte base[0x418];
    OptionButton* setting;
    byte pad[0x10];
    OptionButton* vsync;
    byte extra[0x10];
    OptionButton* toggle;
    byte gap[0xac];
    int forced;
    byte modes[8];
    int indices[5];
    byte rest[0x28c];
    bool enabled;
};
extern "C" int AppendHudRecord_140950310(OptionList*);
extern "C" void SetText_14047FA30(Text*, const char*, int);

template<size_t N>
static FORCEINLINE void AddOption(OptionButton* button, const char (&label)[N])
{
    auto& options = button->options;
    int index = AppendHudRecord_140950310(&options);
    SetText_14047FA30(&options[index].label, label, N);
    SetText_14047FA30(&options[index].value, "", 1);
}

struct Graphics
{
    struct Methods
    {
        void* slots[31];
        int (*Vendor)(Graphics*);
    }* methods;
};
extern "C" Graphics* g_Graphics_14D40B378;
extern "C" int g_SavedSelection_141723744;
extern "C" void AddLabel_1409489E0(OptionButton*, const char*);
extern "C" void Restore_140948B50(OptionButton*, int);
extern "C" void UpdateToggle_1409AC890(VideoOptions*, bool);
}

// @decomp va=0x1409ac350 symbol=UpdateVSync_1409AC350 status=cleaned name=VideoOptions_UpdateVSync subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateVSync_1409AC350(VideoOptions* self, bool restricted)
{
    auto vsync = self->vsync;
    byte mode = vsync->options.count ? self->modes[vsync->selected] : 5;
    vsync->selected = 0;
    vsync->options.Clear();
    AddOption(self->vsync, "#gameui_disabled");
    self->modes[0] = 0;
    self->indices[0] = 0;
    unsigned next;
    if (restricted)
    {
        if (g_SavedSelection_141723744 == -1)
            g_SavedSelection_141723744 = self->setting->selected;
        if (mode == 1)
            mode = 2;
        self->setting->Select(self->forced);
        self->setting->methods->SetDisabled(self->setting, true);
        if (byte(self->toggle->flags >> 5) & 1)
        {
            self->toggle->methods->SetDisabled(self->toggle, false);
            UpdateToggle_1409AC890(self, self->enabled);
        }
        next = 1;
    }
    else
    {
        if (g_SavedSelection_141723744 >= 0)
            Restore_140948B50(self->setting, g_SavedSelection_141723744);
        self->setting->methods->SetDisabled(self->setting, false);
        auto button = self->vsync;
        g_SavedSelection_141723744 = -1;
        AddOption(button, "#DOUBLE_BUFFERED");
        self->modes[1] = 1;
        self->indices[1] = 1;
        self->toggle->methods->SetDisabled(self->toggle, true);
        self->toggle->Select(0);
        next = 2;
    }
    AddOption(self->vsync, "#TRIPLE_BUFFERED");
    auto graphics = g_Graphics_14D40B378;
    self->modes[next] = 2;
    self->indices[2] = next;
    AddLabel_1409489E0(self->vsync, graphics->methods->Vendor(graphics) == 0x10de ? "#ADAPTIVE_VSYNC" : "#DYNAMIC_VSYNC");
    graphics = g_Graphics_14D40B378;
    self->modes[size_t(next) + 1] = 3;
    self->indices[3] = next + 1;
    if (graphics->methods->Vendor(graphics) == 0x10de)
    {
        AddOption(self->vsync, "#ADAPTIVE_VSYNC_HALF");
        self->modes[size_t(next) + 2] = 4;
        self->indices[4] = next + 2;
    }
    if (mode != 5)
        self->vsync->Select(self->indices[mode]);
}
} // namespace src_m5
