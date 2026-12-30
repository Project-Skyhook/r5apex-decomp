// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <cstring>
#include <algorithm>

// --- Merged from zqec_tree.cpp ---
namespace src_m0 {
// Engine core: unlinks a node from an engine tree.

struct TreeNode
{
    byte data[20];
    u16 parent, firstChild, previous, next;
};

struct NodeTree
{
    TreeNode *nodes;
    byte pad[16];
    u16 root;
};

// @decomp va=0x1401c7c70 symbol=UnlinkNode_1401C7C70 status=cleaned name=UnlinkNode subsys=engine_core
extern "C" NOINLINE void UnlinkNode_1401C7C70(NodeTree *tree, u16 index)
{
    const u16 invalid = 0xffff;
    TreeNode &node = tree->nodes[index];
    if (node.previous != invalid)
        tree->nodes[node.previous].next = node.next;
    else if (node.parent != invalid)
        tree->nodes[node.parent].firstChild = node.next;
    else if (tree->root == index)
        tree->root = node.next;
    if (node.next != invalid)
        tree->nodes[node.next].previous = node.previous;
    node.previous = invalid;
    node.next = invalid;
    node.parent = invalid;
}
} // namespace src_m0

// --- Merged from zqec_tree17.cpp ---
namespace src_m1 {
// Allocate a node in the engine index tree.

namespace
{
using Index = unsigned short;
struct Node
{
    Index left, right, parent, tag;
    int value[6];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xffff)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                capacity = (_mm_cvtsi128_si64(_mm_cvtsi64_si128(requested)) + capacity) / 2;
            }
        }
    }

    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = list.capacity;
        if (!allocator)
        {
            allocator = GetAllocator_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Node);
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140225440 symbol=NewTreeNode_140225440 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" Index NewTreeNode_140225440(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m1

// --- Merged from zqec_tree17b.cpp ---
namespace src_m2 {
// Engine core: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    long long value[4];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                capacity = (_mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity)) + requested) / 2;
            }
        }
    }

    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        list.capacity = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x14026b290 symbol=NewTreeNode_14026B290 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" Index NewTreeNode_14026B290(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    long long pos = _mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)index)) * 3;
    long long* nodes = reinterpret_cast<long long*>(tree->memory);
    nodes[pos * 2 + 2] = 0;
    nodes[pos * 2 + 3] = 0;
    nodes[pos * 2 + 4] = 0;
    nodes[pos * 2 + 5] = 0;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m2

// --- Merged from zqec_tree21.cpp ---
namespace src_m3 {
// Engine core: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int value[2];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        list.capacity = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x1401f88a0 symbol=NewTreeNode_1401F88A0 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" Index NewTreeNode_1401F88A0(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m3

// --- Merged from zqec_tree21b.cpp ---
namespace src_m4 {
// Engine core: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int value[4];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    Node* resized;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        resized = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        resized = allocator->Allocate(size);
    }
    list.memory = resized;
}

// @decomp va=0x1402262f0 symbol=NewTreeNode_1402262F0 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" Index NewTreeNode_1402262F0(Tree* __restrict tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        Index next = tree->memory[index].right;
        tree->firstFree = next;
    }
    tree->elements = *(Node* volatile*)&tree->memory;
    return index;
}
} // namespace src_m4

// --- Merged from zqec_tree7.cpp ---
namespace src_m5 {
// Engine core: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int value[6];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        list.capacity = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x1402a0cc0 symbol=NewTreeNode_1402A0CC0 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" Index NewTreeNode_1402A0CC0(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m5

// --- Merged from zqec_ubit18.cpp ---
namespace src_m6 {
// Engine networking: decodes a variable-length unsigned integer (UBitVar) from a bitstream.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};


// @decomp va=0x140214240 symbol=ReadUBitVar_140214240 status=cleaned name=ReadUBitVar subsys=engine_core
extern "C" u32 ReadUBitVar_140214240(MessageReader* reader)
{
    u32 value = reader->Read(6);
    switch (value & 0x30)
    {
        case 0x10: value = (value & 15) | (reader->Read(4) << 4); break;
        case 0x20: value = (value & 15) | (reader->Read(8) << 4); break;
        case 0x30: value = (value & 15) | (reader->Read(28) << 4); break;
    }
    return value;
}
} // namespace src_m6

// --- Merged from zqec_unpack49.cpp ---
namespace src_m7 {
namespace
{
struct Vertex { unsigned x,y,z,normal; };
extern "C" const __m128 g_mask_1672151E0;
extern "C" const __m128i g_bias_16073ADB0;

extern "C" const __m128 g_hi_141312BB0;
extern "C" const __m128 g_lo_141312B40;
extern "C" const __m128 g_scale_1413009E0;

static FORCEINLINE unsigned DecodeNormal(unsigned packed)
{
    unsigned i = (packed >> 29) & 3;
    unsigned u = (packed >> 19) & 511;
    unsigned w = (packed >> 10) & 511;
    unsigned j = (0x124u >> (2*i+2)) & 3;
    unsigned k = (0x124u >> (2*i+4)) & 3;
    float a = packed & 0x10000000 ? -255.f : 255.f;
    float b = float(u) - 256.f;
    float c = float(w) - 256.f;
    float inv = _mm_cvtss_f32(_mm_rsqrt_ps(_mm_set1_ps(b*b + 65025.f + c*c)));
    float v[4];
    v[i] = inv*a;
    v[j] = inv*b;
    v[k] = inv*c;
    __m128 n = _mm_andnot_ps(g_mask_1672151E0, _mm_loadu_ps(v));
    __m128 hi = g_hi_141312BB0;
    __m128 lo = g_lo_141312B40;
    n = _mm_min_ps(_mm_max_ps(n, lo), hi);
    __m128i bias = g_bias_16073ADB0;
    n = _mm_mul_ps(n, g_scale_1413009E0);
    __m128i q = _mm_add_epi32(_mm_cvtps_epi32(n), bias);
    unsigned z = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0xfa)) & 1023;
    unsigned y = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0x55)) & 1023;
    unsigned x = _mm_cvtsi128_si32(q) & 1023;
    return (((z << 10) | y) << 10) | x;
}
}

// @decomp va=0x140455c30 symbol=Unpack_140455C30 status=cleaned name=sub_140455c30 subsys=engine_core
extern "C" void Unpack_140455C30(Vertex* __restrict dst, size_t count, size_t stride, const byte* positions, const byte* normals)
{
    for (size_t i = 0; i < count; ++i, ++dst, positions += stride, normals += stride)
    {
        const unsigned* p = (const unsigned*)positions;
        dst->x = p[0];
        dst->y = p[1];
        dst->z = p[2];
        dst->normal = DecodeNormal(*(const unsigned*)normals);
    }
}
} // namespace src_m7

