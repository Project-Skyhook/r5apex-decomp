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
extern "C" u16 g_treeCapacity_1427BF0E0;
extern "C" u32 g_rootAndCount_1427BF0F0;
extern "C" u16 g_firstFree_1427BF0F4;
extern "C" u16 g_lastAllocated_1427BF0F6;

static FORCEINLINE NavTreeNode* Nodes()
{
    return static_cast<NavTreeNode*>(g_treeStorage_1427BF0D8.data);
}

DECOMP_NOINLINE NavTreeNode* TreeLinks_140F40580(u16, u16 index)
{
    static NavTreeNode invalid;
    return index != 0xffff ? &Nodes()[index] : &invalid;
}
}

// @decomp va=0x140f3ead0 symbol=PurgeNavigationTree_140F3EAD0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void PurgeNavigationTree_140F3EAD0()
{
    constexpr u16 invalid = 0xffff;
    if (g_lastAllocated_1427BF0F6 != invalid)
    {
        u16 index = 0;
        index = index >= g_treeCapacity_1427BF0E0 ? invalid : index;
        while (index != invalid)
        {
            if (index < g_treeCapacity_1427BF0E0 && index <= g_lastAllocated_1427BF0F6
                && TreeLinks_140F40580(g_lastAllocated_1427BF0F6, index)->left != index)
            {
                NavTreeNode& node = Nodes()[index];
                node.count = 0;
                BufferCleanup::Purge(node.storage);
                BufferCleanup::Purge(node.storage);
                const u16 firstFree = g_firstFree_1427BF0F4;
                _WriteBarrier();
                u64 address;
                _addcarry_u64(0, reinterpret_cast<u64>(Nodes()), 0, &address);
                NavTreeNode* nodes = reinterpret_cast<NavTreeNode*>(address);
                nodes[index].right = firstFree;
                Nodes()[index].left = index;
                g_firstFree_1427BF0F4 = index;
            }
            if (index == g_lastAllocated_1427BF0F6)
                break;

            const u16 candidate = index + 1;
            u16 next = invalid;
            if (candidate < g_treeCapacity_1427BF0E0)
                next = candidate;
            index = next;
        }
        g_rootAndCount_1427BF0F0 = invalid;
    }

    g_firstFree_1427BF0F4 = invalid;
    BufferCleanup::Purge(g_treeStorage_1427BF0D8);
    g_lastAllocated_1427BF0F6 = invalid;
}
