#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slot1[282];
        int (*GetRowHeight)(Panel*, int);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void* slots3[8];
        void (*SetSize)(PanelSystem*, void*, int, int);
        void (*GetSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Node : Panel
{
    byte pad[0x274];
    int id;
    byte reserved[8];
    KeyValues* data;
    byte pad2[0x24];
    int width;
    byte pad3[8];
    Panel* label;
    byte pad4[16];
    Panel* divider;
    Panel* tree;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" void BaseLayout_1404C91E0(Node*);
extern "C" void SizeToContents_1404FC770(Panel*);
extern "C" void UpdateNode_140505C90(Node*);
}

// @decomp va=0x140505690 symbol=TreeNode_Layout_140505690 status=cleaned name=vgui::TreeNode::PerformLayout subsys=vgui_and_input
extern "C" void TreeNode_Layout_140505690(Node* self)
{
    BaseLayout_1404C91E0(self);
    int x = GetInt(self->data, "SelectedImage") || GetInt(self->data, "Image") ? 40 : 20;
    auto system = panels_14D40B358;
    system->methods->SetPos(system, self->label->methods->Handle(self->label), x, 0);
    SizeToContents_1404FC770(self->label);
    int w, h;
    system = panels_14D40B358;
    system->methods->GetSize(system, self->label->methods->Handle(self->label), w, h);
    w += 10;
    const int height = self->tree->methods->GetRowHeight(self->tree, self->id);
    const int width = w;
    system = panels_14D40B358;
    Panel* label = self->label;
    auto panels = system;
    panels->methods->SetSize(panels, label->methods->Handle(label), width, height);
    x += w;
    const int nodeHeight = self->tree->methods->GetRowHeight(self->tree, self->id);
    system = panels_14D40B358;
    system->methods->SetSize(system, self->methods->Handle(self), x, nodeHeight);
    if (self->divider)
    {
        system = panels_14D40B358;
        system->methods->SetSize(system, self->divider->methods->Handle(self->divider), x, 3);
    }
    self->width = x;
    UpdateNode_140505C90(self);
}