// --- Merged from zqec_update14.cpp ---
namespace src_m8 {
// Engine core: updates active datacenter search entries and dispatches callbacks.

namespace
{
struct Player
{
    u64 id;
    byte pad[0x1d0];
};
struct Search
{
    bool active;
    byte pad[7];
    float lastPing;
    bool ping;
    float started;
    int attempts;
    bool retry;
    byte pad2[7];
    int type;
    byte pad3[0x60 - 0x24];
    int count;
    byte pad4[0x170 - 0x64];
    Player players[127];
    byte pad5[0xecb0 - 0x170 - 127 * sizeof(Player)];
    bool submit;
    int status;
    byte payload[0x58];
    u32 handle;
    byte data[0xf838 - 0xed14];
    bool connecting;
};
static_assert(sizeof(Search) == 0xf840, "Search stride");
struct Methods
{
    void* callback;
    void (*retry)(Search*);
};
struct Setting
{
    byte pad[88];
    const char* text;
    byte pad2[8];
    float value;
};
#pragma pack(push, 1)
struct Client
{
    bool bot;
    byte pad[0x1e];
    int state;
    byte pad2[0x483ef - 0x23];
    u64 id;
    byte rest[0x4a4c0 - 0x483f7];
};
#pragma pack(pop)
extern "C" Search g_Searches_162C612E8[130];
extern "C" Methods g_Methods_141717440[];
extern "C" Client g_Clients_16073B591[];
extern "C" int g_Count_16073B1BC;
extern "C" Setting* g_PingDelay_14173DB98;
extern "C" Setting* g_RetryDelay_141739048;
extern "C" u32 g_Flags_141739D08;
extern "C" Setting* g_Address_141739D18;
extern "C" double Time_140466C00();
extern "C" void Submit_14032A5E0(u32*, const char*, byte*, byte*, void*, int, int);

}

// @decomp va=0x1402485f0 symbol=UpdateSearches_1402485F0 status=cleaned name=UpdateSearches subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateSearches_1402485F0()
{
    for (s64 i = 0, left = 130; left; --left, ++i)
    {
        Search& search = g_Searches_162C612E8[i];
        if (!search.active)
            continue;
        float now = float(Time_140466C00());
        if (now - g_PingDelay_14173DB98->value > search.lastPing)
        {
            search.lastPing = now;
            search.ping = true;
        }
        if (search.submit)
        {
            void* callback = g_Methods_141717440[search.type].callback;
            int index = int(&search - g_Searches_162C612E8);
            const char* address = (g_Flags_141739D08 & 0x1000) ? "FCVAR_NEVER_AS_STRING" :
                (g_Address_141739D18->text ? g_Address_141739D18->text : "");
            Submit_14032A5E0(&search.handle, address, search.data, search.payload, callback, index, -1);
            search.submit = false;
        }
        else if (search.retry && !search.connecting)
        {
            if (_mm_comigt_ss(_mm_set_ss(g_RetryDelay_141739048->value), _mm_set_ss(float(Time_140466C00()) - search.started)))
                continue;
            search.status = 0;
            for (int j = 0; j < search.count; ++j)
            {
                u64 id = search.players[j].id;
                if (!id)
                    continue;
                for (int k = 0; k < g_Count_16073B1BC; ++k)
                {
                    Client& client = g_Clients_16073B591[k];
                    if (client.state >= 2 && !client.bot && g_Clients_16073B591[k].id == id)
                        break;
                }
            }
            ++search.attempts;
            g_Methods_141717440[search.type].retry(&search);
        }
    }
}
} // namespace src_m8

// --- Merged from zqec_value41.cpp ---
namespace src_m9 {
namespace
{
struct Stream { const char* cursor; char* output; const char* start; };
struct Reader { byte pad[48]; int error; size_t offset; };
struct Value { u64 data; union { u64 bits; struct { u32 count; u16 high; u16 type; }; }; };
struct Stack { void* allocator; void* owner; Value* begin; Value* top; Value* end; };
struct Document { byte pad[32]; Stack stack; };
}
extern "C" void Grow_1401F33A0(Stack*);
extern "C" void ParseString_1401F20F0(Reader*, Stream*, Document*, bool);
extern "C" void ParseObject_1401F2390(Reader*, Stream*, Document*);
extern "C" void ParseArray_1401F2620(Reader*, Stream*, Document*);
extern "C" void ParseNumber_1401F2810(Reader*, Stream*, Document*);
extern "C" bool PushBool_1401F31A0(Document*, bool);

static FORCEINLINE bool Consume(Stream* src, const char*& cur, char c)
{
    if (*cur != c)
        return false;
    src->cursor = ++cur;
    return true;
}

static FORCEINLINE void Error(Reader* reader, int code, size_t offset)
{
    reader->error = code;
    _WriteBarrier();
    reader->offset = offset;
}

// @decomp va=0x1401f1ec0 symbol=ParseValue_1401F1EC0 status=cleaned name=sub_1401f1ec0 subsys=engine_core
extern "C" void ParseValue_1401F1EC0(Reader* reader, Stream* src, Document* doc)
{
    switch (*src->cursor)
    {
    case 'n':
    {
        const char* cur = ++src->cursor;
        if (Consume(src, cur, 'u') && Consume(src, cur, 'l') && Consume(src, cur, 'l'))
        {
            Stack& stack = doc->stack;
            if (stack.top + 1 > stack.end)
                Grow_1401F33A0(&stack);
            Value* value = stack.top++;
            memset(value, 0, sizeof(*value));
            value->type = 0;
        }
        else
            Error(reader, 3, cur - src->start);
        break;
    }
    case 't':
    {
        const char* cur = ++src->cursor;
        if (Consume(src, cur, 'r') && Consume(src, cur, 'u') && Consume(src, cur, 'e'))
        {
            if (!PushBool_1401F31A0(doc, true))
                Error(reader, 16, src->cursor - src->start);
        }
        else
            Error(reader, 3, cur - src->start);
        break;
    }
    case 'f':
    {
        const char* cur = ++src->cursor;
        if (Consume(src, cur, 'a') && Consume(src, cur, 'l') && Consume(src, cur, 's') && Consume(src, cur, 'e'))
        {
            if (!PushBool_1401F31A0(doc, false))
                Error(reader, 16, src->cursor - src->start);
        }
        else
            Error(reader, 3, cur - src->start);
        break;
    }
    case '"': ParseString_1401F20F0(reader, src, doc, false); break;
    case '{': ParseObject_1401F2390(reader, src, doc); break;
    case '[': ParseArray_1401F2620(reader, src, doc); break;
    default: ParseNumber_1401F2810(reader, src, doc); break;
    }
}
} // namespace src_m9

