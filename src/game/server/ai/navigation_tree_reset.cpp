// @decomp-ltcg
// @decomp-flags /GA
#include "tier1/utl_buffer_purge.h"
#include <intrin.h>

namespace
{
struct NavTreeNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 tag;
    byte pad[8];
    BufferCleanup::Buffer storage;
    int count;

    NavTreeNode()
    {
        _ReadWriteBarrier();
        left = right = parent = 0xffff;
        tag = 1;
    }
};
static_assert(sizeof(NavTreeNode) == 48, "Unexpected navigation tree node size");

extern "C" BufferCleanup::Buffer g_treeStorage_1427BF0D8;
extern "C" u16 g_navRoot_1427BF0F0;
extern "C" int g_pathCount_1427C12D8;
extern "C" int g_navCount_14D4ECF9C;
extern "C" int g_navIndex_165DB1598;
struct NavSlot { u64 item; };
extern "C" NavSlot g_navSlots_14D4ECF40[8];

static FORCEINLINE NavTreeNode* Nodes()
{
    return static_cast<NavTreeNode*>(g_treeStorage_1427BF0D8.data);
}

extern "C" DECOMP_NOINLINE NavTreeNode* AI_NavTreeLinks_140F40580(u16, u16 index)
{
    static NavTreeNode invalid;
    return index != 0xffff ? &Nodes()[index] : &invalid;
}
}

// @decomp va=0x140efc2b0 symbol=ClearNavigationTreeCounts_140EFC2B0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearNavigationTreeCounts_140EFC2B0()
{
    g_pathCount_1427C12D8 = 0;
    u16 cur = g_navRoot_1427BF0F0;
    while (AI_NavTreeLinks_140F40580(0, cur)->left != 0xffff)
        cur = AI_NavTreeLinks_140F40580(0, cur)->left;

    while (cur != 0xffff)
    {
        Nodes()[cur].count = 0;
        if (AI_NavTreeLinks_140F40580(0, cur)->right != 0xffff)
        {
            cur = AI_NavTreeLinks_140F40580(0, cur)->right;
            while (AI_NavTreeLinks_140F40580(0, cur)->left != 0xffff)
                cur = AI_NavTreeLinks_140F40580(0, cur)->left;
        }
        else
        {
            u16 parent = AI_NavTreeLinks_140F40580(0, cur)->parent;
            while (AI_NavTreeLinks_140F40580(0, AI_NavTreeLinks_140F40580(0, cur)->parent)->right == cur)
            {
                cur = parent;
                if (parent == 0xffff)
                    break;
                parent = AI_NavTreeLinks_140F40580(0, parent)->parent;
            }
            cur = parent;
        }
    }

    g_navCount_14D4ECF9C = 0;
    g_navIndex_165DB1598 = 0;
    for (s32 i = 0; i < 8; ++i)
        g_navSlots_14D4ECF40[i] = {};
}
