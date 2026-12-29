#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct MessageMap
{
    void* data;
    s64 capacity, grow;
    int count;
    int unused;
    bool processed;
    MessageMap* base;
    const char* (*className)();
};
struct Pool
{
    unsigned size;
    int block, growth, count, peak;
    u16 alignment, blobs;
    u64 reserved;
    MessageMap* head;
};
struct Pair { const char* name; MessageMap* map; };
struct Node { int left, right, parent, color; Pair value; };
struct Registry
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    s64 capacity, grow;
    int root, count;
    byte spare[16];
    Pool pool;
};
extern "C" MessageMap* Lookup_1404D40B0(Registry*, const char*);
extern "C" void Expand_1404795B0(Pool*);
extern "C" const char* Duplicate_1401B3310(const char*);
extern "C" Node* Get_1404D5370(Registry*, int);
extern "C" int Allocate_1402262F0(Registry*);
extern "C" void Balance_1404D56B0(Registry*, int);

static FORCEINLINE const int& Max(const int& x, const int& y)
{
    return x <= y ? y : x;
}
static FORCEINLINE MessageMap* Allocate(Pool* pool)
{
    if (pool->size < sizeof(MessageMap))
        return nullptr;
    if (!pool->head)
    {
        if (!pool->growth && pool->blobs > 0)
            return nullptr;
        Expand_1404795B0(pool);
        if (!pool->head)
            return nullptr;
    }
    auto entry = pool->head;
    ++pool->count;
    int peak = pool->peak;
    pool->peak = Max(peak, pool->count);
    pool->head = static_cast<MessageMap*>(entry->data);
    return entry;
}
}

// @decomp va=0x1404D4190 symbol=MessageMap_Find_1404D4190 status=cleaned name=vgui::MessageMaps::FindOrCreate subsys=vgui_and_input
extern "C" MessageMap* MessageMap_Find_1404D4190(Registry* store, const char* name)
{
    auto result = Lookup_1404D40B0(store, name);
    if (result)
        return result;
    result = Allocate(&store->pool);
    result->data = nullptr;
    _WriteBarrier();
    result->capacity = 0;
    result->grow = 0;
    result->count = 0;
    result->base = nullptr;
    result->className = nullptr;
    result->processed = false;
    for (auto p = name + 1; *p; ++p)
    {
        _ReadBarrier();
        if (p[-1] == ':' && *p == ':')
            name = p + 1;
    }

    Pair pair = {Duplicate_1401B3310(name), result};
    int parent = -1;
    bool left = false;
    int index = store->root;
    while (index != -1)
    {
        parent = index;
        bool before = store->less(pair, store->nodes[index].value);
        auto node = Get_1404D5370(store, index);
        if (before)
        {
            index = node->left;
            left = true;
        }
        else
        {
            index = node->right;
            left = false;
        }
    }
    int id = Allocate_1402262F0(store);
    auto& node = store->nodes[id];
    node.parent = parent;
    node.left = node.right = -1;
    node.color = 0;
    if (parent != -1)
    {
        Node& branch = store->nodes[parent];
        if (left)
            branch.left = id;
        else
            branch.right = id;
    }
    else
        store->root = id;
    Balance_1404D56B0(store, id);
    ++store->count;
    Pair& dst = store->nodes[id].value;
    dst.name = pair.name;
    dst.map = pair.map;
    return result;
}
