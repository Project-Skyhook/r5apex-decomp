// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from zqec_context.cpp ---
namespace src_m0 {
// Engine core: studio lighting state setters and engine client apply helper.

namespace
{
struct Context
{
    struct Methods
    {
        void *pad;
        void (*Release)(Context *);
        void *pad2[26];
        void (*SetLightingState)(Context *, void *);
        void (*ResetLightingState)(Context *);
        void *pad3[105];
        void (*Apply)(Context *, void *, void *);
    } *methods;
};

struct System
{
    struct Methods
    {
        void *pad[126];
        Context *(*GetContext)(System *);
    } *methods;
};
}

extern "C" System *g_StudioSystem_14D40B320;
extern "C" System *g_MaterialSystem_14D40B378;

// @decomp va=0x140457b10 symbol=StudioSetLighting_140457B10 status=cleaned name=CStudioRenderContext::SetLighting subsys=engine_core
extern "C" NOINLINE void StudioSetLighting_140457B10(void *, void *data)
{
    Context *ctx = g_StudioSystem_14D40B320->methods->GetContext(g_StudioSystem_14D40B320);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->SetLightingState(ctx, data);
    ctx->methods->Release(ctx);
}

// @decomp va=0x140457b60 symbol=StudioResetLighting_140457B60 status=cleaned name=StudioResetLighting subsys=engine_core
extern "C" NOINLINE void StudioResetLighting_140457B60(void *)
{
    Context *ctx = g_StudioSystem_14D40B320->methods->GetContext(g_StudioSystem_14D40B320);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->ResetLightingState(ctx);
    ctx->methods->Release(ctx);
}

// @decomp va=0x140201c20 symbol=ClientApply_140201C20 status=cleaned name=CEngineClient::Apply subsys=engine_core
extern "C" NOINLINE void ClientApply_140201C20(void *, void *a, void *b)
{
    Context *ctx = g_MaterialSystem_14D40B378->methods->GetContext(g_MaterialSystem_14D40B378);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->Apply(ctx, a, b);
    ctx->methods->Release(ctx);
}
} // namespace src_m0

// --- Merged from zqec_cosmetic29.cpp ---
namespace src_m1 {
// Inserts an MTX cosmetic name into the type-selected RB-tree registry up to 4096 entries.

namespace
{
struct Tree;
struct Record
{
    u16 index;
    Tree* tree;
};
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Record* m_pMemory;       // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + _mm_cvtsi128_si64(_mm_cvtsi64_si128(nAllocationRequested))) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (Record*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Record*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                    // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(_mm_cvtsi128_si64(_mm_cvtsi64_si128(need)));
    }

};

struct Key
{
    const char* name;
    u16 id;
};
struct Links
{
    u16 left, right, parent, color;
};
struct Node
{
    Links links;
    Key key;
};
struct Tree
{
    bool (*less)(const Key*, const Key*);
    Node* nodes;
    u16 capacity;
    byte pad[14];
    u16 root, count, free, last;
};
extern "C" Tree g_Cosmetics_141746D78;
extern "C" Tree g_Cosmetics_141746DD8;
extern "C" Tree g_Cosmetics_141746DA8;
extern "C" u16 g_Count_141746D70;
static TailVector<16> g_Records_141746E08;
extern "C" void Error_140464C60(const char*, ...);
extern "C" char* Duplicate_1401B3310(const char*);
extern "C" Links* RBTree16_Links24_C(Tree*, u16);
extern "C" u16 NewNode_1401B5280(Tree*);
extern "C" void Tree_InsertRebalanceShort_1402A7750(Tree*, u16);
}

