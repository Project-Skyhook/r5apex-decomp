#include "tier0/platform.h"

namespace {
struct KeyValues;
struct Client;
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
    byte pad3[8];
    int lastX, lastY;
    int pendingX, pendingY;
    bool pending;
    byte pad4a[0x7f];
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
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" VGui vgui_1641E5740;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" KeyValues* IntegerPair_140473140(void*, const char*, const char*, int, const char*, int);
}
static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || focus->methods->HasParent(focus, modal);
}

// @decomp va=0x14051e740 symbol=Input_CursorMoved_14051E740 status=cleaned name=vgui::Input::PostCursorMessage subsys=vgui_and_input
extern "C" void Input_CursorMoved_14051E740(Input* self)
{
    auto context = self->Current();
    if (context->pending)
    {
        context->mouseX = context->pendingX;
        context->mouseY = context->pendingY;
    }
    if (context->lastX == context->mouseX && context->lastY == context->mouseY)
        return;
    context->lastX = context->mouseX;
    context->lastY = context->mouseY;
    Panel* capture = context->capture;
    if (capture)
    {
        if (!CanReceive(self, capture) || !IsAllowed_14051D8A0(self, capture))
            return;
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerPair_140473140(memory, "CursorMoved", "xpos", context->mouseX, "ypos", context->mouseY) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->capture, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
    else if (context->focus)
    {
        void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
        auto message = memory ? IntegerPair_140473140(memory, "CursorMoved", "xpos", context->mouseX, "ypos", context->mouseY) : nullptr;
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
}
