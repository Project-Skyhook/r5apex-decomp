// @decomp-ltcg
#include "tier0/platform.h"
#include "tier1/stricmp.h"

namespace
{
struct Node
{
    byte pad00[0x10];
    const char* name;
    byte pad18[0x8];
    Node* next;
};
struct Manager
{
    struct Methods
    {
        void* pad00[12];
        Node* (*First)(Manager*);
    }* methods;
};
extern "C" Manager* g_Manager_14B37C3C0;
extern "C" Node* g_List_14B37B888;

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

// @decomp va=0x1402d4410 symbol=Network_FindCommand status=cleaned subsys=network
extern "C" DECOMP_NOINLINE Node* Network_FindCommand(const char* name)
{
    auto* manager = g_Manager_14B37C3C0;
    auto* node = manager ? manager->methods->First(manager) : g_List_14B37B888;
    for (; node; node = node->next)
        if (!Compare_140466D30(node->name, name))
            return node;
    return nullptr;
}
