// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Lump { int offset, size, version, id; };
struct Map { byte pad[12]; unsigned last; Lump lumps[128]; };
struct Entry { int id; u16 flags, version; int offset, size; };
struct Directory { int count; Entry entries[1]; };
struct Bytes { byte* data; s64 capacity, grow; };
struct Node { int id; u16 flags, version; Bytes buffer; u16 prev, next; };
struct List
{
    Node* nodes;
    s64 capacity, grow;
    u16 head, tail, free, count, total, last;
};
}
extern "C" List g_List_14172DD30;
extern "C" Map* g_Map_14832D538;
extern "C" bool g_Loaded_1481854B3;
extern "C" void GlobalLinkedBufList_PurgeAll();
extern "C" u16 UtlLinkedList40_AllocGlobal_14172DD30();
extern "C" void Resize_1401C78E0(Bytes*, s64);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static DECOMP_NOINLINE void Unlink_1401E0370(List*, u16 index)
{
    List& list = g_List_14172DD30;
    if (index >= (u16)list.capacity || index > list.last)
        return;
    Node& node = list.nodes[index];
    if (node.prev == index)
        return;
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}

static FORCEINLINE u16 Append(void*)
{
    List& list = g_List_14172DD30;
    u16 index = UtlLinkedList40_AllocGlobal_14172DD30();
    if (index == 0xffff)
        return 0xffff;
    Unlink_1401E0370(&list, index);
    Node& node = list.nodes[index];
    node.next = 0xffff;
    u16 tail = list.tail;
    node.prev = tail;
    list.tail = index;
    if (tail == 0xffff)
        list.head = index;
    else
        list.nodes[tail].next = index;
    ++list.count;
    Bytes& buffer = list.nodes[index].buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    return index;
}

// @decomp va=0x1401dbf40 symbol=LoadGameLumps_1401DBF40 status=matched name=sub_1401dbf40 subsys=engine_core
extern "C" void LoadGameLumps_1401DBF40(void*, void* data)
{
    void* saved = data;
    Map* map = g_Map_14832D538;
    GlobalLinkedBufList_PurgeAll();
    g_Loaded_1481854B3 = true;
    Lump* lump = map->last < 35 ? nullptr : &map->lumps[35];
    if (!lump || lump->size <= 0)
        return;
    Directory* directory = (Directory*)((byte*)map + lump->offset);
    for (int i = 0; i < directory->count; ++i)
    {
        Entry& entry = directory->entries[i];
        int size = entry.size;
        u16 version = entry.version;
        u16 flags = entry.flags;
        int id = entry.id;
        u16 index = Append(saved);
        g_List_14172DD30.nodes[index].id = id;
        g_List_14172DD30.nodes[index].flags = flags;
        g_List_14172DD30.nodes[index].version = version;
        Resize_1401C78E0(&g_List_14172DD30.nodes[index].buffer, size);
        Copy_14119E100(g_List_14172DD30.nodes[index].buffer.data, (byte*)map + entry.offset, size);
    }
}
