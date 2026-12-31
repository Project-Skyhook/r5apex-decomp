#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace NetworkTree
{
struct Tree;
struct Header
{
    u8 flags, type;
    u16 words;
};
extern "C" void VisitLeaf_1402EC190(u32* count, Tree* tree, u32* data);
}
using namespace NetworkTree;

// @decomp va=0x1402ec9c0 symbol=WalkTree_1402EC9C0 status=cleaned name=WalkTree subsys=network
extern "C" DECOMP_NOINLINE void WalkTree_1402EC9C0(u32* count, Tree* tree, u32* data, u32 type)
{
    switch (type)
    {
    case 2:
        return;
    case 3:
    {
        u32* child = data + (sizeof(u32) + sizeof(Header) * data[0]) / sizeof(u32);
        auto* countInput = PointerOps::ThroughCarry(count);
        auto* treeInput = tree;
        for (u32 i = 0; i < data[0]; ++i)
        {
            WalkTree_1402EC9C0(countInput, treeInput, child, reinterpret_cast<Header*>(data + i)[1].type);
            child += reinterpret_cast<Header*>(data + i)[1].words;
        }
        break;
    }
    case 4:
        return;
    case 5:
        return;
    case 6:
        return;
    case 7:
        return;
    case 8:
        VisitLeaf_1402EC190(count, tree, data);
        break;
    case 9:
        return;
    }
}
