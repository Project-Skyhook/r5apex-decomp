// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeyValues
{
    u32 index : 24;
    u32 symbolLow : 8;
    u32 padding;
    void* values[3];
    u64 extra;
    union { u32 type; struct { u16 flags, symbolHigh; }; };
    KeyValues* next;
    KeyValues* children;
    KeyValues* chain;
    void* reserved;
};
static_assert(sizeof(KeyValues) == 0x50, "KeyValues layout");

struct KeySystem
{
    struct Table
    {
        void* reserved0;
        KeyValues* (*Allocate)(KeySystem*, size_t);
        void* reserved1[8];
        int (*Intern)(KeySystem*, int*, const char*, bool);
    }* table;
};

struct Entry
{
    const char* name;
    KeyValues* values;
};
struct Node
{
    int left, right, parent, color;
    Entry data;
};

extern "C" KeySystem g_System_141F105C0;
extern "C" byte* g_FileSystem_14D4ECC48;
extern "C" bool LoadFile_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" const char* CopyString_1401B3310(const char*);
extern "C" bool (*g_Less_1422D3B30)(const Entry*, const Entry*);
extern "C" Node* g_Nodes_1422D3B38;
extern "C" int g_Root_1422D3B50;
extern "C" int g_Count_1422D3B54;
extern "C" int NewTreeNode_140711C80();
extern "C" void BalanceRegistry(int);

static DECOMP_NOINLINE Node* TreeLinks_140711E40(void*, int index)
{
    struct Sentinel
    {
        int left, right, parent, color;
        Sentinel()
        {
            _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
        }
    };
    static Sentinel nil;
    return index == -1 ? reinterpret_cast<Node*>(&nil) : &g_Nodes_1422D3B38[index];
}

static DECOMP_NOINLINE void BalanceTree_140712EE0(void*, int index)
{
    BalanceRegistry(index);
}
}

extern "C" __declspec(dllexport) void BalanceKeyValuesRegistry(int index)
{
    BalanceTree_140712EE0(nullptr, index);
}

// @decomp va=0x1406e1330 symbol=LoadCachedKeyValues_1406E1330 status=matched name=sub_1406e1330 subsys=client_entities
extern "C" KeyValues* LoadCachedKeyValues_1406E1330(const char* filename)
{
    constexpr int invalid = -1;
    Entry key;
    if (filename)
    {
        auto index = g_Root_1422D3B50;
        key.name = filename;
        if (index != invalid)
        {
            do
            {
                if (g_Less_1422D3B30(&key, &g_Nodes_1422D3B38[index].data))
                {
                    index = TreeLinks_140711E40(nullptr, index)->left;
                    continue;
                }
                if (!g_Less_1422D3B30(&g_Nodes_1422D3B38[index].data, &key))
                    break;
                index = TreeLinks_140711E40(nullptr, index)->right;
            } while (index != invalid);

            if (index != invalid)
                return g_Nodes_1422D3B38[index].data.values;
        }
    }

    auto* values = g_System_141F105C0.table->Allocate(&g_System_141F105C0, sizeof(KeyValues));
    if (values)
    {
        values->index = 0;
        values->symbolLow = 0;
        values->type = 0;
        values->children = nullptr;
        values->next = nullptr;
        values->chain = nullptr;
        values->values[0] = nullptr;
        values->values[1] = nullptr;
        values->values[2] = nullptr;
        int index = invalid;
        const int symbol = g_System_141F105C0.table->Intern(&g_System_141F105C0, &index, filename, true);
        values->index = index;
        values->symbolLow = symbol;
        values->symbolHigh = symbol >> 8;
    }
    else
    {
        values = nullptr;
        _ReadWriteBarrier();
    }

    byte* fs = g_FileSystem_14D4ECC48;
    byte* fileInterface = reinterpret_cast<byte*>(reinterpret_cast<u64>(fs) + 8);
    if (!fs)
    {
        u64 result;
        _addcarry_u64(0, 0, 0, &result);
        fileInterface = reinterpret_cast<byte*>(result);
    }
    LoadFile_140473670(values, fileInterface, filename, nullptr, nullptr);
    key.name = CopyString_1401B3310(filename);
    key.values = values;

    int index = g_Root_1422D3B50;
    int parent = invalid;
    bool left = false;
    while (index != invalid)
    {
        parent = index;
        if (g_Less_1422D3B30(&key, &g_Nodes_1422D3B38[index].data))
        {
            left = true;
            index = TreeLinks_140711E40(nullptr, index)->left;
        }
        else
        {
            left = false;
            index = TreeLinks_140711E40(nullptr, index)->right;
        }
    }

    const int addedIndex = NewTreeNode_140711C80();
    Node* allocation = g_Nodes_1422D3B38;
    _ReadWriteBarrier();
    const s64 added = addedIndex;
    Node& node = allocation[added];
    node.color = 0;
    node.parent = parent;
    *reinterpret_cast<u64*>(&node.left) = ~0ull;
    if (parent != invalid)
    {
        Node& previous = static_cast<Node* volatile&>(g_Nodes_1422D3B38)[parent];
        if (left)
            previous.left = added;
        else
            previous.right = added;
    }
    else
        g_Root_1422D3B50 = added;
    BalanceTree_140712EE0(nullptr, added);
    u64 result;
    _addcarry_u64(0, reinterpret_cast<u64>(values), 0, &result);
    ++g_Count_1422D3B54;
    g_Nodes_1422D3B38[added].data.name = key.name;
    g_Nodes_1422D3B38[added].data.values = key.values;
    return reinterpret_cast<KeyValues*>(result);
}

