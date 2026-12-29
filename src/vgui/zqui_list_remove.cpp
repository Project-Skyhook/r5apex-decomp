#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};


struct Vector {
    int* data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Remove(int id)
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
                memmove(&data[index], &data[index + 1], move * sizeof(int));
                n = count;
            }
            count = n - 1;
        }
    }
};
struct Node {
    int left, right;
    byte pad[24];
};
struct Tree {
    void* comparator;
    Node* nodes;
    byte pad[0x14];
    int count;
    int free;
};
struct Column {
    byte pad[0x30];
    Tree tree;
    byte pad2[0x18];
};
struct Row {
    byte pad[0x30];
    int* indices;
};
struct Entry {
    Row* row;
    int prev, next;
};
struct List {
    struct Methods {
        void* a[56];
        void (*Post)(List*, KeyValues*);
        void* b[15];
        void (*Invalidate)(List*, bool, bool);
    }* methods;
    byte pad[0x280];
    Column* columns;
    byte pad2[0x20];
    byte* order;
    byte pad3[0x10];
    int count;
    byte pad4[0x2c];
    Entry* rows;
    s64 capacity, grow;
    int head, tail, free, size, allocated, last;
    void* unknown;
    Vector visible;
    byte pad5[0x40];
    Vector selected;

    FORCEINLINE void Unlink(int id)
    {
        bool linked;
        if (unsigned(id) < unsigned(capacity) && id <= last)
            linked = rows[id].prev != id;
        else
            linked = false;
        if (linked) {
            Entry& entry = rows[id];
            if (entry.prev != -1)
                rows[entry.prev].next = entry.next;
            else
                head = entry.next;
            if (entry.next != -1)
                rows[entry.next].prev = entry.prev;
            else
                tail = entry.prev;
            entry.next = id;
            entry.prev = id;
            --size;
        }
    }
};
extern "C" void Unlink_1404B66B0(Tree*, int);
extern "C" void Delete_1404B1430(Entry*, Row*);
}

// @decomp va=0x1404b1530 symbol=List_Remove_1404B1530 status=cleaned name=vgui::ListPanel::RemoveItem subsys=vgui_and_input
extern "C" void List_Remove_1404B1530(List* self, int id)
{
    auto row = self->rows[id].row;
    if (!row)
        return;
    for (int i = 0; i < self->count; ++i) {
        auto index = self->order[i];
        if (index == 255)
            continue;
        auto& tree = self->columns[index].tree;
        int node = row->indices[i];
        if (node != -1) {
            Unlink_1404B66B0(&tree, node);
            tree.nodes[node].left = node;
            tree.nodes[node].right = tree.free;
            --tree.count;
            tree.free = node;
        }
    }
    self->selected.Remove(id);
    self->methods->Post(self, new KeyValues("ItemDeselected"));
    self->visible.Remove(id);
    self->Unlink(id);
    auto entries = self->rows;
    entries[id].next = self->free;
    self->free = id;
    Delete_1404B1430(entries, row);
    self->methods->Invalidate(self, false, false);
}