// --- Merged from zqec_var61.cpp ---
namespace src_m10 {
namespace
{
struct Var
{
    struct Methods
    {
        void* pad[2];
        bool (*Has)(Var*, int);
        void* pad2[3];
        const char* (*Name)(Var*);
        const char* (*Help)(Var*);
    }* methods;
    byte data[0x40];
    Var* parent;
    byte pad[0x18];
    float number;
    int integer;
};
struct FileSystem
{
    struct Methods
    {
        void* pad[29];
        int (*Print)(FileSystem*, void*, const char*, ...);
    }* methods;
};
struct Flag
{
    int mask;
    const char* name;
    const char* abbreviation;
};
extern "C"
{
extern Flag g_Flags_141716E60[16];
extern FileSystem* g_Files_14171A598;
int Format_14047CBE0(char*, size_t, const char*, ...);
char* Cat_1411C1A80(char*, const char*, size_t);
}
template<size_t N> static FORCEINLINE void Append(char (&out)[N], const char* text)
{
    size_t size = strlen(out);
    size_t length = strlen(text);
    if (size + length >= N)
        length = N - 1 - size;
    if (length)
        Cat_1411C1A80(out, text, length)[N - 1] = 0;
}
}

// @decomp va=0x140212be0 symbol=PrintVar_140212BE0 status=cleaned name=sub_140212be0 subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintVar_140212BE0(Var* var, bool write, void** file)
{
    struct Buffers
    {
        char text[32], value[32], field[64], description[128], flags[128], list[1024];
    } storage;
    storage.flags[0] = 0;
    storage.list[0] = 0;
    const intptr_t names = reinterpret_cast<intptr_t>(&g_Flags_141716E60) + offsetof(Flag, name);
    for (intptr_t p = names; p < names + intptr_t(sizeof(g_Flags_141716E60)); p += sizeof(Flag))
    {
        if (var->methods->Has(var, *reinterpret_cast<const int*>(p - 8)))
        {
            Format_14047CBE0(storage.text, sizeof(storage.text), ", %s", *reinterpret_cast<const char* const*>(p + 8));
            Append(storage.flags, storage.text);
            Format_14047CBE0(storage.field, sizeof(storage.field), "\"%s\",", *reinterpret_cast<const char* const*>(p));
        }
        else
            Format_14047CBE0(storage.field, sizeof(storage.field), ",");
        Append(storage.list, storage.field);
    }
    int integer = var->parent->integer;
    float number = var->parent->number;
    if (integer == int(number))
        Format_14047CBE0(storage.value, sizeof(storage.value), "%-8i", integer);
    else
        Format_14047CBE0(storage.value, sizeof(storage.value), "%-8.3f", number);
    if (write)
    {
        const char* help = var->methods->Help(var);
        storage.description[0] = 0;
        char* dest = storage.description;
        while (*help && dest - storage.description < 127)
        {
            _ReadBarrier();
            unsigned char c = *help++;
            *dest++ = c == '"' ? '\'' : c;
        }
        *dest = 0;
        g_Files_14171A598->methods->Print(g_Files_14171A598, *file, "\"%s\",\"%s\",%s,\"%s\"\n", var->methods->Name(var), storage.value, storage.list, storage.description);
    }
}
} // namespace src_m10

// --- Merged from zqec_vectors.cpp ---
namespace src_m11 {
// Engine core: view data setter, vector validity check, and motion state reset.

struct Vec3
{
    float x, y, z;

