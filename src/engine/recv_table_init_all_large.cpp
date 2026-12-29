// Source Engine: Batch-initializes an array of RecvTable descriptors and their decoders.

#include "tier0/platform.h"

namespace
{
struct RecvTable;
struct RecvProp
{
    int type;
    byte reserved[28];
    RecvTable* child;
};

struct RecvTable
{
    void* properties;
    RecvProp** props;
    int count;
    byte reserved[0x4ac];
    void* decoder;
    const char* name;
    bool initialized, inList;
};

struct Entry
{
    RecvTable* table;
    u16 prev, next;
};

struct TableList
{
    Entry* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, free, count, allocated, last;

    FORCEINLINE bool Contains(u16 i) const
    {
        if (i >= capacity || i > last)
            return false;
        return nodes[i].prev != i;
    }

    FORCEINLINE void Append(u16 i, RecvTable* table)
    {
        if (i == 0xffff)
            return;
        if (Contains(i))
        {
            Entry* old = &nodes[i];
            if (old->prev != 0xffff)
                nodes[old->prev].next = old->next;
            else
                head = old->next;
            if (old->next != 0xffff)
                nodes[old->next].prev = old->prev;
            else
                tail = old->prev;
            old->prev = old->next = i;
            --count;
        }

        Entry* node = &nodes[i];
        node->next = 0xffff;
        u16 prev = tail;
        node->prev = tail;
        tail = i;
        if (prev == 0xffff)
            head = i;
        else
            nodes[prev].next = i;
        ++count;
        nodes[i].table = table;
    }
};

extern "C" TableList g_RecvTables_141731F10;
extern "C" u16 AllocateEntry_1402251F0();
extern "C" void Error_140464C60(const char*, ...);
}

extern "C" void RecvTable_Init_140219940(RecvTable*);
static FORCEINLINE void InitTable(RecvTable* table)
{
    if (table->inList)
        return;
    if (table->decoder)
        Error_140464C60("RecvTable_Init: table '%s' has a decoder already.", table->name);
    table->inList = true;
    g_RecvTables_141731F10.Append(AllocateEntry_1402251F0(), table);
    for (int i = 0; i < table->count; ++i)
    {
        RecvProp* prop = table->props[i];
        if (prop->type == 10)
            RecvTable_Init_140219940(prop->child);
    }
}

// @decomp va=0x140219750 symbol=RecvTable_InitAll_140219750 status=cleaned name=RecvTable_InitAll_140219750 subsys=engine_core
extern "C" DECOMP_NOINLINE bool RecvTable_InitAll_140219750(RecvTable** tables, int count)
{
    for (int i = 0; i < count; ++i)
        InitTable(tables[i]);
    return true;
}
