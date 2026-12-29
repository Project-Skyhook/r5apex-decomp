// @decomp-ltcg
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct VPanel;
struct Client {
    struct Table {
        void* pad[10];
        void (*ChildAdded)(Client*, VPanel*);
    }* methods;
};
struct Vector;
extern "C" void Grow_1401EE690(Vector*, int);
struct Vector {
    VPanel** data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Set(int index, VPanel* panel)
    {
        int required = index + 1;
        int oldCount = count;
        if (oldCount < required) {
            int extra = required - oldCount;
            if (extra) {
                Grow_1401EE690(this, extra);
                s64 moved = _mm_cvtsi128_si32(_mm_cvtsi32_si128(count - oldCount)) - extra;
                if (moved > 0 && extra > 0)
                    memmove(data + required, data + oldCount, moved * sizeof(VPanel*));
            }
        }
        data[index] = panel;
    }
    FORCEINLINE void Remove(VPanel* id)
    {
        int index = -1;
        for (int i = 0; i < count; ++i)
        {
            if (data[i] == id)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            int n = count;
            s64 move = n - index - 1;
            if (move > 0)
            {
                memmove(&data[index], &data[index + 1], move * sizeof(VPanel*));
                n = count;
            }
            count = n - 1;
        }
    }
};
struct VPanelMethods {
    void* slots[23];
    void (*SetZ)(VPanel*, int);
    void* slots2[18];
    int (*Count)(VPanel*);
    VPanel* (*Child)(VPanel*, int);
};
struct VPanel {
    VPanelMethods* methods;
    Vector children;
    VPanel* parent;
    byte gap[0x10];
    Client* client;
    byte pad2[0x44];
    short z;
    unsigned char visible : 1;
    byte pad3[9];
    VPanel* sibling;
    void* spare;
    VPanel* previous;
    VPanel* next;
    VPanel* visibleChildren;
    VPanel* hiddenChildren;
    int visibleCount;
    bool inVisibleChildren;
    bool inHiddenChildren;
};
static DECOMP_NOINLINE void UnlinkVisiblePanel_14052C230(VPanel* p) {
    if (p->previous)
        p->previous->next = p->next;
    else
        p->parent->visibleChildren = p->next;
    if (p->next)
        p->next->previous = p->previous;
    p->previous = nullptr;
    p->next = nullptr;
    --p->parent->visibleCount;
    p->inVisibleChildren = false;
}
struct Surface {
    struct Table {
        void* pad[110];
        void (*BringToFront)(Surface*, VPanel*);
    }* methods;
};
extern "C" Surface* g_Surface_14D410958;
extern "C" void RemoveAt_14038D5C0(Vector*, int);
}

// @decomp va=0x14052baf0 symbol=VPanel_Front_14052BAF0 status=cleaned name=vgui::VPanel::MoveToFront subsys=vgui_and_input
extern "C" void VPanel_Front_14052BAF0(VPanel* panel)
{
    panel = reinterpret_cast<VPanel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)panel)));
    g_Surface_14D410958->methods->BringToFront(g_Surface_14D410958, panel);
    auto parent = panel->parent;
    if (!parent)
        return;
    auto& children = parent->children;
    int count = children.count;
    if (count && children.data[count - 1] != panel) {
        int index = -1;
        for (int i = 0; i < count; ++i) {
            if (children.data[i] == panel) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            RemoveAt_14038D5C0(&children, index);
            int end = children.count;
            Grow_1401EE690(&children, 1);
            children.data[end] = panel;
        }
    }
    for (int i = panel->parent->children.count - 2; i >= 0; --i) {
        auto item = panel->parent->children.data[i];
        if (item->z <= panel->z)
            break;
        panel->parent->children.Set(i + 1, item);
        panel->parent->children.Set(i, panel);
    }
    if (panel->inVisibleChildren) {
        UnlinkVisiblePanel_14052C230(panel);
        auto* parent = panel->parent;
        auto* head = parent->visibleChildren;
        VPanel* item;
        if (!head) {
            parent->visibleChildren = panel;
        } else {
            const short z = panel->z;
            item = head;
            while (z > item->z) {
                if (!item->next)
                    goto append;
                item = item->next;
            }
            while (z == item->z) {
                if (!item->next)
                    goto append;
                item = item->next;
            }
            if (auto* previous = item->previous) {
                panel->next = item;
                panel->previous = previous;
                previous->next = panel;
                panel->next->previous = panel;
            } else {
                parent->visibleChildren = panel;
                panel->next = head;
                head->previous = panel;
            }
        }
        goto inserted;
    append:
        item->next = panel;
        panel->previous = item;
    inserted:
        ++panel->parent->visibleCount;
        panel->inVisibleChildren = true;
    }
}
