// @decomp-ltcg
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
struct Vector {
    VPanel** data;
    s64 capacity, grow;
    int count;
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
extern "C" void Grow_1401EE690(Vector*, int);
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
static DECOMP_NOINLINE void UnlinkHiddenPanel_14052C2A0(VPanel* p) {
    if (p->previous)
        p->previous->next = p->next;
    else
        p->parent->hiddenChildren = p->next;
    if (p->next)
        p->next->previous = p->previous;
    p->previous = nullptr;
    p->next = nullptr;
    p->inHiddenChildren = false;
}

}

// @decomp va=0x14052b3e0 symbol=VPanel_Parent_14052B3E0 status=cleaned name=vgui::VPanel::SetParent subsys=vgui_and_input
extern "C" void VPanel_Parent_14052B3E0(VPanel* panel, VPanel* owner)
{
    if (panel == owner || panel->parent == owner)
        return;
    if (panel->parent) {
        if (panel->visible)
            UnlinkVisiblePanel_14052C230(panel);
        else
            UnlinkHiddenPanel_14052C2A0(panel);
        for (int i = 0; i < panel->parent->methods->Count(panel->parent); ++i) {
            auto child = panel->parent->methods->Child(panel->parent, i);
            if (child->sibling == panel)
                child->sibling = nullptr;
        }
        panel->parent->children.Remove(panel);
        panel->parent = nullptr;
    }
    if (owner) {
        panel->parent = owner;
        auto& children = owner->children;
        int size = children.count;
        int index = -1;
        for (int i = 0; i < size; ++i) {
            if (children.data[i] == panel) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            Grow_1401EE690(&children, 1);
            children.data[size] = panel;
        }
        panel->methods->SetZ(panel, panel->z);
        if (panel->visible) {
            auto* parent = panel->parent;
            auto* head = parent->visibleChildren;
            VPanel* item;
            if (!head) {
                parent->visibleChildren = panel;
            } else {
                const short z = panel->z;
                item = head;
                while (z > item->z) {
                    auto* next = item->next;
                    if (!next)
                        goto append;
                    item = next;
                }
                while (z == item->z) {
                    auto* next = item->next;
                    if (!next)
                        goto append;
                    item = next;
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
        } else {
            auto* parent = panel->parent;
            auto* head = panel->parent->hiddenChildren;
            parent->hiddenChildren = panel;
            if (head) {
                panel->next = head;
                head->previous = panel;
            }
            panel->inHiddenChildren = true;
        }
        if (auto client = panel->parent->client)
            client->methods->ChildAdded(client, panel);
    }
}
