// Source Engine codecs/miles: FindError implementation.
#include "tier0/platform.h"

namespace
{
struct Compiler;
struct Node
{
    int kind;
    int flags;
    int childCount;
    u8 reserved[0x24];
    Node* children[1];
};
}

// @decomp va=0x141076760 symbol=FindError_141076760 status=cleaned name=FindError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* FindError_141076760(Compiler* compiler, Node* node)
{
    for (int index = 0; index < node->childCount; ++index)
    {
        Node* child = node->children[index];
        if (child->kind == 5)
            continue;
        Node* result = FindError_141076760(compiler, child);
        if (result)
            return result;
    }
    return nullptr;
}
