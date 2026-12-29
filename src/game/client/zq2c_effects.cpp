#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ModelEffect
{
    int count;
    byte reserved[0x24];
    struct Entries
    {
        void* memory;
        int64_t growSize;
        int64_t capacity;
        int count;
    } entries[5];
    uint64_t handle;
};
static_assert(sizeof(ModelEffect) == 0xd0, "");
struct RegistryEntry
{
    const char* name;
    ModelEffect* effect;
};
struct Node
{
    int left, right, parent, color;
    RegistryEntry entry;
};
struct Registry
{
    bool (*less)(const RegistryEntry*, const RegistryEntry*);
    Node* nodes;
    byte pad10[0x10];
    int root;
    int count;
};
struct RegistryOwner
{
    byte reserved[8];
    Registry effects;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        ModelEffect* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" RegistryOwner* g_EffectRegistry_14D415130;
extern "C" const char* CopyName_1401B3310(const char*);
extern "C" Node* GetNode_140711EC0(Registry*, int);
extern "C" int AllocateNode_1402262F0(Registry*);
extern "C" void Rebalance_1407130D0(Registry*, int);
}

// @decomp va=0x1406eb2b0 symbol=RegisterModelEffect_1406EB2B0 status=cleaned name=RegisterModelEffect subsys=client_entities
extern "C" int RegisterModelEffect_1406EB2B0(const char* name)
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* effect = allocator->methods->Allocate(allocator, sizeof(ModelEffect));
    if (effect) {
        volatile auto* entries = effect->entries;
        entries[0].memory = nullptr;
        entries[0].growSize = 0;
        entries[0].capacity = 0;
        entries[0].count = 0;
        entries[1].memory = nullptr;
        entries[1].growSize = 0;
        entries[1].capacity = 0;
        entries[1].count = 0;
        entries[2].memory = nullptr;
        entries[2].growSize = 0;
        entries[2].capacity = 0;
        entries[2].count = 0;
        entries[3].memory = nullptr;
        entries[3].growSize = 0;
        entries[3].capacity = 0;
        entries[3].count = 0;
        entries[4].memory = nullptr;
        entries[4].growSize = 0;
        entries[4].capacity = 0;
        entries[4].count = 0;
    } else {
        effect = nullptr;
    }
    auto* registry = &g_EffectRegistry_14D415130->effects;
    effect->count = 0;
    effect->handle = ~uint64_t(0);
    const auto* copiedName = CopyName_1401B3310(name);
    int cursor = registry->root;
    int previous = -1;
    RegistryEntry entry;
    entry.effect = effect;
    bool wentLeft = false;
    entry.name = copiedName;
    if (cursor != -1) {
        do {
            previous = cursor;
            const bool left = registry->less(const_cast<const RegistryEntry*>(&entry), &registry->nodes[cursor].entry);
            const auto* node = GetNode_140711EC0(registry, cursor);
            if (left) {
                cursor = node->left;
                wentLeft = true;
            } else {
                cursor = node->right;
                wentLeft = false;
            }
        } while (cursor != -1);
    }

    const int index = AllocateNode_1402262F0(registry);
    const size_t offset = static_cast<int64_t>(index) * sizeof(Node);
    auto* nodes = registry->nodes;
    auto& node = *reinterpret_cast<Node*>(offset + reinterpret_cast<uintptr_t>(nodes));
    node.parent = previous;
    node.left = node.right = -1;
    node.color = 0;
    if (previous != -1) {
        Node& parent = *reinterpret_cast<Node*>((sizeof(Node)*static_cast<int64_t>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(previous)))) + reinterpret_cast<uintptr_t>(registry->nodes));
        if (wentLeft)
            parent.left = index;
        else
            parent.right = index;
    } else {
        registry->root = index;
    }
    Rebalance_1407130D0(registry, index);
    nodes = registry->nodes;
    _ReadWriteBarrier();
    auto& stored = *reinterpret_cast<RegistryEntry*>((reinterpret_cast<uintptr_t>(nodes) + offsetof(Node, entry)) + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
    const auto* savedName = entry.name;
    ++registry->count;
    stored.name = savedName;
    stored.effect = entry.effect;
    return index;
}
