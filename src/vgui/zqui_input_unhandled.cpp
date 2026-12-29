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

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, int code)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = flags = 0;
        symbolHigh = 0;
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
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto key = FindKey_1404744E0(this, "code", true))
        {
            *reinterpret_cast<int*>(&key->data) = code;
            key->type = 2;
        }
    }
};

struct Client {
    struct Methods {
        void* slots[18];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[0x510];
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x30];
    Panel** listeners;
    byte storage[16];
    int count;
    byte pad5[0x4c];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
}

// @decomp va=0x140521900 symbol=Input_Unhandled_140521900 status=cleaned name=vgui::Input::OnKeyCodeUnhandled subsys=vgui_and_input
extern "C" void Input_Unhandled_140521900(Input* self, int code)
{
    InputContext* context = self->Current();
    if (!context)
        return;
    const int count = context->count;
    for (int i = 0; i < count; ++i)
    {
        Panel* listener = context->listeners[i];
        auto message = new KeyValues("KeyCodeUnhandled", code);
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, listener, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
}
