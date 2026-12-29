#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: QueryList_InsertAfter.
// ---------------------------------------------------------------------------

namespace
{
constexpr u16 Invalid = 0xFFFF;

struct QueryHead
{
    u16 first, last, count;
    u16 prev, next;
};

struct QueryList
{
    QueryHead* data;
    int capacity;
    byte pad[12];
    u16 first, last, free, count;
    u16 allocated, lastIndex;

    FORCEINLINE bool IsValid(u16 index)
    {
        if (index >= (u16)capacity || index > lastIndex)
            return false;
        return data[index].prev != index;
    }

    FORCEINLINE void Unlink(u16 index)
    {
        if (!IsValid(index))
            return;
        auto& node = data[index];
        if (node.prev != Invalid)
            data[node.prev].next = node.next;
        else
            first = node.next;
        if (node.next != Invalid)
            data[node.next].prev = node.prev;
        else
            last = node.prev;
        node.prev = node.next = index;
        --count;
    }

    FORCEINLINE void LinkAfter(u16 previous, u16 index)
    {
        if (IsValid(index))
            Unlink(index);
        auto& node = data[index];
        node.prev = previous;
        if (previous == Invalid)
        {
            node.next = first;
            first = index;
        }
        else
        {
            auto& before = data[previous];
            node.next = before.next;
            before.next = index;
        }
        if (node.next == Invalid)
            last = index;
        else
            data[node.next].prev = index;
        ++count;
    }
};
extern "C" u16 Allocate_1406B3510(QueryList*);
}

// @decomp va=0x14069ad70 symbol=QueryList_InsertAfter status=cleaned name=QueryList_InsertAfter subsys=client_entities
extern "C" u16 QueryList_InsertAfter(QueryList* list, u16 previous)
{
    u16 index = Allocate_1406B3510(list);
    if (index == Invalid)
        return Invalid;
    list->LinkAfter(previous, index);
    return index;
}
