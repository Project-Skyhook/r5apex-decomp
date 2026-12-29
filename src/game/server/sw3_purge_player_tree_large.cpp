// Server purge player tree.
#include "tier0/platform.h"

namespace
{
struct Links
{
    u16 left, right, parent, color;
};
struct Node
{
    Links links;
    size_t key;
    void* value;
};
struct Tree
{
    void* compare;
    Node* nodes;
    size_t capacity, growSize;
    u16 root;
};
constexpr u16 Invalid = 0xffff;
extern "C" Tree g_Tree_1427BCB20;
extern "C" Links* Links_140E7DD00(Tree*, u16);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void ClearTree_140E5BA90();

static FORCEINLINE u16 Left(u16 i) { return Links_140E7DD00(&g_Tree_1427BCB20, i)->left; }
static FORCEINLINE u16 Right(u16 i) { return Links_140E7DD00(&g_Tree_1427BCB20, i)->right; }
static FORCEINLINE u16 Parent(u16 i) { return Links_140E7DD00(&g_Tree_1427BCB20, i)->parent; }

static FORCEINLINE u16 First(u16 i)
{
    while (Left(i) != Invalid)
        i = Left(i);
    return i;
}

static FORCEINLINE u16 Next(u16 i)
{
    if (Right(i) != Invalid)
        return First(Right(i));
    u16 parent = Parent(i);
    while (Right(Parent(i)) == i)
    {
        i = parent;
        if (i == Invalid)
            break;
        parent = Parent(i);
    }
    return parent;
}
}

// @decomp va=0x140d8ef70 symbol=PurgePlayerTree_140D8EF70 status=cleaned name=PurgePlayerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgePlayerTree_140D8EF70()
{
    for (int i = First(g_Tree_1427BCB20.root); i != Invalid; i = Next(i))
        Delete_14117FCF0(g_Tree_1427BCB20.nodes[static_cast<u16>(i)].value, 0x6ae8);
    ClearTree_140E5BA90();
}