    void operator=(const Vec3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

struct ViewData
{
    byte pad[8];
    Vec3 origin, forward, right, up;
    float nearPlane, farPlane;
    byte pad2[0x114];
    int index;
};

// @decomp va=0x140457a60 symbol=SetViewData_140457A60 status=cleaned name=SetViewData subsys=engine_core
extern "C" NOINLINE void SetViewData_140457A60(ViewData *view, int index,
    const Vec3 &origin, const Vec3 &forward, const Vec3 &right, const Vec3 &up,
    float nearPlane, float farPlane)
{
    view->origin = origin;
    view->forward = forward;
    view->right = right;
    view->up = up;
    view->nearPlane = nearPlane;
    view->farPlane = farPlane;
    view->index = index;
}

static FORCEINLINE bool IsFiniteComponent(float value)
{
    return (*reinterpret_cast<u32 *>(&value) & 0x7f800000) != 0x7f800000;
}

// @decomp va=0x1401f9060 symbol=VectorIsValid_1401F9060 status=cleaned name=VectorIsValid subsys=engine_core
extern "C" NOINLINE bool VectorIsValid_1401F9060(const Vec3 &v)
{
    return IsFiniteComponent(v.x) && IsFiniteComponent(v.y) && IsFiniteComponent(v.z);
}

struct Vec4
{
    float x, y, z, w;
};

struct MotionState
{
    byte pad[0x38];
    Vec3 position;
    Vec4 rotation;
    byte pad1[0x1c];
    int flags;
    byte pad2[0x18];
    int counter;
    byte pad3[4];
    Vec3 velocity;
    byte pad4[0xac];
    Vec3 savedPosition;
    Vec4 savedRotation;
    float deltas[7];
    byte pad5[0x1c];
    Vec3 savedVelocity;
    float time;
};

// @decomp va=0x1401ceb90 symbol=ResetMotionState_1401CEB90 status=cleaned name=ResetMotionState subsys=engine_core
extern "C" NOINLINE void ResetMotionState_1401CEB90(MotionState *state, float time)
{
    state->deltas[0] = 0;
    state->deltas[1] = 0;
    state->deltas[2] = 0;
    state->deltas[3] = 0;
    state->deltas[4] = 0;
    state->deltas[5] = 0;
    state->deltas[6] = 0;
    state->savedPosition = state->position;
    state->savedRotation = state->rotation;
    state->flags = 0;
    state->time = time;
    state->counter = 0;
    state->savedVelocity = state->velocity;
}
} // namespace src_m11

// --- Merged from zqec_videos58.cpp ---
namespace src_m12 {
namespace
{
struct Buffer
{
    byte* data;
    s64 capacity, grow, get, put;
    byte error, flags;
    int tab;
    s64 maximum, offset;
    void (*read)();
    bool (*write)(Buffer*, int);
    unsigned state : 2;
};
struct FS
{
    struct Methods
    {
        void* pad[10];
        bool (*Exists)(FS*, const char*, const char*);
        void* pad2[3];
        bool (*Read)(FS*, const char*, const char*, Buffer*, size_t, size_t, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* pad[5];
        void (*Free)(Memory*, void*);
    }* methods;
};
struct Cmd
{
    struct Methods
    {
        void* pad[4];
        const char* (*Check)(Cmd*, const char*, const char**);
        void (*Remove)(Cmd*, const char*);
    }* methods;
};
struct Caps { byte pad[20]; byte flags; };
struct Device
{
    struct Methods { void* pad[48]; Caps* (*Get)(Device*); }* methods;
};
extern "C"
{
extern Device* g_Device_14D40B378;
extern Cmd g_Command_141F07600;
extern bool g_Ready_167208B0D, g_Timer_1696CC5B9, g_Skip_14D40BAD6, g_Playing_14B37DEA1;
extern unsigned (*BeginPeriod_141296DE0)(unsigned);
extern void (*Sleep_1412968F8)(unsigned);
extern int (*ShowCursor_141296AD0)(int);
void Play_140299590(const char*);
extern Manager* g_Manager_14D40B390;
extern Memory* g_Memory_14D40B538;
void Read_1401F9930();
bool Write_14047F000(Buffer*, int);
Memory* Init_140462930();
s64 Next_14047E8C0(Buffer*, byte*, char*, s64);
}
static FORCEINLINE Cmd* Command()
{
    Cmd* cmd = &g_Command_141F07600;
    if (!g_Ready_167208B0D)
        cmd = nullptr;
    return cmd;
}
static FORCEINLINE bool Check(const char* option)
{
    Cmd* cmd = Command();
    return cmd->methods->Check(cmd, option, nullptr) != nullptr;
}
template <class T> static FORCEINLINE void Free(T*& data)
{
    if (data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, data);
    }
}
}

// @decomp va=0x140299ba0 symbol=Videos_140299BA0 status=cleaned name=sub_140299ba0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Videos_140299BA0()
{
    if (g_Skip_14D40BAD6)
        return;
    if (!(g_Device_14D40B378->methods->Get(g_Device_14D40B378)->flags & 1))
    {
        if (!g_Timer_1696CC5B9)
        {
            g_Timer_1696CC5B9 = true;
            BeginPeriod_141296DE0(1);
        }
        Sleep_1412968F8(1000);
    }
    bool end = Check("-endgamevid");
    bool recap = Check("-recapvid");
    if (!g_Manager_14D40B390->fs.methods->Exists(&g_Manager_14D40B390->fs, "media/HealthWarning.txt", nullptr)
        && !end && !recap && (Check("-dev") || Check("-allowdebug") || Check("-toconsole")))
        return;
    const char* path = "media/startupvids.txt";
    if (end)
    {
        Cmd* cmd = Command();
        cmd->methods->Remove(cmd, "+map");
        cmd = Command();
        cmd->methods->Remove(cmd, "+load");
        path = "media/EndGameVids.txt";
    }
    else if (recap)
        path = "media/RecapVids.txt";
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.error = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.offset = 0;
    buffer.maximum = 0;
    buffer.read = Read_1401F9930;
    buffer.write = Write_14047F000;
    buffer.state = 0;
    FS* fs = &g_Manager_14D40B390->fs;
    auto* methods = fs->methods;
    g_Playing_14B37DEA1 = true;
    if (methods->Read(fs, path, "GAME", &buffer, 0, 0, nullptr))
    {
        ShowCursor_141296AD0(0);
        byte breaks[256] = {};
        char name[260];
        while (int(Next_14047E8C0(&buffer, breaks, name, sizeof(name))) > 0)
            Play_140299590(name);
        ShowCursor_141296AD0(1);
    }
    if (buffer.grow >= 0)
        Free(buffer.data);
    g_Playing_14B37DEA1 = false;
}
} // namespace src_m12

// --- Merged from zqnt_avi_sound.cpp ---
namespace src_m13 {
// Engine AVI: appends movie audio streams and maps AVI error codes.
struct AviClip
{
    bool active;
    byte pad[15];
    void* file;
    u16 format, channels;
    u32 samplesPerSecond;
    u32 bytesPerSecond;
    u16 blockAlign;
    u16 bitsPerSample;
    u16 extraSize;
    byte reserved[0x38 - 0x2a];
    void *audio;
    byte pad2[20];
    int samples;
    byte pad3[80];
};

struct AviSystem
{
    byte pad[16];
    AviClip *clips;
};

extern "C" __declspec(dllimport) long AVIStreamWrite(void *, long, long, void *, long, unsigned long, long *, long *);

struct StreamInfo
{
    u32 type;
    byte reserved[16];
    u32 scale, rate;
    byte timing[16];
    u32 quality;
    u32 sampleSize;
    byte tail[88];
};
static_assert(sizeof(StreamInfo) == 0x8c, "Stream information layout");
extern "C" __declspec(dllimport) long AVIFileCreateStreamA(void*, void**, StreamInfo*);
extern "C" __declspec(dllimport) long AVIStreamSetFormat(void*, long, void*, long);

static FORCEINLINE void FormatError(long result)
{
    const char *message = "unknown avi result code";
    switch (result)
    {
    case long(0x80040154): message = "REGDB_E_CLASSNOTREG: file type not recognised"; break;
    case long(0x80044065): message = "AVIERR_UNSUPPORTED: compression is not supported for this type of data"; break;
    case long(0x80044066): message = "AVIERR_BADFORMAT: corrupt file or unrecognized format"; break;
    case long(0x80044067): message = "AVIERR_MEMORY: insufficient memory"; break;
    case long(0x8004406d): message = "AVIERR_FILEREAD: disk error while reading file"; break;
    case long(0x8004406f): message = "AVIERR_FILEOPEN: disk error while opening file"; break;
    case long(0x80044072): message = "AVIERR_READONLY: file is read-only"; break;
    case long(0x80044071): message = "AVIERR_NOCOMPRESSOR: a suitable compressor could not be found"; break;
    case long(0x80044068): message = "AVIERR_INTERNAL: internal error"; break;
    case long(0x80044069): message = "AVIERR_BADFLAGS"; break;
    case long(0x8004406a): message = "AVIERR_BADPARAM"; break;
    case long(0x8004406b): message = "AVIERR_BADSIZE"; break;
    case long(0x8004406c): message = "AVIERR_BADHANDLE"; break;
    case long(0x8004406e): message = "AVIERR_FILEWRITE: disk error while writing file"; break;
    case long(0x80044070): message = "AVIERR_COMPRESSOR"; break;
    case long(0x80044073): message = "AVIERR_READONLY"; break;
    case long(0x80044074): message = "AVIERR_BUFFERTOOSMALL"; break;
    case long(0x80044075): message = "AVIERR_CANTCOMPRESS"; break;
    case long(0x800440c6): message = "AVIERR_USERABORT"; break;
    case long(0x800440c7): message = "AVIERR_ERROR"; break;
    case long(0x0): message = "AVIERR_OK"; break;
    }
    char error[512];
    unsigned length = unsigned(strlen(message));
    if (length + 1 > sizeof(error))
        length = sizeof(error) - 1;
    strncpy(error, message, length);
    error[length] = 0;
}

// @decomp va=0x1402a9fb0 symbol=CAvi_CreateAudioStream_1402A9FB0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_CreateAudioStream_1402A9FB0(AviClip* clip)
{
    StreamInfo info = {};
    info.type = 0x73647561;
    info.scale = clip->blockAlign;
    info.rate = clip->samplesPerSecond * clip->blockAlign;
    info.quality = ~0u;
    info.sampleSize = clip->blockAlign;
    long result = AVIFileCreateStreamA(clip->file, &clip->audio, &info);
    if (result)
    {
        clip->active = false;
        FormatError(result);
        return;
    }
    result = AVIStreamSetFormat(clip->audio, 0, &clip->format, 18);
    if (result)
    {
        clip->active = false;
        FormatError(result);
    }
}

// @decomp va=0x1402abf80 symbol=CAvi_AppendMovieSound_1402ABF80 status=cleaned name=CAvi::AppendMovieSound subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_AppendMovieSound_1402ABF80(AviSystem *self, u16 index, void *data, size_t size)
{
    if (index == 0xffff)
        return;

    AviClip &clip = self->clips[index];
    if (!clip.active)
        return;

    int samples = size / 2;
    long result = AVIStreamWrite(clip.audio, clip.samples, samples, data, size, 0, nullptr, nullptr);
    if (result)
    {
        clip.active = false;
        FormatError(result);
    }
    else
        clip.samples += samples;
}
} // namespace src_m13

// --- Merged from zqnt_groupinit.cpp ---
namespace src_m14 {
namespace
{
struct GameInfo
{
    char game[260];
    bool directory, tools, editor, steam, reserved;
    char path[512];
};

struct Startup
{
    void* instance;
    char base[260];
    char game[260];
    char defaultGame[260];
    void* group;
};

struct Game
{
    struct Methods
    {
        void (*SetDirectory)(Game*, const char*, const char*);
        void* reserved[2];
        void (*Initialize)(Game*);
    } *methods;
};

struct FileSystem
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual bool IsSteam() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void AddSearchPath(const char*, const char*, int) = 0;
};

struct Interface
{
    virtual void SetDirectory(const char*, const char*);
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Initialize();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual bool Start(Startup*);
    virtual const char* Get(const char*, const char*);
};

extern "C"
{
    extern Interface* g_Console_14D40B300;
    extern Interface g_DefaultConsole_141F0EC60;
    extern int g_Connections_14D40B2D4;
    extern FileSystem* g_FileSystem_14D40B390;
    extern Interface* g_Materials_14D40B320;
    extern Interface g_CommandLine_141F07600;
    extern bool g_CommandLineReady_167208B0D;
    extern Game g_Game_141F06FB0;
    extern char g_BaseDir_167EDD7B0[];
    extern void* g_Instance_1428B3B90;
    extern Interface* g_Engine_14D40B2D8;
    void InitCvars_14046F2A0(int, int);
    void FileSystem_InitGameInfoFilename();
    void Error_140464C60(const char*, ...);
    int LocateGame_14044A150(GameInfo*, char*);
    int InitPaths_14044A440(FileSystem*);
    char* CopyText_1411BD6D0(char*, const char*, size_t);
    void InitGame_14044A8D0();
    char* NormalizeCase_1411C1878(char*);
}

FORCEINLINE const char* Option(const char* key)
{
    Interface* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    return cmd->Get(key, "R2");
}
}

// @decomp va=0x14044b3c0 symbol=SourceGroup_PreInit status=cleaned name=CSourceAppSystemGroup__PreInit subsys=engine_core
extern "C" DECOMP_NOINLINE bool SourceGroup_PreInit(void* group)
{
    if (!g_Console_14D40B300)
        g_Console_14D40B300 = &g_DefaultConsole_141F0EC60;
    ++g_Connections_14D40B2D4;
    InitCvars_14046F2A0(0, 0);
    if (!g_FileSystem_14D40B390 || !g_Materials_14D40B320)
        return false;

    // Startup requires an initialized command line and game paths shorter than 260 bytes.
    GameInfo info;
    info.game[0] = 0;
    info.directory = info.tools = false;
    info.steam = info.reserved = false;
    info.editor = false;
    info.steam = g_FileSystem_14D40B390->IsSteam();
    info.directory = true;
    info.game[0] = 0;
    if (const char* game = Option("-game"))
        strcpy(info.game, game);
    if (!info.game[0])
    {
        const char* dir = Option("-defaultgamedir");
        if (!dir)
            Error_140464C60("FileSystem_LoadFileSystemModule: no -defaultgamedir or -game specified.");
        strcpy(info.game, dir);
    }
    FileSystem_InitGameInfoFilename();
    if (LocateGame_14044A150(&info, info.path))
        return false;
    FileSystem* fs = g_FileSystem_14D40B390;
    if (InitPaths_14044A440(fs))
        return false;
    fs->AddSearchPath("platform", "PLATFORM", 1);
    auto* methods = g_Game_141F06FB0.methods;
    methods->SetDirectory(&g_Game_141F06FB0, g_BaseDir_167EDD7B0, Option("-game"));
    g_Game_141F06FB0.methods->Initialize(&g_Game_141F06FB0);
    InitGame_14044A8D0();

    Startup startup;
    startup.instance = g_Instance_1428B3B90;
    startup.base[0] = 0;
    CopyText_1411BD6D0(startup.base, g_BaseDir_167EDD7B0, 260);
    startup.base[259] = 0;
    startup.game[0] = 0;
    if (const char* game = Option("-game"))
    {
        CopyText_1411BD6D0(startup.game, game, 260);
        startup.game[259] = 0;
        NormalizeCase_1411C1878(startup.game);
    }
    startup.defaultGame[0] = 0;
    if (const char* dir = Option("-defaultgamedir"))
    {
        CopyText_1411BD6D0(startup.defaultGame, dir, 260);
        startup.defaultGame[259] = 0;
    }
    startup.group = group;
    return g_Engine_14D40B2D8->Start(&startup);
}
} // namespace src_m14

// --- Merged from zqnt_quantvertex.cpp ---
namespace src_m15 {
namespace
{
struct Weights { unsigned v[4]; };
struct SkinnedVertex { Weights weights; float position[3]; unsigned normal; };

extern "C" const __m128 g_mask_1672151E0;
extern "C" const __m128i g_bias_16073ADB0;
extern "C" const __m128 g_hi_141312BB0;
extern "C" const __m128 g_lo_141312B40;
extern "C" const __m128 g_scale_1413009E0;

static FORCEINLINE unsigned DecodeNormal(unsigned packed)
{
    unsigned i = (packed >> 29) & 3;
    unsigned u = (packed >> 19) & 511;
    unsigned w = (packed >> 10) & 511;
    unsigned j = (0x124u >> (2 * i + 2)) & 3;
    unsigned k = (0x124u >> (2 * i + 4)) & 3;
    float a = packed & 0x10000000 ? -255.f : 255.f;
    float b = float(u) - 256.f;
    float c = float(w) - 256.f;
    float inv = _mm_cvtss_f32(_mm_rsqrt_ps(_mm_set1_ps(b * b + 65025.f + c * c)));
    // The fourth lane is discarded when packing the three normal components.
    float v[4];
    v[i] = inv * a;
    v[j] = inv * b;
    v[k] = inv * c;
    __m128 n = _mm_andnot_ps(g_mask_1672151E0, _mm_loadu_ps(v));
    __m128 hi = g_hi_141312BB0;
    __m128 lo = g_lo_141312B40;
    n = _mm_min_ps(_mm_max_ps(n, lo), hi);
    __m128i bias = g_bias_16073ADB0;
    n = _mm_mul_ps(n, g_scale_1413009E0);
    __m128i q = _mm_add_epi32(_mm_cvtps_epi32(n), bias);
    unsigned z = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0xfa)) & 1023;
    unsigned y = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0x55)) & 1023;
    unsigned x = _mm_cvtsi128_si32(q) & 1023;
    return (((z << 10) | y) << 10) | x;
}
}

