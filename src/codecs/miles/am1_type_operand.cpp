// Source Engine codecs/miles: Miles_IsTypeOperand implementation.
#include "tier0/platform.h"

namespace
{
struct Compiler;
struct Node
{
    int kind;
    u8 reserved[0x24];
    int operation;
    u8 padding[0x0c];
    const Node* right;
};
}

// @decomp va=0x14106c6d0 symbol=Miles_IsTypeOperand_14106C6D0 status=cleaned name=Miles_IsTypeOperand subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_IsTypeOperand_14106C6D0(Compiler*, const Node* node)
{
    for (;;)
    {
        switch (node->kind)
        {
        case 3:
        case 4:
            switch (node->operation)
            {
            case 0x37:
                node = node->right;
                continue;
            case 0x38:
                return true;
            default:
                return false;
            }
        case 5:
        case 6:
        case 8:
            return true;
        default:
            return false;
        }
    }
}
