// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

namespace VguiStickUnlinkImpl
{

struct ListPanelScrollA { u8 pad0[0x3C4]; float stickY; u8 pad1[0x08]; float deadzone; };
struct ListPanelScrollB { u8 pad0[0x388]; float stickY; u8 pad1[0x14]; float deadzone; };

struct Vec2 { float x, y; };
struct QuadVert { float x, y, u, v; u32 color; float padding; };
struct QuadVertex
{
    float x, y;     // 0x00
    float u, v;     // 0x08? wait: look at offsets:
};
// Check exact offsets from 0x14053ea80:
// v0: [0x00]=x0, [0x04]=y0, [0x08]=z, [0x0c]=col, [0x10]=u0, [0x14]=v0
// v1: [0x18]=x1, [0x1c]=y0, [0x20]=z, [0x24]=col, [0x28]=u1, [0x2c]=v0
// v2: [0x30]=x1, [0x34]=y1, [0x38]=z, [0x3c]=col, [0x40]=u1, [0x44]=v1
// v3: [0x48]=x0, [0x4c]=y1, [0x50]=z, [0x54]=col, [0x58]=u0, [0x5c]=v1
struct GuiVert
{
    float x, y, z;
    u32 color;
    float u, v;
};

struct Node16_24 { u8 data[0x10]; u16 prev; u16 next; u32 pad; };
struct Bucket16_10 { u16 head; u16 tail; u16 count; u16 a; u16 b; };
struct MultiList16_24
{
    Node16_24* nodes; // 0x00
    u64 pad0[2];      // 0x08
    Bucket16_10* buckets; // 0x18
    u64 pad1[6];      // 0x20
    u8 pad2[0x4];     // 0x50
    int numAllocated; // 0x54
};

struct Node16_80 { u8 data[0x48]; u16 prev; u16 next; u8 tail[0x4]; };
struct UtlLL16_80
{
    Node16_80* memory; // 0x00
    u16 allocCount;    // 0x08
    u16 growSize;      // 0x0A
    u8 pad0[0x0C];     // 0x0C
    u16 head;          // 0x18
    u16 tail;          // 0x1A
    u16 firstFree;     // 0x1C
    u16 elemCount;     // 0x1E
    u16 numAlloc;      // 0x20
    u16 maxElem;       // 0x22
};

struct Node32_5E0 { u8 data[0x5D8]; int prev; int next; };
struct UtlLL32_5E0
{
    Node32_5E0* memory; // 0x00
    int allocCount;     // 0x08
    int growSize;       // 0x0C
    u64 pad0;           // 0x10
    int head;           // 0x18
    int tail;           // 0x1C
    int firstFree;      // 0x20
    int elemCount;      // 0x24
    int numAlloc;       // 0x28
    int maxElem;        // 0x2C
};

struct IntrusiveOwner
{
    u8 pad0[0xB8];
    struct IntrusiveNode* head;
    u64 pad1;
    int count;
};

struct IntrusiveNode
{
    u8 pad0[0x28];
    IntrusiveOwner* owner; // 0x28
    u8 pad1[0x78];
    IntrusiveNode* prev;   // 0xA8
    IntrusiveNode* next;   // 0xB0
    u8 pad2[0x14];
    u8 linked;             // 0xCC
};

struct InputWin32
{
    u8 pad0[0x368];
    u8 defaultContext[0x5D8];
    int activeContext;
    u32 pad1;
    u8* contexts;
};

}
using namespace VguiStickUnlinkImpl;

// @decomp va=0x1404b3f60 symbol=ListPanel_OnStick status=cleaned name=vgui::ListPanel::OnStick subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_OnStick(ListPanelScrollA* self, int axis, int rawVal)
{
    if (axis != 3)
        return;
    float v = (static_cast<float>(rawVal) - -32768.0f) * 2.0f / 65535.0f - 1.0f;
    self->stickY = v;
    if (static_cast<float>(fabs(v)) < self->deadzone)
        self->stickY = 0.0f;
}

// @decomp va=0x1404ebbe0 symbol=SectionedListPanel_OnStick status=cleaned name=vgui::SectionedListPanel::OnStick subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedListPanel_OnStick(ListPanelScrollB* self, int axis, int rawVal)
{
    if (axis != 3)
        return;
    float v = (static_cast<float>(rawVal) - -32768.0f) * 2.0f / 65535.0f - 1.0f;
    self->stickY = v;
    if (static_cast<float>(fabs(v)) < self->deadzone)
        self->stickY = 0.0f;
}

// @decomp va=0x14052e370 symbol=UtlLL32_5E0_Unlink status=cleaned name=CUtlLinkedList::Unlink_5E0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlLL32_5E0_Unlink(UtlLL32_5E0* self, int elem)
{
    if ((u32)elem < (u32)self->allocCount && elem <= self->maxElem)
    {
        Node32_5E0& node = self->memory[elem];
        if (node.prev != elem)
        {
            if (node.prev != -1)
                self->memory[node.prev].next = node.next;
            else
                self->head = node.next;

            if (node.next != -1)
                self->memory[node.next].prev = node.prev;
            else
                self->tail = node.prev;

            node.next = elem;
            node.prev = elem;
            --self->elemCount;
        }
    }
}

namespace VguiHandlesUnlinkImpl
{
struct Node16_40 { u8 data[0x20]; u16 prev; u16 next; u8 tail[0x4]; };
struct UtlLL16_40
{
    Node16_40* memory; // 0x00
    u16 allocCount;    // 0x08
    u16 growSize;      // 0x0A
    u8 pad0[0x0C];     // 0x0C
    u16 head;          // 0x18
    u16 tail;          // 0x1A
    u16 firstFree;     // 0x1C
    u16 elemCount;     // 0x1E
    u16 numAlloc;      // 0x20
    u16 maxElem;       // 0x22
};

struct Node16_8 { u32 data; u16 prev; u16 next; };
struct UtlLL16_8
{
    Node16_8* memory;
    u16 allocCount;
    u16 growSize;
    u8 pad0[0x0C];
    u16 head;
    u16 tail;
    u16 firstFree;
    u16 elemCount;
    u16 numAlloc;
    u16 maxElem;
};

struct Node32_24 { u8 data[0x10]; int prev; int next; };
struct UtlLL32_24
{
    Node32_24* memory;
    int allocCount;
    int growSize;
    u64 pad0;
    int head;
    int tail;
    int firstFree;
    int elemCount;
    int numAlloc;
    int maxElem;
};

struct HandleEntry16 { u32 serial; u32 pad; void* ptr; };
struct CVGuiHandles
{
    u8 pad0[0x10];
    HandleEntry16* entries; // 0x10
    u64 pad1[2];            // 0x18
    u32 capacity;           // 0x28
};
}
using namespace VguiHandlesUnlinkImpl;

// @decomp va=0x14052ece0 symbol=UtlLL16_8_Unlink status=cleaned name=CUtlLinkedList::Unlink_8 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlLL16_8_Unlink(UtlLL16_8* self, u16 elem)
{
    if (elem < self->allocCount && elem <= self->maxElem)
    {
        Node16_8& node = self->memory[elem];
        if (node.prev != elem)
        {
            if (node.prev != 0xFFFF)
                self->memory[node.prev].next = node.next;
            else
                self->head = node.next;

            if (node.next != 0xFFFF)
                self->memory[node.next].prev = node.prev;
            else
                self->tail = node.prev;

            node.next = elem;
            node.prev = elem;
            --self->elemCount;
        }
    }
}

