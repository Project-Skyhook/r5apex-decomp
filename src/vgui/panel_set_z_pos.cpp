// @decomp-ltcg
#include <intrin.h>
#include <string.h>
#include <stddef.h>
#include "tier0/platform.h"

namespace
{
struct VPanel;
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
};

struct VPanelMethods {
    void* slots[42];
    int (*Count)(VPanel*);
    VPanel* (*Child)(VPanel*, int);
};
struct VPanel {
    VPanelMethods* methods;
    Vector children;
    VPanel* parent;
    byte pad30[0x5C];
    short z;
    byte pad8e[0x1A];
    VPanel* previous;
    VPanel* next;
    VPanel* visibleChildren;
    VPanel* hiddenChildren;
    int visibleCount;
    bool inVisibleChildren;
    bool inHiddenChildren;
};
static_assert(offsetof(VPanel, previous) == 0xA8, "Panel list layout");
static_assert(offsetof(VPanel, inVisibleChildren) == 0xCC, "Panel membership");

static FORCEINLINE void UnlinkVisiblePanel(VPanel* p)
{
    auto* previous = p->previous;
    u64 parentBits;
    _addcarry_u64(0, reinterpret_cast<u64>(p->parent), 0, &parentBits);
    auto* parent = reinterpret_cast<VPanel*>(parentBits);
    auto* next = p->next;
    if (previous)
        previous->next = next;
    else
        parent->visibleChildren = next;
    if (p->next)
        p->next->previous = p->previous;
    p->previous = nullptr;
    p->next = nullptr;
    --p->parent->visibleCount;
    p->inVisibleChildren = false;
}
}

// @decomp va=0x14052b6b0 symbol=VPanel_Z_14052B6B0 status=cleaned name=vgui::VPanel::SetZPos subsys=vgui_and_input
extern "C" void VPanel_Z_14052B6B0(VPanel* panel, int z)
{
    panel->z = static_cast<short>(z);
    if (!panel->parent)
        return;
    int count = panel->parent->methods->Count(panel->parent);
    int i;
    for (i = 0; i < count; ++i) {
        if (panel->parent->methods->Child(panel->parent, i) == panel)
            break;
    }
    for (;;) {
        VPanel* prev = nullptr;
        VPanel* next = nullptr;
        if (i > 0)
            prev = panel->parent->methods->Child(panel->parent, i - 1);
        if (i < count - 1)
            next = panel->parent->methods->Child(panel->parent, i + 1);
        if (i > 0 && prev && prev->z > panel->z) {
            panel->parent->children.Set(i, prev);
            panel->parent->children.Set(i - 1, panel);
            --i;
        } else if (i < count - 1 && next && next->z < panel->z) {
            panel->parent->children.Set(i, next);
            panel->parent->children.Set(i + 1, panel);
            ++i;
        } else {
            break;
        }
    }
    // The visible list keeps equal-depth panels in insertion order.
    if (panel->inVisibleChildren) {
        UnlinkVisiblePanel(panel);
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
    }
}
