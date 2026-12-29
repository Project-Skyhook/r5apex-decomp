// Destroys a HUD option button, releasing its target, caption, label array, and option list.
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
