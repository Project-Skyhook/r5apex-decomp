// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
namespace
{
static FORCEINLINE int CompareAscii(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
extern "C" int Compare_140466D30(const char*, const char*);
struct Panel {
    struct Methods {
        void* slots[11];
        const char* (*Name)(Panel*);
        void* slots12[50];
        void (*Enable)(Panel*, bool);
        void* slots63[179];
        void (*Text)(Panel*, char*, int);
        void (*Activate)(Panel*);
        void* slots244[36];
        void (*Select)(Panel*, int);
        int (*Selected)(Panel*);
    }* methods;
    byte reserved[0x768];
    Panel* menu;
};
struct Dialog {
    struct Methods {
        void* slots[307];
        void (*Reset)(Dialog*, bool);
        void* slots308[4];
        void (*Apply)(Dialog*);
    }* methods;
    byte pad[0x3c0];
    void* group;
    Panel* current;
    byte pad2[8];
    Panel* name;
    byte pad3[0x18];
    Panel* button;
    byte pad4[0x20];
    bool apply;
    byte pad5[7];
    Panel* type;
    byte pad6[0x120];
    Panel* first;
    Panel* second;
};
struct KeyValues {
    byte reserved[0x18];
    Panel* panel;
    byte pad[8];
    byte type;
};
extern "C" void Rename_14048EFD0(Panel*, const char*);
extern "C" void Create_1404957D0(Dialog*, const char*, int, int);
extern "C" KeyValues* GetItem_140510790(Panel*, int);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE void Activate(Panel* entry)
{
    int id = entry->menu->methods->Selected(entry->menu);
    if (auto item = GetItem_140510790(entry->menu, id))
    {
        auto key = Find_1404744E0(item, "ptr", false);
        if (key && key->type == 4 && key->panel)
            key->panel->methods->Activate(key->panel);
    }
}
}

// @decomp va=0x140495550 symbol=Build_TextChanged_140495550 status=cleaned name=vgui::BuildModeDialog::OnTextChanged subsys=vgui_and_input
extern "C" void Build_TextChanged_140495550(Dialog* self, Panel* sender)
{
    if (sender == self->name)
    {
        char name[512];
        self->name->methods->Text(self->name, name, sizeof(name));
        if (Compare_140466D30(name, self->current->methods->Name(self->current)))
        {
            self->methods->Reset(self, false);
            Rename_14048EFD0(self->current, name);
        }
        return;
    }
    if (sender == self->type)
    {
        char type[40];
        self->type->methods->Text(self->type, type, sizeof(type));
        if (CompareAscii(type, "None"))
        {
            Create_1404957D0(self, type, 0, 0);
            auto menu = self->type->menu;
            menu->methods->Select(menu, 0);
        }
    }
    if (sender == self->second)
        Activate(self->second);
    if (sender == self->first)
        Activate(self->first);
    if (self->group)
        self->button->methods->Enable(self->button, true);
    if (self->apply)
        self->methods->Apply(self);
}
