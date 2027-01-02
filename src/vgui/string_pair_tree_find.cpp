#include "tier0/platform.h"
#include <intrin.h>
namespace
{
struct String
{
    const char* data;
    s64 capacity;
    s64 reserved;
    s64 length;
    String() : data(nullptr), capacity(0), reserved(0), length(0) {}
};
struct Pair { String key, value; };
struct Node { u16 left, right, parent, tag; Pair pair; };
struct Tree
{
    bool (*less)(const Pair*, const Pair*);
    Node* nodes;
    byte reserved[0x10];
    u16 root;
};
static_assert(sizeof(Node) == 0x48, "Tree node layout");
extern "C" void StrBuf_Assign_14047FA30(String*, const char*, s64);
extern "C" void StrPair_Free_14044F540(Pair*);
extern "C" Node* RBTree_GetNode_14052EC30(Tree*, u16);
}

// @decomp va=0x14052ccf0 size=212 status=cleaned symbol=RBTreeMap_FindStr
extern "C" DECOMP_NOINLINE u16 RBTreeMap_FindStr(Tree* self, const String* key)
{
    Pair tmp{};
    StrBuf_Assign_14047FA30(&tmp.key, key->data, key->length);
    u16 cur = self->root;
    while (cur != 0xffff)
    {
        if (self->less(&tmp, &self->nodes[cur].pair))
            cur = RBTree_GetNode_14052EC30(self, cur)->left;
        else if (self->less(&self->nodes[cur].pair, &tmp))
            cur = RBTree_GetNode_14052EC30(self, cur)->right;
        else
            break;
    }
    StrPair_Free_14044F540(&tmp);
    return cur;
}
