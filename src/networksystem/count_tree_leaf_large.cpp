// Source Engine networksystem: CountLeaf implementation.
#include "tier0/platform.h"

namespace TreeWalk
{
struct Tree;
struct Header
{
    byte flags, type;
    unsigned short words;
};
}
using namespace TreeWalk;

// @decomp va=0x1402ec8e0 symbol=CountLeaf_1402EC8E0 status=cleaned name=CountLeaf subsys=network
extern "C" DECOMP_NOINLINE void CountLeaf_1402EC8E0(unsigned* count, Tree* tree, unsigned* data, unsigned type)
{
    switch (type)
    {
    case 2:
        return;
    case 3:
    {
        unsigned* child = data + (sizeof(unsigned) + sizeof(Header) * data[0]) / sizeof(unsigned);
        for (unsigned i = 0; i < data[0]; ++i)
        {
            CountLeaf_1402EC8E0(count, tree, child, reinterpret_cast<Header*>(data + i)[1].type);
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
        *count += (reinterpret_cast<byte*>(data)[1] + 3u) >> 2;
        break;
    case 9:
        return;
    }
}
