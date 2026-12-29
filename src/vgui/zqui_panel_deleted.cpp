// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

namespace {
struct KeyValues;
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
    Panel* root;
    byte pad[0x4f8];
    Panel* keyFocus;
    Panel* previous;
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x1a];
    u16 flags;
    int reserved;
    Panel* subtree;
    Panel* listener;
    Panel** listeners;
    s64 capacity, grow;
    int count;
    byte pad4a[0x4c];
    int current;
    int next;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;
    byte pad2[0x10];
    int first;
    byte gap[0x2c];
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

extern "C" void (*OnFocusChanged_14D410968)(Panel*, Panel*);
extern "C" void SetCapture_14051D730(Input*, Panel*);
extern "C" void RemovePanel_14051C860(Input*, Panel*, InputContext*);
static FORCEINLINE void Remove(InputContext& context, Panel* panel)
{
    int index = -1;
    for (int i = 0; i < context.count; ++i)
    {
        if (context.listeners[i] == panel)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
        return;
    int n = context.count;
    s64 move = n - index - 1;
    if (move > 0)
    {
        memmove(&context.listeners[index], &context.listeners[index + 1], move * sizeof(Panel*));
        n = context.count;
    }
    context.count = n - 1;
}

// @decomp va=0x14051ca10 symbol=Input_Deleted_14051CA10 status=cleaned name=vgui::Input::PanelDeleted subsys=vgui_and_input
extern "C" void Input_Deleted_14051CA10(Input* self, Panel* panel)
{
    for (int i = self->first; i != -1; i = self->contexts[i].next)
    {
        auto& ctx = self->contexts[i];
        if (ctx.keyFocus == panel)
        {
            if (self->debug > 0)
                vgui_1641E5740.methods->DPrintf(&vgui_1641E5740, "removing kb focus %s\n",
                    ctx.keyFocus ? ctx.keyFocus->methods->Name(ctx.keyFocus) : "(no name)");
            ctx.keyFocus = nullptr;
            if (OnFocusChanged_14D410968)
                OnFocusChanged_14D410968(panel, nullptr);
        }
        if (ctx.over == panel)
            ctx.over = nullptr;
        if (ctx.previous == panel)
            ctx.previous = nullptr;
        if (ctx.focus == panel)
            ctx.focus = nullptr;
        if (ctx.capture == panel)
        {
            SetCapture_14051D730(self, nullptr);
            ctx.capture = nullptr;
        }
        if (ctx.modal == panel)
            self->Current()->modal = nullptr;
        if (ctx.listener == panel)
            ctx.listener = nullptr;
        if (ctx.subtree == panel)
        {
            ctx.subtree = nullptr;
            ctx.flags = 0;
        }
        Remove(ctx, panel);
    }
    RemovePanel_14051C860(self, panel, &self->fallback);
}