// @decomp va=0x140455e90 symbol=Unpack_140455E90 status=cleaned name=Unpack_140455E90 subsys=engine_core
extern "C" void Unpack_140455E90(SkinnedVertex* __restrict dst, size_t count, size_t stride,
                                    const byte* positions, const Weights* weights, const byte* normals)
{
    for (size_t i = 0; i < count; ++i, ++dst, positions += stride, normals += stride)
    {
        float* out = dst->position;
        // The packed position stores 21 bits for X and Y and 22 bits for Z.
        u64 p = *reinterpret_cast<const u64*>(positions);
        float rawX = _mm_cvtss_f32(_mm_set1_ps(float(unsigned(p & 0x1fffff))));
        float rawY = _mm_cvtss_f32(_mm_set1_ps(float(unsigned((p >> 21) & 0x1fffff))));
        float rawZ = _mm_cvtss_f32(_mm_set1_ps(float(unsigned(p >> 42))));
        unsigned packed = *reinterpret_cast<const unsigned*>(normals);
        float scaledX = rawX * 0.0009765625f;
        float scaledY = rawY * 0.0009765625f;
        float scaledZ = rawZ * 0.0009765625f;
        float x = scaledX - 1024.f;
        float y = scaledY - 1024.f;
        float z = scaledZ - 2048.f;
        out[0] = x;
        out[1] = y;
        out[2] = z;
        dst->normal = DecodeNormal(packed);
        dst->weights = *weights++;
    }
}
} // namespace src_m15

