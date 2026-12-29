// VGui: tree item update, menu activation, and panel key dispatch helpers.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[31];
        const char* (*Module)(Panel*);
        void* slots1[5];
        void (*SetVisible)(Panel*, bool);
        void* slots2[23];
        void (*SetEnabled)(Panel*, bool);
        void* slots3[9];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slots4[10];
        bool (*IsBlocked)(Panel*);
        void* slots5[29];
        void (*OnKey)(Panel*, int);
        void* slots6[30];
        bool (*IsActive)(Panel*);
        void* slots7[177];
        void (*Activate)(Panel*);
    }* methods;
};
struct Node { Panel* item; int prev, next; };
struct ItemList
{
    Node* nodes;
    unsigned capacity;
    byte pad[0x20];
    int last;

    FORCEINLINE bool Valid(int index) const
    {
        return unsigned(index) < capacity && index <= last &&
            (nodes[index].prev != index || nodes[index].next == index);
    }
};

struct Menu : Panel
{
    byte pad[0x290];
    ItemList items;
    byte pad2[0x94];
    int mode;
};
struct Tree : Panel
{
    byte pad[0x278];
    ItemList items;
};
struct Manager
{
    struct Methods
    {
        void* slots[78];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};
extern "C" Manager* g_PanelManager_14D40B358;
extern "C" void TreeItem_Update_140505A20(Panel*, bool);
extern "C" bool CheckPanel_1404C5740(void*);
}

// @decomp va=0x140508a60 symbol=Tree_UpdateItem_140508A60 status=cleaned name=Tree_UpdateItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_UpdateItem_140508A60(Tree* tree, int index, bool state)
{
    if (tree->items.Valid(index))
    {
        TreeItem_Update_140505A20(tree->items.nodes[index].item, state);
        tree->methods->InvalidateLayout(tree, false, false);
    }
}

// @decomp va=0x140511100 symbol=Menu_Activate_140511100 status=cleaned name=Menu_Activate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Menu_Activate_140511100(Menu* menu, void* handle)
{
    if (!menu->mode)
    {
        auto manager = g_PanelManager_14D40B358;
        auto item = manager->methods->Resolve(manager, handle, menu->methods->Module(menu));
        item->methods->Activate(item);
    }
}

// @decomp va=0x1404c5d10 symbol=Panel_DispatchKey_1404C5D10 status=cleaned name=Panel_DispatchKey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_DispatchKey_1404C5D10(Panel* panel, int key)
{
    if (!panel->methods->IsBlocked(panel) && panel->methods->IsActive(panel)
        && CheckPanel_1404C5740(panel->methods->Handle(panel)))
        panel->methods->OnKey(panel, key);
}

