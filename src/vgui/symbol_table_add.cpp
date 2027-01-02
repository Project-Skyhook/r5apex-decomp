#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "tier0/memalloc.h"
#include <cstddef>
#include <cassert>
#include <string.h>
#include "tier0/platform.h"

namespace {
static FORCEINLINE IMemAlloc* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}
struct Pool {
    s64 capacity, used;
    char storage[8];
};
struct Key {
    u16 pool, offset;
};
struct Node {
    u16 left, right, parent, tag;
    Key key;
};
struct Table {
    void* compare;
    Node* nodes;
    s64 limit, step;
    u16 root, size;
    byte pad[0xc];
    bool insensitive;
    byte space[0xf];
    Pool** data;
    s64 capacity;
    s64 grow;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 4;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Pool**& storage = data;
        if (storage)
            data = static_cast<Pool**>(Memory()->ReallocImpl(storage, capacity * sizeof(Pool*)));
        else
        {
            size_t bytes = nNew * sizeof(Pool*);
            data = static_cast<Pool**>(Memory()->AllocImpl(bytes));
        }
    }
};
extern "C" u16* Find_140480190(Table*, u16*, const char*);
extern "C" u32 HashCaseless_140472550(const char*);
extern "C" u16 HashString_140472500(const char*);
extern "C" bool Less_14047FF00(Table*, const Key*, const Key*);
extern "C" Node* Links_140481FC0(Table*, u16);
extern "C" u16 Allocate_140481DE0(Table*);
extern "C" void Rebalance_140482550(Table*, u16);
}

// @decomp va=0x140480280 symbol=Table_Add_140480280 status=cleaned name=vgui::SymbolTable::AddString subsys=vgui_and_input
extern "C" u16* Table_Add_140480280(Table* self, u16* result, const char* text)
{
    if (!text)
    {
        *result = 0xffff;
        return result;
    }
    // The lookup result and the insertion key have disjoint lifetimes.
    Key key;
    u16& symbol = key.pool;
    Find_140480190(self, &symbol, text);
    if (symbol != 0xffff)
    {
        *result = symbol;
        return result;
    }
    size_t length = strlen(text) + 1;
    s64 needed = (length + 3) & ~size_t(1);
    int poolIndex = -1;
    const int poolCount = self->count;
    for (int i = 0; s64(i) < poolCount; ++i)
    {
        auto pool = self->data[i];
        if (pool->capacity - pool->used >= needed)
        {
            poolIndex = int(i);
            break;
        }
    }
    if (poolIndex == -1)
    {
        size_t bytes = 2048;
        if (needed + sizeof(Pool) > bytes)
            bytes = needed + sizeof(Pool);
        auto pool = static_cast<Pool*>(Memory()->AllocImpl(bytes));
        pool->capacity = bytes - sizeof(Pool);
        pool->used = 0;
        poolIndex = self->count;
        s64 count = poolIndex + 1;
        if (count - self->capacity > 0)
            self->EnsureCapacity(count);
        assert(self->data && poolIndex < self->capacity);
        ++self->count;
        self->data[poolIndex] = pool;
    }
    auto hash = self->insensitive ? HashCaseless_140472550(text) : HashString_140472500(text);
    auto pool = self->data[poolIndex];
    assert(pool && pool->used + needed <= pool->capacity);
    u16 offset = u16(pool->used);
    char* destination = reinterpret_cast<char*>(pool->used + reinterpret_cast<uintptr_t>(pool) + offsetof(Pool, storage));
    *reinterpret_cast<u16*>(destination) = u16(hash);
    memmove(destination + 2, text, length);
    pool->used += needed;
    key.pool = u16(poolIndex);
    key.offset = offset;
    u16 parent = 0xffff;
    bool left = false;
    for (u16 current = self->root; current != 0xffff;)
    {
        parent = current;
        left = Less_14047FF00(self, &key, &self->nodes[current].key);
        auto node = Links_140481FC0(self, current);
        current = left ? node->left : node->right;
    }
    u16 index = Allocate_140481DE0(self);
    auto& node = self->nodes[index];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.tag = 0;
    if (parent != 0xffff)
    {
        if (left)
            self->nodes[parent].left = index;
        else
            self->nodes[parent].right = index;
    }
    else
        self->root = index;
    Rebalance_140482550(self, index);
    ++self->size;
    PointerOps::ThroughSimd(self->nodes)[index].key = key;
    result = PointerOps::ThroughSimd(result);
    *result = index;
    return result;
}
