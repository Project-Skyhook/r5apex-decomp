#include "tier0/platform.h"
#include <string.h>

namespace {
struct KeyValues;
struct Panel;
struct Client {
    struct Methods {
        void* slots[5];
        void (*Repaint)(Client*);
        Panel* (*Hit)(Client*, int, int, bool);
        void* slots7[6];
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
        void* slots7[31];
        bool (*Visible)(Panel*);
        void* slots39[6];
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
struct Surface {
    struct Methods {
        void* slots[9];
        Panel* (*Embedded)(Surface*);
        void* slots10[50];
        bool (*Minimized)(Surface*, Panel*);
        void* slots61[7];
        bool (*CursorVisible)(Surface*);
        void* slots69[2];
        bool (*Contains)(Surface*, int, int);
        void* slots72[32];
        int (*Count)(Surface*);
        Panel* (*Popup)(Surface*, int);
    }* methods;
};
extern "C" Surface* surface_14D410958;
static FORCEINLINE Panel* Hit(Panel* panel, int x, int y)
{
    auto client = panel->client;
    return client->methods->Hit(client, x, y, false);
}
}

// @decomp va=0x14051cfa0 symbol=Input_UnderCursor_14051CFA0 status=cleaned name=vgui::Input::GetPanelUnderCursor subsys=vgui_and_input
extern "C" Panel* Input_UnderCursor_14051CFA0(Input* self)
{
    Panel* target = nullptr;
    auto ctx = self->Current();
    int x = ctx->mouseX, y = ctx->mouseY;
    if (!ctx->root)
    {
        if (surface_14D410958->methods->CursorVisible(surface_14D410958)
            && surface_14D410958->methods->Contains(surface_14D410958, x, y))
        {
            for (int i = surface_14D410958->methods->Count(surface_14D410958) - 1; i >= 0; --i)
            {
                auto popup = surface_14D410958->methods->Popup(surface_14D410958, i);
                auto parent = popup;
                bool enabled = popup->methods->IsMouseInputEnabled(popup);
                bool visible = !surface_14D410958->methods->Minimized(surface_14D410958, popup);
                while (visible && parent && parent->methods->GetParent(parent))
                {
                    visible = parent->methods->Visible(parent);
                    parent = parent->methods->GetParent(parent);
                }
                if (enabled && visible)
                {
                    target = Hit(popup, x, y);
                    if (target)
                        break;
                }
            }
            if (!target)
                target = Hit(surface_14D410958->methods->Embedded(surface_14D410958), x, y);
        }
    }
    else
        target = Hit(ctx->root, x, y);
    auto modal = target ? self->Current()->modal : nullptr;
    bool valid = !modal || target->methods->HasParent(target, modal);
    return valid ? target : nullptr;
}
