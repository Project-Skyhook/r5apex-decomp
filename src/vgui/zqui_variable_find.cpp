#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct VariableMap
{
    void* data;
    s64 capacity, grow;
    int count;
    int unused;
    bool processed;
    VariableMap* base;
    struct Vector { void* data; s64 capacity, grow; int count; } entries[2];
    const char* (*className)();
};
struct Pool
{
    unsigned size;
    int block, growth, count, peak;
    u16 alignment, blobs;
    u64 reserved;
    VariableMap* head;
};
struct Pair { const char* name; VariableMap* map; };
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
extern "C" VariableMap* Lookup_1404D4400(Registry*, const char*);
extern "C" void Expand_1404795B0(Pool*);
extern "C" const char* Duplicate_1401B3310(const char*);
extern "C" Node* Get_1404D5400(Registry*, int);
extern "C" int Allocate_1402262F0(Registry*);
extern "C" void Balance_1404D58D0(Registry*, int);

static FORCEINLINE const int& Max(const int& x, const int& y)
{
    return x <= y ? y : x;
}
static FORCEINLINE VariableMap* Allocate(Pool* pool)
{
    if (pool->size < sizeof(VariableMap))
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
    pool->head = static_cast<VariableMap*>(entry->data);
    return entry;
}

static FORCEINLINE int Compare(const char* text, const char* prefix, size_t count)
{
    do
    {
        int a = *text;
        text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)text + 1)));
        int b = *prefix++;
        --count;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z')
                a -= 32;
            if (b >= 'a' && b <= 'z')
                b -= 32;
            if (a != b)
                return a < b ? -1 : 1;
        }
        if (!a)
            break;
    } while (count);
    return 0;
}
}

// @decomp va=0x1404D4540 symbol=VariableMap_Find_1404D4540 status=cleaned name=vgui::VariableMaps::FindOrCreate subsys=vgui_and_input
extern "C" VariableMap* VariableMap_Find_1404D4540(Registry* store, const char* name)
{
    auto result = Lookup_1404D4400(store, name);
    if (result)
        return result;
    result = Allocate(&store->pool);
    result->data = nullptr;

    result->capacity = 0;
    result->grow = 0;
    result->count = 0;
    result->entries[0].data = nullptr;
    result->entries[0].capacity = 0;
    result->entries[0].grow = 0;
    result->entries[0].count = 0;
    result->entries[1].data = nullptr;
    result->entries[1].capacity = 0;
    result->entries[1].grow = 0;
    result->entries[1].count = 0;
    result->base = nullptr;
    result->className = nullptr;
    result->processed = false;
    if (!Compare(name, "vgui::", 6))
        name += 6;

    Pair pair = {Duplicate_1401B3310(name), result};
    int parent = -1;
    bool left = false;
    int index = store->root;
    while (index != -1)
    {
        parent = index;
        bool before = store->less(pair, store->nodes[index].value);
        auto node = Get_1404D5400(store, index);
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
    Balance_1404D58D0(store, id);
    ++store->count;
    Pair& dst = store->nodes[id].value;
    dst.name = pair.name;
    dst.map = pair.map;
    return result;
}
