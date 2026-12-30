#include "tier0/platform.h"

namespace
{
struct Entry { int id; u16 index; };
struct Node { u16 left, right, parent, color; const char* text; u64 value; };
struct Tree { void* less; Node* data; u16 capacity; u8 pad[20]; u16 last; };
struct Activities { Entry* entries; u8 pad[16]; int count; };
extern "C" Activities g_Activities_1657892E8;
extern "C" Tree* g_Tree_1657895E0;
extern "C" Node* GetNode_1401B5460(Tree*, u16);
}

// @decomp va=0x140b38f20 symbol=GetActivityName_140B38F20 status=cleaned name=GetActivityName subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* GetActivityName_140B38F20(int id)
{
    Entry* entry = nullptr;
    for (int i = 0; i < g_Activities_1657892E8.count; ++i)
    {
        if (g_Activities_1657892E8.entries[i].id == id)
        {
            entry = &g_Activities_1657892E8.entries[i];
            break;
        }
    }
    if (!entry)
        return "(invalid activity index)";
    const char* name = nullptr;
    u16 index = entry->index;
    if (index < g_Tree_1657895E0->capacity && index <= g_Tree_1657895E0->last &&
        GetNode_1401B5460(g_Tree_1657895E0, index)->left != index)
        name = g_Tree_1657895E0->data[index].text;
    return name;
}
