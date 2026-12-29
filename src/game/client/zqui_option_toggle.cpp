// Updates a video options toggle button between enabled/disabled and unavailable states.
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
