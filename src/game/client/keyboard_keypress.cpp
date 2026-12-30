// @decomp-ltcg
#define KEYBOARD_UNBIND_LOCAL
#include "keyboard_unbind.h"
#undef KEYBOARD_UNBIND_LOCAL

namespace
{
struct KeyValues;
struct List
{
    struct Methods
    {
        void* slots0[0x868 / 8];
        KeyValues* (*Item)(List*, int);
        void* slot870;
        void (*Refresh)(List*, int);
        void* slots880[5];
        bool (*Bounds)(List*, int, int, int*, int*, int*, int*);
        void* slots8b0[13];
        bool (*Editing)(List*);
        void* slot920;
        int (*Selection)(List*);
    }* methods;
};

extern "C" const char* g_Columns_14131AB00[2];
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void ClearKey_1409A1040(Bindings*, bool, const char*);
extern "C" void PanelKey_1404C72B0(Bindings*, int);
}

struct Bindings
{
    byte reserved[0x3F0];
    List* list;
};

// @decomp va=0x1409a2560 symbol=Bindings_OnKeyPressed_1409A2560 status=cleaned name=KeyboardBindingsPanel::OnKeyCodePressed subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Bindings_OnKeyPressed_1409A2560(Bindings* self, int code)
{
    if (self->list->methods->Editing(self->list))
        return;
    int row = self->list->methods->Selection(self->list);
    int x, y, width, height;
    if (self->list->methods->Bounds(self->list, row, 1, &x, &y, &width, &height) && code == 0x49)
    {
        KeyValues* item = self->list->methods->Item(self->list, row);
        for (unsigned i = 0; i < 2; ++i)
        {
            const char* key = GetString_140474AE0(item, g_Columns_14131AB00[i], nullptr);
            if (key && *key)
            {
                int button = g_Input_14D40B380->methods->ButtonCode(g_Input_14D40B380, key);
                UnbindKey_1409A17E0(self, button);
                ClearKey_1409A1040(self, false, key);
            }
        }
        self->list->methods->Refresh(self->list, row);
        return;
    }
    PanelKey_1404C72B0(self, code);
}
