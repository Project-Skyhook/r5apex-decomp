// Source Engine vscript (codecs/miles): Miles_PropagateType implementation.
#include "tier0/platform.h"


namespace
{
struct Type { int kind, pad, tag; };
struct Node
{
    int kind;
    u8 reserved[12];
    Type* type;
    u8 pad[24];
    Node* children[1];
};
struct Parser
{
    u8 padding[0x390];
    struct VM { u8 reserved[0x60]; u8* shared; }* vm;
};
static FORCEINLINE Type* TypeAt(Parser* parser, int offset)
{
    return reinterpret_cast<Type*>(*reinterpret_cast<u8**>(parser->vm->shared + 0x4208) + offset);
}
}

// @decomp va=0x141079d10 symbol=Miles_PropagateType_141079D10 status=cleaned name=Miles_PropagateType subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_PropagateType_141079D10(Parser* parser, Node* node, Node** terms, int count)
{
    node->type = node->children[0]->type;
    bool hasFloat = false, hasVector = false;
    int next = 1;
    for (int i = 0; i < count; ++i)
    {
        if (terms[i]->kind != 5)
        {
            node->children[next] = terms[i];
            Type* type = terms[i]->type;
            if (!type->kind)
            {
                if (type->tag == 0x5000004)
                    hasFloat = true;
                else if (type->tag == 0x40000)
                    hasVector = true;
            }
            ++next;
        }
    }
    if (hasVector)
        node->type = TypeAt(parser, 0xb4f0);
    else if (hasFloat && (node->type->kind || node->type->tag != 0x40000))
        node->type = TypeAt(parser, 0x3c7a0);
}
