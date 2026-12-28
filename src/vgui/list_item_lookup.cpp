// @decomp-flags /Os
#include "tier0/platform.h"

namespace PanelList
{
template<class T>
struct Node
{
    T item;
    int prev;
    int next;
};

template<class T, size_t Offset>
struct Panel
{
    u8 base[Offset];
    Node<T>* entries;
    u32 capacity;
    u8 reserved[0x20];
    int last;

    FORCEINLINE bool Valid(int id) const
    {
        if (unsigned(id) >= capacity || id > last)
            return false;
        const auto& node = entries[id];
        // A free node links to itself through prev and to the free list through next.
        if (node.prev == id && node.next != id)
            return false;
        return true;
    }
};

struct Item { void* data; void* userData; };
struct PanelPair { void* first; void* second; };
struct Row { u8 base[0x338]; void* data; };
struct TreeNode { u8 base[0x288]; void* data; };
using List = Panel<Item*, 0x2f8>;
using PanelListPanel = Panel<PanelPair, 0x280>;
using ListView = Panel<Row*, 0x288>;
using Sectioned = Panel<Row*, 0x2b8>;
using Tree = Panel<TreeNode*, 0x280>;
using Menu = Panel<void*, 0x298>;
}
using namespace PanelList;

// @decomp va=0x1404b0f70 symbol=List_GetData_4B0F70 status=cleaned name=vgui::ListPanel::vfunc_259 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* List_GetData_4B0F70(List* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item->data;
    return nullptr;
}

// @decomp va=0x1404b11a0 symbol=List_GetItem_4B11A0 status=cleaned name=vgui::ListPanel::vfunc_264 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* List_GetItem_4B11A0(List* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item;
    return nullptr;
}

// @decomp va=0x1404b11e0 symbol=List_GetUserData_4B11E0 status=cleaned name=vgui::ListPanel::vfunc_263 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* List_GetUserData_4B11E0(List* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item->userData;
    return nullptr;
}

// @decomp va=0x1404b8830 symbol=ListView_GetData_4B8830 status=cleaned name=vgui::ListViewPanel::vfunc_241 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* ListView_GetData_4B8830(ListView* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item->data;
    return nullptr;
}

#pragma optimize("t", on)

// @decomp va=0x1404d6c40 symbol=PanelListPanel_GetSecond_4D6C40 status=cleaned name=vgui::PanelListPanel::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* PanelListPanel_GetSecond_4D6C40(PanelListPanel* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item.second;
    return nullptr;
}

// @decomp va=0x1404d6c80 symbol=PanelListPanel_GetFirst_4D6C80 status=cleaned name=vgui::PanelListPanel::vfunc_241 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* PanelListPanel_GetFirst_4D6C80(PanelListPanel* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item.first;
    return nullptr;
}

#pragma optimize("", on)

// @decomp va=0x1404eb490 symbol=Sectioned_GetData_4EB490 status=cleaned name=vgui::SectionedListPanel::vfunc_269 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Sectioned_GetData_4EB490(Sectioned* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item->data;
    return nullptr;
}

// @decomp va=0x140507eb0 symbol=Tree_GetData_507EB0 status=cleaned name=CVGuiTree::vfunc_244 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Tree_GetData_507EB0(Tree* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item->data;
    return nullptr;
}

// @decomp va=0x14050ee60 symbol=Menu_GetItem_50EE60 status=cleaned name=sub_14050ee60 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Menu_GetItem_50EE60(Menu* self, int id)
{
    if (self->Valid(id))
        return self->entries[id].item;
    return nullptr;
}
