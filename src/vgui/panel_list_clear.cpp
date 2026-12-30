#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* reserved[37];
        void (*Delete)(Panel*, int);
    }* methods;
};

struct Node
{
    Panel* panel;
    void* label;
    int previous;
    int next;
};

struct PanelList
{
    struct Methods
    {
        void* reserved[72];
        void (*InvalidateLayout)(PanelList*, int, int);
    }* methods;
    byte fields[0x278];
    Node* nodes;
    s64 capacity;
    s64 growSize;
    int head;
    int tail;
    int free;
    int count;
    int used;
    int lastAllocated;
    byte layout[0x20];
    int selected;
};
}

// @decomp va=0x1404d6d90 symbol=ClearPanelList_1404D6D90 status=cleaned name=vgui::PanelListPanel::DeleteAllItems subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearPanelList_1404D6D90(PanelList* list)
{
    for (int i = list->head; i != -1; i = list->nodes[i].next)
        if (Panel* panel = list->nodes[i].panel)
            panel->methods->Delete(panel, 1);

    if (list->lastAllocated != -1)
    {
        for (int i = list->head; i != -1;)
        {
            Node& node = list->nodes[i];
            const int next = node.next;
            _ReadWriteBarrier();
            node.previous = i;
            node.next = next == -1 ? list->free : next;
            i = next;
        }
        if (list->head != -1)
            list->free = list->head;
        list->head = list->tail = -1;
        list->count = 0;
    }

    volatile PanelList* owner = list;
    owner->selected = 0;
    auto* methods = owner->methods;
    methods->InvalidateLayout(list, 0, 0);
}
