// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "tier1/utl_tree_ops.h"

// --- Merged from zqec_fprintf31.cpp ---
namespace src_m0 {
// Formats variadic output into a dynamically resized static buffer and writes it to a file.

namespace
{
struct Buffer;
extern "C" void UtlVec1_AddMultipleToTail(Buffer*, int);
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void Error_140464C60(const char*, ...);
struct Buffer
{
    char* data;
    s64 capacity, grow;
    int count;
    ~Buffer()
    {
        if (grow >= 0 && data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
        }
    }

    FORCEINLINE void Resize(int size)
    {
        count = 0;
        if (size)
        {
            UtlVec1_AddMultipleToTail(this, size);
            s64 tail = count - size;
            if (tail > 0 && size > 0)
                memmove(data + size, data, tail);
        }
    }
};
struct FileSystem
{
    virtual void Slot0() = 0;
    virtual s64 Write(const char*, s64, void*) = 0;
};
extern "C" FileSystem* g_FS_14B35CC68;

static FORCEINLINE s64 Print(char* data, s64 size, const char* format, va_list args)
{
    if (size <= 0)
        return 0;
    s64 n = _vsnprintf(data, size, format, args);
    if (n < 0 || n >= size)
    {
        n = size - 1;
        data[_mm_cvtsi128_si64(_mm_cvtsi64_si128(n))] = 0;
        return n;
    }
    return n;
}
}

// @decomp va=0x1401e08c0 symbol=CmdLib_FPrintf_1401E08C0 status=cleaned name=CmdLib_FPrintf subsys=engine_core
extern "C" void CmdLib_FPrintf_1401E08C0(void* file, const char* format, ...)
{
    static Buffer text;
    if (!text.count)
        text.Resize(1024);
    va_list args;
    va_start(args, format);
    int length;
    while ((length = int(Print(text.data, text.count, format, args))) < 0)
    {
        int size = text.count * 2;
        text.Resize(size);
        if (text.count != size)
            Error_140464C60("CmdLib_FPrintf: can't allocate space for text.");
    }
    va_end(args);
    g_FS_14B35CC68->Write(text.data, length, file);
}
} // namespace src_m0

// --- Merged from zqec_purge.cpp ---
namespace src_m1 {
// Engine core: purges all nodes and releases backing storage of an engine tree.

namespace EngineTreeStorage
{
using namespace UtlTree;
using Tree = CUtlRBTree<u16, 10>;

struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    size_t capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            auto* allocator = g_Allocator_14D40B538;
            void* ptr = data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                ptr = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, ptr);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct Sentinel
{
    u16 left, right, parent, color;

    Sentinel()
    {
        _ReadWriteBarrier();
        left = 0xffff;
        right = 0xffff;
        parent = 0xffff;
        color = 1;
    }
};

static FORCEINLINE RBNode<u16, 10>* Links(Tree* tree, u16 index)
{
    static Sentinel invalid;
    if (index != 0xffff)
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 10>*>(&invalid);
}

inline void RemoveAllNodes(Tree* tree)
{
    constexpr u16 invalid = static_cast<u16>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    index = index >= static_cast<u16>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        unsigned current = index;
        if (index < static_cast<u16>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && Links(tree, index)->m_Left != index)
        {
            tree->m_pElements[current].m_Right = tree->m_FirstFree;
            tree->m_pElements[current].m_Left = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        u16 candidate = index + 1;
        u16 next = invalid;
        if (candidate < static_cast<u16>(tree->m_nNumAllocated))
            next = candidate;
        index = next;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
}
using namespace EngineTreeStorage;

// @decomp va=0x14026a4f0 symbol=EnginePurgeTree_14026A4F0 status=cleaned name=EnginePurgeTree subsys=engine_core
extern "C" __declspec(noinline) void EnginePurgeTree_14026A4F0(Tree* tree)
{
    RemoveAllNodes(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
}
} // namespace src_m1
