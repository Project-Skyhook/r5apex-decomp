// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Message
{
    int size;
    int padding;
    const char* name;
    u64 allocation, capacity, grow;
    int count;
};
struct Key { const char* name; Message* message; };
struct Node
{
    int left, right, parent, color;
    Key key;
};
struct Allocator
{
    struct Table
    {
        void* reserved;
        void* (*Alloc)(Allocator*,size_t);
    }* table;
};
extern "C"
{
    extern bool (*g_Less_142323380)(const Key*,const Key*);
    extern Node* g_Nodes_142323388;
    extern int g_Root_1423233A0, g_Count_1423233A4;
    extern Allocator* g_Allocator_14D40B538;
    Allocator* GetAllocator_140462930();
    const char* CopyName_1401B3310(const char*);
    void Error_140464C60(const char*,...);
    int AllocateNode_140901170();
    void Rebalance(int);
    static DECOMP_NOINLINE void Rebalance_1409028C0(void*,int node)
    {
        Rebalance(node);
    }
}
static DECOMP_NOINLINE Node* TreeLinks_140901340(void*,int index)
{
    struct Sentinel
    {
        int left,right,parent,color;
        Sentinel()
        {
            _mm_storeu_si128(reinterpret_cast<__m128i*>(this),_mm_setr_epi32(-1,-1,-1,1));
        }
    };
    static Sentinel nil;
    return index == -1 ? reinterpret_cast<Node*>(&nil) : &g_Nodes_142323388[index];
}
}
extern "C" __declspec(dllexport) void RebalanceMessages(int node)
{
    Rebalance_1409028C0(nullptr,node);
}

// @decomp va=0x1408ac810 symbol=RegisterUserMessage_1408AC810 status=matched name=CUserMessages::Register subsys=client_entities
extern "C" void RegisterUserMessage_1408AC810(void*,const char* name,int size)
{
    constexpr int invalid = -1;
    Key key;
    if (name)
    {
        auto index = g_Root_1423233A0;
        key.name = name;
        if (index != invalid)
        {
            do
            {
                if (g_Less_142323380(&key,&g_Nodes_142323388[index].key))
                {
                    index = TreeLinks_140901340(nullptr,index)->left;
                    continue;
                }
                if (!g_Less_142323380(&g_Nodes_142323388[index].key,&key))
                    break;
                index = TreeLinks_140901340(nullptr,index)->right;
            } while (index != invalid);

            if (index != invalid)
                Error_140464C60("CUserMessages::Register '%s' already registered\n",name);
        }
    }

    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    Message* message = static_cast<Message*>(allocator->table->Alloc(allocator,sizeof(Message)));
    if (message)
    {
        message->allocation = 0;
        message->capacity = 0;
        message->grow = 0;
        message->count = 0;
    }
    else
        message = nullptr;
    message->size = size;
    message->name = name;

    key.name = CopyName_1401B3310(name);
    key.message = message;
    int parent = invalid;
    auto index = g_Root_1423233A0;
    bool left = false;
    while (index != invalid)
    {
        parent = index;
        if (g_Less_142323380(&key,&g_Nodes_142323388[index].key))
        {
            left = true;
            index = TreeLinks_140901340(nullptr,index)->left;
        }
        else
        {
            left = false;
            index = TreeLinks_140901340(nullptr,index)->right;
        }
    }

    const int added = AllocateNode_140901170();
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(g_Nodes_142323388), 0, &address);
    _addcarry_u64(0, address, 0, &address);
    _addcarry_u64(0, address, 0, &address);
    _addcarry_u64(0, address, 0, &address);
    u64 offset;
    _addcarry_u64(0, sizeof(Node) * added, 0, &offset);
    _addcarry_u64(0, offset, 0, &offset);
    Node& node = *reinterpret_cast<Node*>(offset + address);
    node.parent = parent;
    *reinterpret_cast<u64*>(&node.left) = ~0ull;
    node.color = 0;
    _ReadWriteBarrier();
    if (parent != invalid)
    {
        Node& previous = static_cast<Node* volatile&>(g_Nodes_142323388)[parent];
        if (left)
            previous.left = added;
        else
            previous.right = added;
    }
    else
        g_Root_1423233A0 = added;
    Rebalance_1409028C0(nullptr,added);
    ++g_Count_1423233A4;
    g_Nodes_142323388[added].key.name = key.name;
    g_Nodes_142323388[added].key.message = key.message;
}
