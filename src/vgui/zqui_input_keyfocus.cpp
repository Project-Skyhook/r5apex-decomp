#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* slots[7];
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
    byte pad[0x500];
    Panel* keyFocus;
    Panel* previous;
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x98];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;
    byte pad2[0x40];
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

extern "C" Panel* CalculateFocus_14051C630(Input*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void Destroy_140473210(KeyValues*);
extern "C" void (*OnFocusChanged_14D410968)(Panel*, Panel*);

static FORCEINLINE void Send(Panel* panel, KeyValues* message)
{
    panel->methods->SendMessage(panel, message, nullptr);
    if (message)
    {
        Destroy_140473210(message);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, message);
    }
}

static FORCEINLINE void RepaintPopup(Panel* panel)
{
    while (panel)
    {
        if (panel->methods->IsPopup(panel))
        {
            panel->client->methods->Repaint(panel->client);
            break;
        }
        panel = panel->methods->GetParent(panel);
    }
}

// @decomp va=0x14051c2c0 symbol=Input_UpdateFocus_14051C2C0 status=cleaned name=vgui::Input::UpdateKeyFocus subsys=vgui_and_input
extern "C" void Input_UpdateFocus_14051C2C0(Input* self)
{
    InputContext* context = self->Current();
    Panel* next = CalculateFocus_14051C630(self);
    Panel* previous = context->keyFocus;
    if (previous == next)
        return;
    if (previous)
    {
        previous->client->methods->InternalFocusChanged(previous->client, true);
        auto message = new KeyValues("KillFocus");
        if (auto key = FindKey_1404744E0(message, "newPanel", true))
        {
            key->data = next;
            reinterpret_cast<byte*>(&key->type)[0] = 4;
        }
        Send(context->keyFocus, message);
        Panel* old = context->keyFocus;
        if (old)
        {
            old->client->methods->CursorExited(old->client);
            context->keyFocus->client->methods->Repaint(context->keyFocus->client);
            old = context->keyFocus;
        }
        RepaintPopup(old);
    }
    if (next)
    {
        next->client->methods->InternalFocusChanged(next->client, false);
        auto message = new KeyValues("SetFocus");
        Send(next, message);
        next->client->methods->Repaint(next->client);
        RepaintPopup(next);
    }
    if (self->debug > 0)
    {
        vgui_1641E5740.methods->DPrintf(&vgui_1641E5740, "changing kb focus from %s to %s\n",
            context->keyFocus ? context->keyFocus->methods->Name(context->keyFocus) : "(no name)",
            next ? next->methods->Name(next) : "(no name)");
    }
    context->keyFocus = next;
    if (next)
        next->client->methods->CursorEntered(next->client);
    if (OnFocusChanged_14D410968)
        OnFocusChanged_14D410968(previous, next);
}
