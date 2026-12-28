// @decomp-flags /EHa /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ParticleTree
{
struct KeyValue
{
    u64 key, value;
};

struct String
{
    union { char* text; char local[16]; };
    size_t length, capacity;
};

struct StringPair
{
    String key, value;
};

template<class T>
struct Node
{
    Node *left, *parent, *right;
    byte color, nil;
    T item;
};

using PairNode = Node<KeyValue>;
using StringNode = Node<StringPair>;
static_assert(sizeof(PairNode) == 48, "Tree node layout");
static_assert(sizeof(StringNode) == 96, "String tree node layout");

extern PairNode* Allocate_140B2B710(void*);
extern StringNode* Allocate_140B2B790(void*);
extern void Release_140B2A470(void*, PairNode*);
extern void Release_140B2A490(void*, StringNode*);
extern void CopyString_1401E1200(String*, const String*);
}

using namespace ParticleTree;

// @decomp va=0x140b2b5e0 symbol=CreatePairNode_140B2B5E0 status=cleaned name=sub_140b2b5e0 subsys=particles
extern "C" DECOMP_NOINLINE PairNode* CreatePairNode_140B2B5E0(void* tree, const KeyValue* item)
{
    PairNode* node = Allocate_140B2B710(tree);
    node->color = 0;
    node->nil = 0;
    try
    {
        node->item = *item;
    }
    catch (...)
    {
        Release_140B2A470(nullptr, node);
        throw;
    }
    return node;
}

static FORCEINLINE void CopyPair(StringPair* dest, const StringPair* source)
{
    CopyString_1401E1200(&dest->key, &source->key);
    CopyString_1401E1200(&dest->value, &source->value);
}

// @decomp va=0x140b2b6b0 symbol=CreateStringNode_140B2B6B0 status=cleaned name=sub_140b2b6b0 subsys=particles
extern "C" DECOMP_NOINLINE StringNode* CreateStringNode_140B2B6B0(void* tree, const StringPair* item)
{
    // Preserve the source pointer across the allocation call.
    auto* source = reinterpret_cast<const StringPair*>(
        _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(item))));
    StringNode* node = Allocate_140B2B790(tree);
    node->color = 0;
    node->nil = 0;
    try
    {
        CopyPair(&node->item, source);
    }
    catch (...)
    {
        Release_140B2A490(nullptr, node);
        throw;
    }
    return node;
}