// @decomp va=0x1402a7340 symbol=AddCosmetic_1402A7340 status=cleaned name=MTX_AddCosmetic subsys=engine_core
extern "C" u16 AddCosmetic_1402A7340(const char* name, int type)
{
    if (g_Count_141746D70 >= 4096)
        Error_140464C60("We need to increase number of MTX cosmetics bits\n");
    Tree* tree;
    if (type == 3)
        tree = &g_Cosmetics_141746D78;
    else if (type == 2)
        tree = &g_Cosmetics_141746DD8;
    else
        tree = &g_Cosmetics_141746DA8;
    Key key;
    key.name = name;
    u16 i = tree->root;
    while (i != 0xffff)
    {
        if (tree->less(&key, &tree->nodes[i].key))
            i = RBTree16_Links24_C(tree, i)->left;
        else if (tree->less(&tree->nodes[i].key, &key))
            i = RBTree16_Links24_C(tree, i)->right;
        else
            break;
    }
    if (i < tree->capacity && i <= tree->last && RBTree16_Links24_C(tree, i)->left != i)
        return tree->nodes[i].key.id;
    key.name = Duplicate_1401B3310(name);
    key.id = g_Count_141746D70;
    u16 parent = 0xffff;
    bool left = false;
    i = tree->root;
    while (i != 0xffff)
    {
        parent = i;
        if (tree->less(&key, &tree->nodes[i].key))
        {
            i = RBTree16_Links24_C(tree, i)->left;
            left = true;
        }
        else
        {
            i = RBTree16_Links24_C(tree, i)->right;
            left = false;
        }
    }
    i = NewNode_1401B5280(tree);
    Links& node = tree->nodes[i].links;
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            tree->nodes[parent].links.left = i;
        else
            tree->nodes[parent].links.right = i;
    }
    else
        tree->root = i;
    Tree_InsertRebalanceShort_1402A7750(tree, i);
    ++tree->count;
    _ReadBarrier();
    Key& dst = tree->nodes[i].key;
    dst.name = key.name;
    dst.id = key.id;
    Record record;
    record.index = i;
    record.tree = tree;

    auto& records = g_Records_141746E08;
    int index = records.m_Size;
    records.ReserveTail(index, 1);
    Record* data = records.m_Memory.m_pMemory;
    ++records.m_Size;
    data[index] = record;
    u16 result = g_Count_141746D70++;
    return (u16)_mm_cvtsi128_si64(_mm_cvtsi64_si128(result));
}
} // namespace src_m1

// --- Merged from zqec_cpu25.cpp ---
namespace src_m2 {
// Engine core: queries and caches CPU descriptor information via CPUID.

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct CpuInfo
{
    byte pad[0x58];
    byte* descriptors;
};

static FORCEINLINE void Scan(byte* found, int value)
{
    if (value >= 0)
    {
        u64 word = u64(unsigned(value));
        u64 bit = 0;
        for (byte i = 0; i < 4; ++i, bit += 8)
        {
            found[byte(word >> bit)] = 1;
        }
    }
}

// @decomp va=0x140466790 symbol=CacheDescriptors_140466790 status=cleaned name=CacheDescriptors subsys=engine_core
extern "C" void CacheDescriptors_140466790(CpuInfo* cpu, byte times)
{
    byte found[256];
    for (int i = 0; i < 32; ++i)
        reinterpret_cast<u64*>(found)[i] = 0;
    for (int i = 0; i < times; ++i)
    {
        int regs[4];
        __cpuid(regs, 2);
        if (!i)
            *reinterpret_cast<byte*>(regs) = 0;
        Scan(found, regs[0]);
        Scan(found, regs[1]);
        Scan(found, regs[2]);
        Scan(found, regs[3]);
    }
    int count = 0;
    for (int i = 0; i < 256; ++i)
        if (found[i])
            ++count;
    cpu->descriptors = static_cast<byte*>(GetMemAlloc()->Alloc(count));
    int out = 0;
    for (int i = 1; i < 256; ++i)
        if (found[i])
            cpu->descriptors[out++] = byte(i);
    cpu->descriptors[out] = 0;
}
} // namespace src_m2
