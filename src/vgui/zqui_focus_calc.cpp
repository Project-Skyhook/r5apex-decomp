#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Panel;
struct Client {
    struct Methods {
        void* slots[21];
        Panel* (*Focus)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[38];
        bool (*Visible)(Panel*);
        void* pad[6];
        Panel* (*Parent)(Panel*);
        void* a[2];
        bool (*HasParent)(Panel*, Panel*);
        void* b[6];
        bool (*KeyboardEnabled)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct Surface {
    struct Methods {
        void* slots[60];
        bool (*Minimized)(Surface*, Panel*);
        void* a[11];
        bool (*HasFocus)(Surface*);
        bool (*SupportsPopups)(Surface*);
        void* b[30];
        int (*Count)(Surface*);
        Panel* (*Popup)(Surface*, int);
    }* methods;
};
struct Context {
    Panel* root;
    byte pad[0x4f8];
    Panel* focus;
    byte unused[0xd8];
};
struct Input {
    byte pad[0x368];
    union {
        Context fallback;
        struct {
            byte pad2[0x5d8];
            int current;
        };
    };
    Context* contexts;
};
extern "C" Surface* surface_14D410958;
extern "C" bool Allowed_14051D8A0(Input*, Panel*);
extern "C" bool Valid_14051D930(Input*, Panel*, bool);
}

// @decomp va=0x14051c630 symbol=Input_Focus_14051C630 status=cleaned name=vgui::Input::CalculateNewKeyFocus subsys=vgui_and_input
extern "C" Panel* Input_Focus_14051C630(Input* self)
{
    auto context = self->current == -1 ? &self->fallback : &self->contexts[self->current];
    Panel* root = context->root;
    Panel* panel = root;
    Panel* focus = nullptr;
    if (surface_14D410958->methods->SupportsPopups(surface_14D410958))
    {
        if (surface_14D410958->methods->Count(surface_14D410958) > 0)
        {
            for (int i = surface_14D410958->methods->Count(surface_14D410958); i;)
            {
                panel = surface_14D410958->methods->Popup(surface_14D410958, --i);
                if (panel && panel->methods->Visible(panel) && panel->methods->KeyboardEnabled(panel)
                    && !surface_14D410958->methods->Minimized(surface_14D410958, panel)
                    && Allowed_14051D8A0(self, panel) && (!root || panel->methods->HasParent(panel, root)))
                {
                    auto parent = panel->methods->Parent(panel);
                    while (parent && parent->methods->Visible(parent))
                        parent = parent->methods->Parent(parent);
                    if (!parent && !surface_14D410958->methods->Minimized(surface_14D410958, panel))
                        break;
                }
                panel = root;
            }
        }
        if (panel)
        {
            focus = panel->client->methods->Focus(panel->client);
            if (!focus)
                focus = panel;
        }
    }
    if (!surface_14D410958->methods->HasFocus(surface_14D410958))
        focus = nullptr;
    if (!Valid_14051D930(self, focus, true))
    {
        if (Valid_14051D930(self, context->focus, true))
            return context->focus;
        return reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    }
    return focus;
}