// --- Merged from zqsl_binding.cpp ---
namespace src_m16 {
namespace
{
struct Abilities
{
    struct Methods
    {
        void* reserved[25];
        int (*Find)(Abilities*, int, int, const char*, int);
    }* methods;
};
extern "C" Abilities* g_Abilities_14B37C3C0;
extern "C" bool IsBinding_140241810(int, const char*, int);
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareName(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs += 2;
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x140241900 symbol=FindBinding_140241900 status=cleaned name=FindBinding subsys=engine_core
extern "C" DECOMP_NOINLINE bool FindBinding_140241900(const char* command, int* button, int* slot,
    int context, int occurrence, int device)
{
    if (!command)
        return false;
    if (*command == '+')
        ++command;
    int found = 0;
    for (int i = 0; i < 309; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            if (IsBinding_140241810(i, command, j))
            {
                bool controller = unsigned(i - 115) <= 193;
                if (device < 0 || (device == 0 && !controller) || (device > 0 && controller))
                {
                    if (found == occurrence)
                    {
                        *button = i;
                        *slot = j;
                        return true;
                    }
                    ++found;
                }
            }
        }
    }
    if (g_Abilities_14B37C3C0)
    {
        int ability = -1;
        for (;;)
        {
            ability = g_Abilities_14B37C3C0->methods->Find(g_Abilities_14B37C3C0, ability + 1, context, command, 0);
            if (ability < 0)
                ability = g_Abilities_14B37C3C0->methods->Find(g_Abilities_14B37C3C0, ability + 1, context, command, 1);
            if (ability < 0)
                break;
            char name[32];
            Format_14047CBE0(name, sizeof(name), "ability %i", ability);
            if (FindBinding_140241900(name, button, slot, context, occurrence, device))
                return true;
        }
    }
    if (!CompareName((const byte*)command, (const byte*)"duck"))
        if (FindBinding_140241900("toggle_duck", button, slot, context, occurrence, device))
            return true;
    if (!CompareName((const byte*)command, (const byte*)"zoom"))
        if (FindBinding_140241900("toggle_zoom", button, slot, context, occurrence, device))
            return true;
    if (!CompareName((const byte*)command, (const byte*)"use") ||
        !CompareName((const byte*)command, (const byte*)"reload"))
        if (FindBinding_140241900("useAndReload", button, slot, context, occurrence, device))
            return true;
    if (!CompareName((const byte*)command, (const byte*)"weaponPickup") ||
        !CompareName((const byte*)command, (const byte*)"weaponCycle"))
        if (FindBinding_140241900("weaponPickupAndCycle", button, slot, context, occurrence, device))
            return true;
    return false;
}
} // namespace src_m16

// --- Merged from zqsl_gamedir.cpp ---
namespace src_m17 {
namespace
{
struct CommandLine
{
    struct Methods
    {
        void* reserved[9];
        const char* (*Value)(CommandLine*, const char*, const char*);
    }* methods;
};
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" char g_GameDir_16992B710[260];
extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int ComparePath(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
static FORCEINLINE bool StripLastDir(char* path, size_t capacity)
{
    if (!*path) return false;
    _ReadBarrier();
    if (!ComparePath((const byte*)"./", (const byte*)path) || !ComparePath((const byte*)".\\", (const byte*)path))
        return false;

    ptrdiff_t length = strlen(path);
    if (path[length - 1] == '\\' || path[length - 1] == '/')
        --length;
    bool drive = false;
    while (length > 0)
    {
        const char c = path[length - 1];
        if (c == '\\' || c == '/')
        {
            path[length] = 0;
            for (char* p = path; *p; ++p)
                if (*p == '/' || *p == '\\')
                    *p = '\\';
            return true;
        }
        if (c == ':')
            drive = true;
        --length;
    }
    if (drive)
    {
        *path = 0;
        return false;
    }
    if (length == 0)
        Format_14047CBE0(path, capacity, ".%c", '\\');
    return true;
}
}

// @decomp va=0x140210c60 symbol=GetGameDirectory_140210C60 status=cleaned name=GetGameDirectory subsys=engine_core
extern "C" DECOMP_NOINLINE const char* GetGameDirectory_140210C60()
{
    char* path = g_GameDir_16992B710;
    if (strlen(path) == 0)
    {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        auto value = cmd->methods->Value;
        const char* fallback = value(cmd, "-defaultgamedir", "hl2");
        const char* game = value(cmd, "-game", fallback);
        strncpy(path, game, 260);
        path[259] = 0;
        if (FindChar_14119E744(path, '/') || FindChar_14119E744(path, '\\'))
        {
            StripLastDir(path, 260);
            int start = int(strlen(path));
            ptrdiff_t count = 260 - ptrdiff_t(start);
            strncpy(path, game + start, count);
            if (count > 0)
                path[count - 1] = 0;
        }
    }
    return path;
}
} // namespace src_m17

// --- Merged from zqsl_insertname.cpp ---
namespace src_m18 {
namespace StringOrder
{
struct Record
{
    const char* name;
    byte data[24];
};

static FORCEINLINE int CompareInline(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        int x = *a++, y = *b++;
        if (x != y)
        {
            if (x >= 'a' && x <= 'z') x -= 32;
            if (y >= 'a' && y <= 'z') y -= 32;
            if (x != y)
                return x < y ? -1 : 1;
        }
        if (!x)
            return 0;
    }
    return 0;
}

extern "C" int Compare_14047C3D0(const char*, const char*, size_t);

template<bool Inline>
static FORCEINLINE bool Less(const Record& a, const Record& b)
{
    size_t left = strlen(a.name);
    size_t right = strlen(b.name);
    if (left != right)
        return left < right;
    return (unsigned)(Inline ? CompareInline(a.name, b.name, left) : Compare_14047C3D0(a.name, b.name, left)) >> 31;
}
}
using namespace StringOrder;

// @decomp va=0x14026e1b0 symbol=InsertionSort_14026E1B0 status=cleaned name=StringOrder::InsertionSort subsys=engine_core
extern "C" DECOMP_NOINLINE void InsertionSort_14026E1B0(Record* first, Record* last)
{
    if (first == last)
        return;
    for (Record* next = first + 1; next != last; ++next)
    {
        Record* hole = next;
        Record value = *hole;
        if (Less<false>(value, *first))
        {
            std::_Move_backward_unchecked(first, next, next + 1);
            *first = value;
        }
        else
        {
            for (Record* prev = hole; Less<true>(value, *--prev); hole = prev)
                *hole = *prev;
            *hole = value;
        }
    }
}
} // namespace src_m18

// --- Merged from zqsp_gamewindow.cpp ---
namespace src_m19 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Config { int width, height; };
struct Buffer { void* pad; byte* data; u32 offset; };
using ShowFn = int (*)(void*, int);
struct ShowCommand { ShowFn fn; int* result; void* window; int value; };
struct Allocator { void* (*alloc)(Allocator*, size_t, size_t); };
struct Pool
{
    void* (*alloc)(Pool*);
    void (*free)(Pool*, void*);
    u32 count, stride, shift, used;
    size_t alignment;
    void* memory;
    Allocator* allocator;
};
struct alignas(16) Asset
{
    u32 type, version;
    const char* name;
    __m128i reserved;
    u64 flags;
    Pool* pool;
    u32 size, stride, alignment, mode;
};
extern "C"
{
void* Create_140298C40(Config*);
void Warning_140464C60(const char*, ...);
void Setup_140299F00(void*);
void Setup_1402993B0();
extern int Width_141741E80, Height_141741E84;
extern void* Window_141741E60;
extern ShowFn ShowWindow_141296C38;
extern Buffer* (*Reserve_14C1DF318)(void (*)(), int, int);
extern void (*Commit_14C1DF328)(int);
extern void (*Submit_14C1DF330)();
void Playback_1402A0940();
extern Object* Materials_14D40B378;
extern Allocator Memory_14171C180;
extern Pool TablePool_16705B868, LcdPool_1666EDE48;
extern Asset Table_16723FCF0, Lcd_16723FBF0;
extern byte TableState_167ED8477, LcdState_167ED8473;
void* Alloc_14043BF30(Pool*);
void Free_14043C0F0(Pool*, void*);
void Complete_140297D30();
}
static FORCEINLINE void Register(Pool& pool, Asset& asset, byte& state, const char* name,
    u32 type, u32 count, u32 size, u32 alignment)
{
    pool.alloc = Alloc_14043BF30;
    pool.free = Free_14043C0F0;
    pool.count = count;
    pool.stride = size;
    unsigned long shift;
    pool.shift = _BitScanReverse(&shift, alignment) ? shift : -1;
    pool.used = 0;
    pool.alignment = 8;
    pool.memory = Memory_14171C180.alloc(&Memory_14171C180, 64, 8);
    pool.allocator = &Memory_14171C180;

    asset.type = type;
    asset.version = type == 0x6c627464 ? 1 : 0;
    asset.name = name;
    // Keep each clear local to its registration across allocator calls.
    asset.reserved = type == 0x6c627464 ? _mm_setzero_si128() : _mm_set1_epi32(0);
    asset.flags = 0;
    asset.pool = &pool;
    asset.size = size;
    asset.stride = size;
    asset.alignment = alignment;
    asset.mode = 2;
    state = 0;
}
}

