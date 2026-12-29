// Source Engine networksystem: InitSpatialTrees implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Node
{
    float mins[4], maxs[4];
    u64 data;
    int id;
    u16 flags;
    u16 links[4];
    u16 parent;
    u64 reserved;
};
struct Tree
{
    byte reserved[0x20];
    Node* nodes;
    byte pad[0x30];
    void (*insert)();
    void (*remove)();
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
extern "C" ConVar* g_ClientSize_1418409F8;
extern "C" ConVar* g_ServerSize_141840958;
extern "C" Tree g_ClientTree_14C01BAA0;
extern "C" Tree g_ServerTree_14C01BB10;
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void ClientInsert_1407EE4E0();
extern "C" void ClientRemove_1407EEDA0();
extern "C" void ServerInsert_140B71980();
extern "C" void ServerRemove_140B71E50();

static FORCEINLINE void Init(Tree* tree, int count)
{
    Resize_1402EE270(tree, count * 2, false);
    AllocateSlot_1404363F0(tree);
    Node* root = tree->nodes;
    const __m128i maxs = _mm_castps_si128(_mm_set1_ps(-3.402823466e38f));
    _mm_storeu_ps(root->mins, _mm_set1_ps(3.402823466e38f));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(root->maxs), maxs);
    _ReadWriteBarrier();
    root->mins[3] = 0;
    root->maxs[3] = 0;
    root->data = 0;
    *reinterpret_cast<u64*>(root->links) = 0;
    root->id = 0;
    root->flags = 0;
    root->parent = 0xffff;
    root->reserved = 0;
}
}

// @decomp va=0x1402ee4a0 symbol=InitSpatialTrees_1402EE4A0 status=cleaned name=InitSpatialTrees subsys=network
extern "C" DECOMP_NOINLINE void InitSpatialTrees_1402EE4A0()
{
    Init(&g_ClientTree_14C01BAA0, g_ClientSize_1418409F8->value);
    g_ClientTree_14C01BAA0.insert = ClientInsert_1407EE4E0;
    g_ClientTree_14C01BAA0.remove = ClientRemove_1407EEDA0;
    Init(&g_ServerTree_14C01BB10, g_ServerSize_141840958->value);
    g_ServerTree_14C01BB10.insert = ServerInsert_140B71980;
    g_ServerTree_14C01BB10.remove = ServerRemove_140B71E50;
}
