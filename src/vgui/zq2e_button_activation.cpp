#include "tier0/platform.h"

namespace
{
template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}

struct Button
{
    void** methods;
    byte reserved[0x148];
    void* images[2];
    byte reserved2[0x1d0];
    int activationType;
    byte reserved3[0x3e];
    u16 sound;
    byte reserved4[4];
    bool activateOnPrimary;
    bool activateOnSecondary;
};
static_assert(offsetof(Button, activationType) == 0x330, "activation type offset");
static_assert(offsetof(Button, sound) == 0x372, "sound offset");

struct Input
{
    struct Methods
    {
        void* slots[2];
        void (*Focus)(Input*, void*);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[103];
        void (*PlaySound)(Surface*, const char*);
    }* methods;
};

struct SymbolRecord
{
    byte reserved[8];
    u16 chunk;
    u16 offset;
};
struct SymbolChunk
{
    byte header[0x12];
};

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Input* g_Input_14D40B3B8;
extern "C" SymbolRecord* g_ButtonSounds_1641E4FB8;
extern "C" SymbolChunk** g_ButtonSoundChunks_1641E4FF0;
extern "C" void ActivateButton_140497F40(Button*);
extern "C" void ActivateSecondary_140497E40(Button*);
}

// @decomp va=0x140499b10 symbol=Button_HandleActivation_140499B10 status=cleaned name=vgui::Button::HandleActivation subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_HandleActivation_140499B10(Button* button, int code)
{
    if (!Invoke<63, bool>(button) || !Invoke<298, bool>(button, code))
        return;

    if (button->activationType == 1)
    {
        if (Invoke<145, bool>(button))
            Invoke<15, void>(button, false);

        if (button->activateOnPrimary && code == 0x6d)
            return ActivateButton_140497F40(button);

        if (button->activateOnSecondary && code == 0x6e)
        {
            if (!Invoke<70, bool>(button))
                return;
            auto slot = button->images;
            size_t remaining = 2;
            do
            {
                auto image = *slot;
                if (image)
                    Invoke<1, void>(image, 6);
                ++slot;
            }
            while (--remaining);
            return ActivateSecondary_140497E40(button);
        }
        return Invoke<295, void>(button);
    }

    const u16 sound = button->sound;
    if (sound != 0xffff)
    {
        auto surface = g_Surface_14D40B3B0;
        const auto& symbol = g_ButtonSounds_1641E4FB8[sound];
        auto name = reinterpret_cast<const char*>(g_ButtonSoundChunks_1641E4FF0[symbol.chunk])
            + (sizeof(SymbolChunk) + symbol.offset);
        static_cast<volatile Surface*>(surface)->methods->PlaySound(surface, name);
    }
    if (!Invoke<294, bool>(button) || button->activationType != 0)
        return;
    if (Invoke<145, bool>(button))
        Invoke<15, void>(button, false);
    Invoke<286, void>(button, true);
    Invoke<5, void>(button);
    auto input = g_Input_14D40B3B8;
    const auto methods = input->methods;
    methods->Focus(input, Invoke<0, void*>(button));
}
