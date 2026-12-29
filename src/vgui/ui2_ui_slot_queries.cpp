// Source Engine vgui: vgui::SectionedListPanel::GetListItemSection, CVGuiTree::IsTreeNodeExpanded, and vgui::SectionedListPanel::SelectItemByIndex helpers.
#include "tier0/platform.h"

namespace
{
template<class T>
struct Slots
{
    struct Entry
    {
        T* element;
        int previous;
        int next;
    }* entries;
    unsigned capacity;
    byte storage[0x20];
    int lastUsed;

    __forceinline bool Contains(int index) const
    {
        return static_cast<unsigned>(index) < capacity && index <= lastUsed &&
            (entries[index].previous != index || entries[index].next == index);
    }
};

struct Item
{
    byte data[0x32c];
    int section;
};

struct SectionedList
{
    byte panel[0x2b8];
    Slots<Item> slots;
};

struct Node
{
    byte panel[0x2b0];
    bool expanded;
};

struct Tree
{
    byte panel[0x280];
    Slots<Node> slots;
};
}

// @decomp va=0x1404eb4d0 symbol=GetListItemSection_1404EB4D0 status=cleaned name=vgui::SectionedListPanel::GetListItemSection subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int GetListItemSection_1404EB4D0(const SectionedList* list, int index)
{
    if (!list->slots.Contains(index))
        return -1;
    return list->slots.entries[index].element->section;
}

// @decomp va=0x140508ac0 symbol=IsTreeNodeExpanded_140508AC0 status=cleaned name=CVGuiTree::IsTreeNodeExpanded subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool IsTreeNodeExpanded_140508AC0(const Tree* tree, int index)
{
    if (!tree->slots.Contains(index))
        return false;
    return tree->slots.entries[index].element->expanded;
}

extern "C" void SelectItem_1404EB0A0(SectionedList*, Item*);

// @decomp va=0x1404eb440 symbol=SelectItemByIndex_1404EB440 status=cleaned name=vgui::SectionedListPanel::SelectItemByIndex subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SelectItemByIndex_1404EB440(SectionedList* list, int index)
{
    if (list->slots.Contains(index))
        SelectItem_1404EB0A0(list, list->slots.entries[index].element);
}