// @decomp va=0x140299100 symbol=GameWindow_140299100 status=cleaned name=GameWindow subsys=engine_core
extern "C" DECOMP_NOINLINE bool GameWindow_140299100(Config* config)
{
    auto* window = Create_140298C40(config);
    if (!window)
    {
        Warning_140464C60("Fatal Error:  Unable to create game window!");
        return false;
    }
    Setup_140299F00(window);
    Setup_1402993B0();
    int h = config->height, w = config->width;
    Width_141741E80 = w;
    Height_141741E84 = h;
    {
        void* hwnd = Window_141741E60;
        int result;
        auto* buffer = Reserve_14C1DF318(Playback_1402A0940, sizeof(ShowCommand), alignof(ShowCommand) - 1);
        auto* cmd = reinterpret_cast<ShowCommand*>(buffer->data + buffer->offset);
        // The final argument occupies a full command slot, including padding.
        memset(reinterpret_cast<byte*>(cmd) + offsetof(ShowCommand, value), 0, sizeof(u64));
        cmd->fn = ShowWindow_141296C38;
        cmd->result = &result;
        cmd->window = hwnd;
        cmd->value = 10;
        Commit_14C1DF328(sizeof(ShowCommand));
        Submit_14C1DF330();
    }
    if (!Call<0x78, bool>(Materials_14D40B378, window, config))
        return false;

    Register(TablePool_16705B868, Table_16723FCF0, TableState_167ED8477, "datatable", 0x6c627464, 40, 40, 8);
    Register(LcdPool_1666EDE48, Lcd_16723FBF0, LcdState_167ED8473, "LCD screen effect", 0x64636c72, 20, 48, 4);
    Complete_140297D30();
    return true;
}
} // namespace src_m19

// --- Merged from zqsp_hitboxes.cpp ---
namespace src_m20 {
namespace
{
struct Hit
{
    byte type;
    byte pad[19];
    int index;
    void* owner;
    byte gap[16];
    u16 box, group, surface;
};
struct Results
{
    byte pad[0xa0];
    Hit first, second;
};
struct Query
{
    byte pad[32];
    u32 flags;
    byte gap[0x2d8 - 36];
    Results* output;
};
struct Bone
{
    byte pad[0xa0];
    u16 surface;
    byte gap[6];
    u32 flags;
    byte tail[12];
};
struct Header
{
    byte pad[0xa4];
    int offset;
    Bone& Get(int i) { return reinterpret_cast<Bone*>(reinterpret_cast<byte*>(this) + offset)[i]; }
};
struct Model { void* pad; Header* header; };
struct Box
{
    int bone, group;
    float mins[3], maxs[3];
    byte tail[12];
};
struct Set
{
    int name, count, offset;
    Box& Get(int i) { return reinterpret_cast<Box*>(reinterpret_cast<byte*>(this) + offset)[i]; }
};
extern "C" const __m128 UnitW_141312C70;
static FORCEINLINE __m128 Point(float* v)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<__m128i*>(v)));
    return _mm_or_ps(_mm_movelh_ps(xy, _mm_load_ss(v + 2)), UnitW_141312C70);
}
using Visitor = void (*)(Query*, void*, const __m128&, const __m128&, Query*);

