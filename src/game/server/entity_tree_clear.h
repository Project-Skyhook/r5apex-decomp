#pragma once
#include "tier1/utl_tree_clear.h"
#include <intrin.h>

namespace ServerTree
{
struct InvalidLinks
{
    u16 left, right, parent, tag;

    InvalidLinks()
    {
        _ReadWriteBarrier();
        left = 0xffff;
        right = 0xffff;
        parent = 0xffff;
        tag = 1;
    }
};

using UtlTree::Clear;
}
