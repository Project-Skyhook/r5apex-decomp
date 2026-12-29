// @decomp-flags /Oi-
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


struct ShaderHandle
{
    byte reserved[0x12];
    u16 usage;
    byte links[6];
    u16 next;
    byte padding[4];
};

struct ShaderHandleTable
{
    ShaderHandle** pages;
    u32 capacity;
    u32 meta;
    u16 head;
    byte padding[0x16];

    FORCEINLINE ShaderHandle& Get(u32 handle) const
    {
        const u32 bits = meta;
        const int shift = s32(bits) >> 27;
        const s64 mask = static_cast<s64>(static_cast<s32>(bits << 5)) >> 5;
        return pages[size_t(handle) >> shift][handle & mask];
    }
};
static_assert(sizeof(ShaderHandleTable) == 0x28, "Shader handle table size");

struct Resource
{
    virtual void QueryInterface() = 0;
    virtual u32 AddRef() = 0;
    virtual u32 Release() = 0;
};
struct Context
{
    struct Methods
    {
        void* slots[15];
        void (*Unmap)(Context*, Resource*, u32);
    }* methods;
    FORCEINLINE void Unmap(Resource* resource) { methods->Unmap(this, resource, 0); }
};
struct Entry { Resource* resource; byte reserved[24]; };
struct Triple
{
    Resource* primary[3];
    Resource* secondary[3];
    u32 handles[3];
    byte reserved[24];
    u32 current;
    struct Mapping { void* data; u64 pitch; } mappings[3];
};
struct Binding { void* first; void* second; int handle; };
static_assert(sizeof(Triple) == 0x88, "");
extern "C"
{
    __declspec(dllimport) void AcquireSRWLockExclusive(void*);
    __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
    __declspec(dllimport) void WakeAllConditionVariable(void*);
    __declspec(dllimport) unsigned long WaitForSingleObject(void*, unsigned long);
    __declspec(dllimport) int CloseHandle(void*);
    extern Resource* g_Pair_167208980[2];
    extern u64 g_Start_167208950, g_End_167208958;
    extern unsigned g_Size_167208960, g_Capacity_167208964;
    extern void* g_Data_167208968;
    extern void* g_Thread_14C1E13A0;
    extern void* g_Lock_14C1E13A8;
    extern void* g_Wake_14C1E13B0;
    extern bool g_Run_14C1E13E0, g_Stop_14C1E13E1;
    extern Resource* g_Views_167200590[1040];
    extern byte g_State_14D4030D0[0x160];
    void Clear_1404199C0(bool);
    extern unsigned g_Count_163F15378, g_Num_163F1537C;
    extern Resource* g_Shaders_163F0FBD0[];
    extern Resource* g_Resources_163F131D0[];
    extern ShaderHandleTable g_Tables_163F15200[6];
    void Remove_1404171E0(unsigned, u16);
    extern byte g_Pool_163F152F0[];
    void Reset_140418E90(void*);
    void Clear_140397B10(void*);
    extern u16 g_Last_163F15304;
    extern u32 g_Range_163F15308;
    extern u64 g_Bytes_163F15310;
    extern Context* g_Context_14D3F7F10;
    extern unsigned g_Current_1671FC8C0;
    extern Resource* g_Buffers_1671FC8A0[3], *g_Input_1671FC890[2], *g_Output_1671FC880[2];
    extern void* g_Mapped_1671FC8B8;
    extern void* g_Active_14D3FC5F8;
    extern Entry g_Slots_167198980[2048];
    extern Triple g_Triple_1671FC8C8[13];
    extern Binding g_Bindings_14D3FC600[13];
}
static FORCEINLINE void Release(Resource*& item)
{
    if (item)
    {
        item->Release();
        item = nullptr;
        _ReadWriteBarrier();
    }
}
}

// @decomp va=0x140406ba0 symbol=ShutdownResources_140406BA0 status=cleaned name=ShutdownResources subsys=rendering
extern "C" DECOMP_NOINLINE void ShutdownResources_140406BA0()
{
    Resource** pair = g_Pair_167208980;
    for (size_t n = 2; n; --n)
        Release(*pair++);
    g_Start_167208950 = 0;
    g_End_167208958 = 0;
    g_Size_167208960 = 0;
    if (void* data = g_Data_167208968)
    {
        Memory()->Free(data);
        g_Data_167208968 = nullptr;
        g_Capacity_167208964 = 0;
    }
    g_Run_14C1E13E0 = false;
    AcquireSRWLockExclusive(&g_Lock_14C1E13A8);
    g_Stop_14C1E13E1 = true;
    ReleaseSRWLockExclusive(&g_Lock_14C1E13A8);
    WakeAllConditionVariable(&g_Wake_14C1E13B0);
    while (WaitForSingleObject(g_Thread_14C1E13A0, ~0UL)) {}
    CloseHandle(g_Thread_14C1E13A0);
    g_Thread_14C1E13A0 = reinterpret_cast<void*>(-1);
    for (size_t i = 0; i < 1040; ++i)
        Release(g_Views_167200590[i]);
    memset(g_State_14D4030D0, 0, sizeof(g_State_14D4030D0));
    Clear_1404199C0(true);
    for (size_t i = 0; i < g_Count_163F15378; ++i)
        Release(g_Shaders_163F0FBD0[i]);
    g_Count_163F15378 = 0;
    for (size_t i = 0; i < g_Num_163F1537C; ++i)
        Release(g_Resources_163F131D0[i]);
    g_Num_163F1537C = 0;
    for (size_t i = 0; i < 6; ++i)
    {
        auto& table = g_Tables_163F15200[i];
        for (u16 j = table.head; j != 0xffff;)
        {
            u16 next = table.Get(j).next;
            Remove_1404171E0(unsigned(i), j);
            j = next;
        }
    }
    Reset_140418E90(g_Pool_163F152F0);
    Clear_140397B10(g_Pool_163F152F0);
    g_Last_163F15304 = 0xffff;
    g_Range_163F15308 = 0xffff0000;
    g_Bytes_163F15310 = 0;
    g_Context_14D3F7F10->Unmap(g_Buffers_1671FC8A0[g_Current_1671FC8C0]);
    g_Mapped_1671FC8B8 = nullptr;
    g_Current_1671FC8C0 = 0;
    g_Active_14D3FC5F8 = nullptr;
    for (size_t i = 0; i < 13; ++i)
    {
        auto& t = g_Triple_1671FC8C8[i];
        g_Context_14D3F7F10->Unmap(t.primary[t.current]);
        g_Context_14D3F7F10->Unmap(t.secondary[t.current]);
        g_Context_14D3F7F10->Unmap(g_Slots_167198980[t.handles[t.current] & 0x7ff].resource);
        t.mappings[0].data = nullptr;
        t.mappings[2].data = nullptr;
        t.mappings[1].data = nullptr;
        g_Bindings_14D3FC600[i].first = nullptr;
        g_Bindings_14D3FC600[i].second = nullptr;
        g_Bindings_14D3FC600[i].handle = -1;
    }
    for (size_t i = 0; i < 3; ++i)
    {
        g_Buffers_1671FC8A0[i]->Release();
        g_Buffers_1671FC8A0[i] = nullptr;
    }
    for (size_t i = 0; i < 2; ++i)
    {
        g_Input_1671FC890[i]->Release();
        g_Input_1671FC890[i] = nullptr;
    }
    for (size_t i = 0; i < 2; ++i)
    {
        g_Output_1671FC880[i]->Release();
        g_Output_1671FC880[i] = nullptr;
    }
}
