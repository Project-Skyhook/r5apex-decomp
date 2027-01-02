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
    u32 keyName : 24;
    u32 symbolLow : 8;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u16 type;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* sibling;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName = 0;
        symbolLow = 0;
        type = symbolHigh = 0;
        child = nullptr;
        sibling = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = foldedSymbol & 0xffffff;
        symbolLow = static_cast<byte>(symbol);
        symbolHigh = static_cast<u16>(symbol >> 8);
    }
};

static_assert(sizeof(KeyValues) == 0x50, "Cursor message layout");

struct Panel {
    struct Methods {
        void* slots[6];
        bool (*IsPopup)(Panel*);
        void* slots7[38];
        Panel* (*GetParent)(Panel*);
        void* slots46[2];
        bool (*HasParent)(Panel*, Panel*);
        const char* (*Name)(Panel*);
        void* slots50[6];
        bool (*IsMouseInputEnabled)(Panel*);
    }* methods;
};
struct InputContext {
    byte pad[0x508];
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
static_assert(sizeof(InputContext) == 0x5e0, "Input context layout");
static_assert(offsetof(Input, debug) == 0x990, "Debug setting");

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

extern "C" bool CanSend_14051D930(Input*, Panel*, bool);
extern "C" void UpdateFocus_14051C2C0(Input*);

// @decomp va=0x14051cc30 symbol=Input_SetFocus_14051CC30 status=cleaned name=vgui::Input::SetMouseFocus subsys=vgui_and_input
extern "C" void Input_SetFocus_14051CC30(Input* self, Panel* panel)
{
    if (!CanSend_14051D930(self, panel, true))
        return;
    Panel* walk = panel;
    auto context = self->Current();
    bool enabled = false;
    if (panel)
    {
        bool popup;
        do
        {
            enabled = walk->methods->IsMouseInputEnabled(walk);
            popup = walk->methods->IsPopup(walk);
            walk = walk->methods->GetParent(walk);
        } while (enabled && !popup && walk && walk->methods->GetParent(walk));
    }
    if (panel && !enabled)
        return;
    Panel* previous = context->over;
    if (previous == panel && (context->capture || context->focus == panel))
        return;
    context->over = panel;
    context->previous = previous;
    if (previous && (!context->capture || previous == context->capture))
    {
        auto message = new KeyValues("CursorExited");
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, previous, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
    UpdateFocus_14051C2C0(self);
    if (context->over && (!context->capture || context->over == context->capture))
    {
        auto message = new KeyValues("CursorEntered");
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->over, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
    Panel* next = context->capture ? context->capture : context->over;
    if (self->debug > 0)
    {
        vgui_1641E5740.methods->DPrintf(&vgui_1641E5740, "changing mouse focus from %s to %s\n",
            context->focus ? context->focus->methods->Name(context->focus) : "(no name)",
            next ? next->methods->Name(next) : "(no name)");
    }
    context->focus = next;
}
