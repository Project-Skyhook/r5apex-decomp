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
    bool restrictToSubtree, flags;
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

extern "C" bool Allowed_14051D8A0(Input*, Panel*);
extern "C" void MouseFocus_14051CC30(Input*, Panel*);

static FORCEINLINE bool Valid(Input* self, Panel* panel)
{
    if (!panel)
        return true;
    auto modal = self->Current()->modal;
    if (modal && !panel->methods->HasParent(panel, modal))
        return false;
    auto ctx = self->Current();
    if (!ctx->subtree)
        return true;
    bool child = panel->methods->HasParent(panel, ctx->subtree);
    return child ? ctx->restrictToSubtree : !ctx->restrictToSubtree;
}

// @decomp va=0x14051d3c0 symbol=Input_Mouse_14051D3C0 status=cleaned name=vgui::Input::UpdateMouseFocus subsys=vgui_and_input
extern "C" void Input_Mouse_14051D3C0(Input* self, int x, int y)
{
    Panel* target = nullptr;
    auto ctx = self->Current();
    if (self->fallback.current != -1)
    {
        auto root = ctx->root;
        bool enabled = root->methods->IsMouseInputEnabled(root);
        bool visible = root->methods->Visible(root);
        if (enabled && visible)
            target = Hit(root, x, y);
    }
    else if (surface_14D410958->methods->CursorVisible(surface_14D410958)
        && surface_14D410958->methods->Contains(surface_14D410958, x, y))
    {
        for (int i = surface_14D410958->methods->Count(surface_14D410958) - 1; i >= 0; --i)
        {
            auto popup = surface_14D410958->methods->Popup(surface_14D410958, i);
            auto parent = popup;
            if (ctx->root && !popup->methods->HasParent(popup, ctx->root))
                continue;
            if (!popup->methods->IsMouseInputEnabled(popup) || !Allowed_14051D8A0(self, popup))
                continue;
            bool visible = !surface_14D410958->methods->Minimized(surface_14D410958, popup);
            if (visible)
            {
                while (visible && parent && parent->methods->GetParent(parent))
                {
                    visible = parent->methods->Visible(parent);
                    parent = parent->methods->GetParent(parent);
                }
                if (visible)
                {
                    target = Hit(popup, x, y);
                    if (target)
                        break;
                }
            }
        }
        if (!target)
            target = Hit(surface_14D410958->methods->Embedded(surface_14D410958), x, y);
    }
    MouseFocus_14051CC30(self, Valid(self, target) ? target : nullptr);
}
