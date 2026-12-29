#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}


struct Entity
{
    struct Interface
    {
        virtual void Slot0() = 0;
        virtual void Slot1() = 0;
        virtual void Release() = 0;
    };
    byte reserved[24];
    Interface* Get() { return reinterpret_cast<Interface*>(reinterpret_cast<byte*>(this) + 24); }
};
struct Node
{
    void* entity;
    u16 previous, next;
    u32 serial;
};
static_assert(sizeof(Node) == 2 * sizeof(u64), "");
struct List
{
    Entity** data;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Clear()
    {
        while (count > 0)
            data[0]->Get()->Release();
    }
    FORCEINLINE void ClearReverse()
    {
        while (count)
            data[count - 1]->Get()->Release();
    }
};
struct Record
{
    byte head[40];
    float scale;
    byte tail[60];
};
extern "C"
{
    extern u64* g_Nodes_1422B3FE0;
    extern u16 g_First_1422B3FF8;
    extern byte g_EntityType_142888A58, g_ClientPhysPropType_14288C2C0;
    Entity* Cast_14119FA5C(void*, int, void*, void*, int);
    extern List g_List_16434DC70, g_List_16447CA60, g_List_16447CB48;
    extern bool g_Enabled_16447CB40;
    extern void* g_Data_16447CBB8;
    extern void* g_Data_16447EBC0;
    extern List g_List_16447CA40, g_List_16447CA10, g_List_16447AE00;
    extern int g_Last_14171FB28;
    extern List g_List_16434DBD8, g_List_16434DC08;
    void Remove_1405E1720(Entity::Interface*);
    extern Entity* g_Entities_16434FD00[50];
    extern Entity* g_Entities_16434D9F0[50];
    extern s64 g_Count_16434FE90, g_Count_16434DB80;
    extern float g_Time_141F1C3E8;
    extern void* g_Active_14D413E48;
    extern bool g_Valid_14D414748;
    extern int g_Index_14D413E64;
    extern u64 g_State_141F1C3E0;
    extern Record g_Records_141F1C3EC[4];
}
}

// @decomp va=0x1405bbf50 symbol=ReleaseClientPhysics_1405BBF50 status=cleaned name=ReleaseClientPhysics subsys=physics
extern "C" DECOMP_NOINLINE void ReleaseClientPhysics_1405BBF50()
{
    u16 index = g_First_1422B3FF8;
    for (;;)
    {
        void* object = nullptr;
        if (index != 0xffff)
        {
            u64* nodes = g_Nodes_1422B3FE0;
            // Each entry occupies two consecutive 64-bit slots.
            u64 slots = index;
            _addcarry_u64(0, slots, slots, &slots);
            Node& node = *reinterpret_cast<Node*>(&nodes[slots]);
            object = node.entity;
            index = node.next;
        }
        if (!object)
            break;
        if (auto* prop = Cast_14119FA5C(object, 0, &g_EntityType_142888A58, &g_ClientPhysPropType_14288C2C0, 0))
            prop->Get()->Release();
    }
    g_List_16434DC70.Clear();
    g_List_16447CA60.Clear();
    g_Enabled_16447CB40 = false;
    g_List_16447CB48.Clear();
    Memory()->Free(g_Data_16447CBB8);
    g_Data_16447CBB8 = nullptr;
    Memory()->Free(g_Data_16447EBC0);
    g_Data_16447EBC0 = nullptr;
    g_List_16447CA40.ClearReverse();
    g_List_16447CA10.ClearReverse();
    g_Last_14171FB28 = -1;
    g_List_16447AE00.count = 0;
    if (g_List_16447AE00.grow >= 0)
    {
        if (g_List_16447AE00.data)
        {
            Memory()->Free(g_List_16447AE00.data);
            g_List_16447AE00.data = nullptr;
        }
        g_List_16447AE00.capacity = 0;
    }
    while (g_List_16434DBD8.count > 0)
        Remove_1405E1720(g_List_16434DBD8.data[0]->Get());
    g_List_16434DC08.Clear();
    for (int i = 0; i < g_Count_16434FE90; ++i)
        g_Entities_16434FD00[i]->Get()->Release();
    for (int i = 0; i < g_Count_16434DB80; ++i)
        g_Entities_16434D9F0[i]->Get()->Release();
    g_Count_16434FE90 = 0;
    g_Count_16434DB80 = 0;
    g_Active_14D413E48 = nullptr;
    g_Valid_14D414748 = false;
    g_Index_14D413E64 = 0;
    g_State_141F1C3E0 = 0;
    g_Time_141F1C3E8 = -1.0f;
    memset(&g_Records_141F1C3EC[0], 0, sizeof(Record));
    g_Records_141F1C3EC[0].scale = 1.0f;
    memset(&g_Records_141F1C3EC[1], 0, sizeof(Record));
    g_Records_141F1C3EC[1].scale = 1.0f;
    memset(&g_Records_141F1C3EC[2], 0, sizeof(Record));
    g_Records_141F1C3EC[2].scale = 1.0f;
    memset(&g_Records_141F1C3EC[3], 0, sizeof(Record));
    g_Records_141F1C3EC[3].scale = 1.0f;
}
