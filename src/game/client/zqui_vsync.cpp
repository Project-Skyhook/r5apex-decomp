// Populates video options VSync modes based on restriction flags and vendor capabilities.
#include <intrin.h>
#include "tier1/utl_buffer_purge.h"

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
