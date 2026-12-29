// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

// --- Merged from zqce_clear_nested_vectors_901070.cpp ---
namespace src_m0 {
// Release nested client vectors in reverse order.

namespace ClientCollectionTeardown
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    u64 capacity;
    s64 growSize;
    int count;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                Allocator* allocator = g_allocator_14D40B538;
                void* allocation = data;
                if (!allocator)
                {
                    allocator = GetAllocator_140462930();
                    allocation = data;
                    g_allocator_14D40B538 = allocator;
                }
                allocator->Free(allocation);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    FORCEINLINE void Clear()
    {
        count = 0;
        Purge();
    }

    FORCEINLINE void Destroy()
    {
        Clear();
        Purge();
    }
};


extern "C" int g_count_142328BD8;
extern "C" Storage* g_vectors_142328BC0;

}
using namespace ClientCollectionTeardown;

// @decomp va=0x140901070 symbol=ClearNestedVectors_140901070 status=cleaned name=sub_140901070 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearNestedVectors_140901070()
{
    for (int i = g_count_142328BD8 - 1; i >= 0; --i)
        g_vectors_142328BC0[i].Destroy();
    g_count_142328BD8 = 0;
}
} // namespace src_m0

// --- Merged from zqce_client_find_pair_709420.cpp ---
namespace src_m1 {
namespace
{
using Index = unsigned short;
struct Pair
{
    int key;
    void* value;
};

struct Links
{
    Index left, right, parent, color;
};

struct Node
{
    Links links;
    Pair data;
};

struct Tree
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    char gap[16];
    Index root;
};

extern "C" Links& GetLinks_14070EDA0(Tree*, Index);
}

// @decomp va=0x140709420 symbol=ClientFindPair_140709420 status=cleaned name=sub_140709420 subsys=client_entities
extern "C" __declspec(noinline) Index ClientFindPair_140709420(Tree* tree, const int& key)
{
    Pair probe;
    probe.key = key;
    Index i = tree->root;
    while (i != 0xffff)
    {
        if (tree->less(probe, tree->nodes[i].data))
            i = GetLinks_14070EDA0(tree, i).left;
        else if (tree->less(tree->nodes[i].data, probe))
            i = GetLinks_14070EDA0(tree, i).right;
        else
            break;
    }
    return i;
}
} // namespace src_m1

// --- Merged from zqce_client_move_helper_console_printf_72b570.cpp ---
namespace src_m2 {
// Format a client movement diagnostic.

namespace ClientMoveHelper
{
struct Interface
{
    void** methods;
};
extern Interface* g_Engine_14D415040;
}
using namespace ClientMoveHelper;

// @decomp va=0x14072b570 symbol=ClientMoveHelperConsolePrintf status=cleaned name=sub_14072b570 subsys=client_entities
extern "C" void ClientMoveHelperConsolePrintf(void*, int index, const char* format, ...)
{
    char text[8192];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (static_cast<unsigned>(count) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    using Print = void (*)(Interface*, int, const char*);
    reinterpret_cast<Print>(g_Engine_14D415040->methods[0x650 / 8])(g_Engine_14D415040, index, text);
}
} // namespace src_m2
