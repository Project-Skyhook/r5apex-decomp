// Source Engine vgui: Button_SetCurrentDefault and Button_SetDefault helpers.
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Button
{
    struct Methods
    {
        void* (*Handle)(Button*);
        void* slots0[4];
        void (*Repaint)(Button*);
        void* slots1[41];
        void* (*Parent)(Button*);
        void* slots2[24];
        void (*InvalidateLayout)(Button*, bool, bool);
    }* methods;
    byte reserved[0x60];
    void* buttonTarget;
    byte reserved2[0x2b0];
    u16 flags;
};

struct VGui
{
    struct Methods
    {
        void* slots0[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* slots1[4];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE void SetDefault(Button* button, int state, const char* messageName)
{
    const u16 mask = 0x40;
    const bool enabled = state != 0;
    const auto flags = button->flags;
    const byte lowFlags = static_cast<byte>(flags);
    const bool alreadyEnabled = ((lowFlags >> 6) & 1) != 0;
    if (alreadyEnabled != enabled)
    {
        button->flags = enabled ? flags | mask : flags & ~mask;
        if (enabled && button->methods->Parent(button))
        {
            auto message = new KeyValues(messageName);
            auto vgui = g_VGui_14D40B3C0;
            const int handle = static_cast<int>(vgui->methods->MakeHandle(vgui, button->buttonTarget));
            if (auto value = FindKey_1404744E0(message, "button", true))
            {
                *reinterpret_cast<int*>(&value->data) = handle;
                reinterpret_cast<byte*>(&value->type)[0] = 2;
            }
            vgui = g_VGui_14D40B3C0;
            auto methods = vgui->methods;
            auto sender = button->methods->Handle(button);
            methods->PostMessage(vgui, button->methods->Parent(button), message, sender, 0.0f);
        }
        button->methods->InvalidateLayout(button, false, false);
        button->methods->Repaint(button);
    }
}
}

// @decomp va=0x140498ab0 symbol=Button_SetCurrentDefault_140498AB0 status=cleaned name=Button_SetCurrentDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_SetCurrentDefault_140498AB0(Button* button, int state)
{
    SetDefault(button, state, "CurrentDefaultButtonSet");
}

// @decomp va=0x140498c70 symbol=Button_SetDefault_140498C70 status=cleaned name=Button_SetDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_SetDefault_140498C70(Button* button, int state)
{
    SetDefault(button, state, "DefaultButtonSet");
}


