#include "tier0/platform.h"

namespace
{
struct Entry { int id; u16 index; };
struct Node { u16 left, right, parent, color; const char* text; u64 value; };
struct Tree { void* less; Node* data; u16 capacity; u8 pad[20]; u16 last; };
struct Activities { Entry* entries; u8 pad[16]; int count; };
extern "C" Activities g_Activities_1647BEE50;
extern "C" Tree* g_Tree_1647D8B58;
extern "C" Node* GetNode_1401B5460(Tree*, u16);
}

// @decomp va=0x1407ba240 symbol=GetActivityName_1407BA240 status=cleaned name=GetActivityName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetActivityName_1407BA240(int id)
{
    Entry* entry = nullptr;
    for (int i = 0; i < g_Activities_1647BEE50.count; ++i)
    {
        if (g_Activities_1647BEE50.entries[i].id == id)
        {
            entry = &g_Activities_1647BEE50.entries[i];
            break;
        }
    }
    if (!entry)
        return "(invalid activity index)";
    const char* name = nullptr;
    u16 index = entry->index;
    if (index < g_Tree_1647D8B58->capacity && index <= g_Tree_1647D8B58->last &&
        GetNode_1401B5460(g_Tree_1647D8B58, index)->left != index)
        name = g_Tree_1647D8B58->data[index].text;
    return name;
}