static FORCEINLINE void Tag(Hit& hit, void* owner, int i, Set* set, Bone& bone)
{
    hit.type = 4;
    hit.owner = owner;
    hit.index = 0;
    hit.box = static_cast<u16>(i);
    hit.group = static_cast<u16>(set->Get(i).group);
    hit.surface = bone.surface;
}
}

// @decomp va=0x1401d5a20 symbol=VisitHitboxes_1401D5A20 status=cleaned name=VisitHitboxes subsys=engine_core
extern "C" DECOMP_NOINLINE void VisitHitboxes_1401D5A20(Query* query, Model* model, Set* set,
                                                       void** matrices, void* owner, Visitor visit)
{
    u32 mask = query->flags & 0x8000 ? 0x1f0 : ~0u;
    for (int i = 0; i < set->count; ++i)
    {
        u64 off;
        _addcarry_u64(0, static_cast<s64>(set->offset), static_cast<s64>(i) * sizeof(Box), &off);
        Box& box = *reinterpret_cast<Box*>(reinterpret_cast<byte*>(set) + off);
        // Hit groups are indices into the 32-bit selection mask.
        if (!(mask & (1u << box.group)))
            continue;

        u64 boneOffset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(off));
        Bone& bone = model->header->Get(reinterpret_cast<Box*>(reinterpret_cast<byte*>(set) + boneOffset)->bone);
        if (!(query->flags & bone.flags))
            continue;
        visit(query, matrices[reinterpret_cast<Box*>(reinterpret_cast<byte*>(set) + boneOffset)->bone], Point(box.mins), Point(box.maxs), query);

        u64 out;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(query->output), &out);
        Results* output = reinterpret_cast<Results*>(out);
        if (output->second.owner == query)
            Tag(output->second, owner, i, set, bone);
        else if (output->first.owner == query)
            Tag(output->first, owner, i, set, bone);
    }
}
} // namespace src_m20

// --- Merged from zqsp_modelrequest.cpp ---
namespace src_m21 {
namespace
{
struct Request
{
    u8 pad[12];
    int file;
    u8 pad10[0x20];
    u32 bytes;
    u32 error;
    u8 pad38[6];
    volatile u8 status;
    u8 pad3f;
};
extern "C" const char* FormatError_140437B60(const char*, ...);
extern "C" void ReleaseFile_140439400(int);
extern "C" byte g_RequestPool_16721D240[];
extern "C" byte g_RequestLock_16721D260[];
extern "C" void (*Acquire_141296960)(void*);
extern "C" void (*Release_141296968)(void*);
extern "C" void FreeRequest_140436450(void*, int);
struct Stamp
{
    u8 state, flags;
    byte pad[14];
};
struct Model
{
    byte pad[4];
    u32 count;
    byte pad8[16];
    u64 offset;
    byte pad20[8];
    int file, request;
    byte pad30[8];
};
extern "C" Stamp Stamps_1660AD180[];
extern "C" byte __ImageBase[];
extern "C" void Report_1401EAF50(int, const char*, ...);
extern "C" void Update_1401EAF80(u16, int);
extern "C" void Finish_1401EB630(u16, int);
}

// @decomp va=0x1401eb7b0 symbol=CheckModelRequest_1401EB7B0 status=cleaned name=CheckModelRequest subsys=engine_core
extern "C" DECOMP_NOINLINE void CheckModelRequest_1401EB7B0(u16 handle)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(Stamps_1660AD180), &address);
    u64 offset = u64(handle) * sizeof(Stamp);
    Stamp& stamp = *reinterpret_cast<Stamp*>(address + offset);
    auto* models = reinterpret_cast<Model*>(__ImageBase + 0x2610d180);
    auto* requests = reinterpret_cast<Request*>(__ImageBase + 0x27219200);
    Model& model = models[_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle))];
    u8 status = 1;
    if (!(stamp.flags & 4))
    {
        Request* request = &requests[u8(model.request)];
        status = request->status;
        if (!status)
            return;
        const char* message;
        if (status == 2)
            message = request->error == 0x8716253 ? "Error: Short read." : FormatError_140437B60("Error 0x%08x", request->error);
        else if (status == 3)
            message = "Cancelled.";
        else
            message = "OK";

        ReleaseFile_140439400(request->file);
        Acquire_141296960(g_RequestLock_16721D260);
        FreeRequest_140436450(g_RequestPool_16721D240, int(request - requests));
        Release_141296968(g_RequestLock_16721D260);
        model.request = -1;
        ReleaseFile_140439400(model.file);
        model.file = -1;
        if (status == 2)
        {
            Report_1401EAF50(5, "FS_CheckAsyncRequest returned error for model '%s' offset %zd count %zd -- %s\n",
                handle ? "<NOINFO>" : "<INVALID>", model.offset, u64(model.count), message);
        }
    }
    if (!(stamp.flags & 2) && stamp.state != 3 && status == 1)
        Update_1401EAF80(handle, 4);
    else
        Finish_1401EB630(handle, 0);
}
} // namespace src_m21

// --- Merged from zqsp_paintlayers.cpp ---
namespace src_m22 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D40B3B0;
extern "C" Object Engine_141741310;
extern "C" void (*Prepare_14C1DF330)();
extern "C" Object* Overlay_14B37C3C0;
extern "C" Object* Manager_14D40B358;

struct Layer { byte data[24]; };
struct Layers
{
    Layer* items;
    byte pad[16];
    int count;
};
extern "C" void Begin_140283D70(Layers*, Layer*);
extern "C" void End_140283D90(Layers*, Layer*);
extern "C" void Paint_140283DB0(Layers*, Layer*);
}

// @decomp va=0x140283e10 symbol=PaintLayers_140283E10 status=cleaned name=PaintPanelLayers subsys=engine_core
extern "C" DECOMP_NOINLINE void PaintLayers_140283E10(Layers* self, void* panel, int flags)
{
    if (Call<0x20, bool>(&Engine_141741310))
        Prepare_14C1DF330();
    if (flags & 1)
    {
        for (int i = 0; i < self->count; ++i)
            Begin_140283D70(self, &self->items[i]);
        Call<0x468, void>(Surface_14D40B3B0, panel, true);
        for (int i = 0; i < self->count; ++i)
            End_140283D90(self, &self->items[i]);
        if (Overlay_14B37C3C0)
            Call<0x2f0, void>(Overlay_14B37C3C0);
    }
    if (flags & 2)
    {
        bool visible = Call<0xf8, bool>(Manager_14D40B358, panel);
        Call<0xf0, void>(Manager_14D40B358, panel, false);
        for (int i = 0; i < self->count; ++i)
            Paint_140283DB0(self, &self->items[i]);
        Call<0xf0, void>(Manager_14D40B358, panel, visible);
        for (int i = 0; i < self->count; ++i)
            Begin_140283D70(self, &self->items[i]);
        Call<0x470, void>(Surface_14D40B3B0, panel);
        for (int i = 0; i < self->count; ++i)
            End_140283D90(self, &self->items[i]);
    }
}
} // namespace src_m22
