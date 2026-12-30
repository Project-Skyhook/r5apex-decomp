#pragma once

#include "tier0/platform.h"

namespace VGuiContextList
{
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

static FORCEINLINE void Unlink(UtlLL16_8* self, u16 elem)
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
}
