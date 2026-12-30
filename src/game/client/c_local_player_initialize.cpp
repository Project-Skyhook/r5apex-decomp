#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StatusQueue
{
    byte reserved[0x180038];
    u8* entries[0x8000];
};
extern "C" StatusQueue g_StatusQueue_167F60940;
extern "C" volatile long g_SharedBucketCount_1680E0970;
extern "C" void BaseInit_14061E8E0(u8*);
struct Entry
{
    void* pointer;
    u32 serial;
    byte padding[20];
};
struct Engine
{
    struct Methods
    {
        void* reserved[0x120/8];
        int (*GetLocalPlayer)(Engine*);
    }* methods;
};
struct Listener
{
    struct Methods
    {
        void* reserved[0x328/8];
        void (*Refresh)(Listener*);
    }* methods;
};
struct ListenerEntry
{
    Listener* listener;
    u16 prev, next;
    int reserved;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" Entry g_EntityList_141F33F58[];
extern "C" u32 g_PlayerHandle_14172E9CC;
extern "C" ListenerEntry* g_Listeners_1422B3FE0;
extern "C" u16 g_Head_1422B3FF8;

static FORCEINLINE bool HasLocalPlayer()
{
    const u32 handle = g_PlayerHandle_14172E9CC;
    if (handle == 0xffffffff)
        return false;
    _ReadWriteBarrier();
    const auto& entry = g_EntityList_141F33F58[handle & 0xffff];
    return entry.serial == (g_PlayerHandle_14172E9CC >> 16) && entry.pointer;
}
}

// @decomp va=0x14066e2c0 symbol=InitializeLocalPlayer_14066E2C0 status=cleaned name=InitializeLocalPlayer subsys=client_entities
extern "C" DECOMP_NOINLINE void InitializeLocalPlayer_14066E2C0(u8* self)
{
    if (!HasLocalPlayer() && g_Engine_14D415040->methods->GetLocalPlayer(g_Engine_14D415040) == *reinterpret_cast<int*>(self + 0x20))
    {
        u8* player = self - 0x18;
        g_PlayerHandle_14172E9CC = player ? *reinterpret_cast<u32*>(player + 8) : 0xffffffff;
        self[0x3a7a] = 1;
        u16 node = g_Head_1422B3FF8;
        for (;;)
        {
            Listener* listener = nullptr;
            if (node != 0xffff)
            {
                listener = g_Listeners_1422B3FE0[node].listener;
                node = g_Listeners_1422B3FE0[node].next;
            }
            if (!listener)
                break;
            listener->methods->Refresh(listener);
        }
    }
    BaseInit_14061E8E0(self);
    u8* base = self - 0x18;
    self[0x12d4] = 1;
    if (*reinterpret_cast<u16*>(base + 0x8e4) == 0xffffu)
    {
        long idx = _InterlockedExchangeAdd(&g_SharedBucketCount_1680E0970, 1);
        u64 slot;
        _addcarry_u64(0, s64(idx), 0, &slot);
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(&g_StatusQueue_167F60940), 0, &address);
        reinterpret_cast<StatusQueue*>(address)->entries[slot] = base;
        *reinterpret_cast<u16*>(base + 0x8e4) = static_cast<u16>(idx);
    }
    *reinterpret_cast<u32*>(self + 0x26b4) = 0;
    *reinterpret_cast<u32*>(self + 0x26b8) = 0;
    *reinterpret_cast<u32*>(self + 0x26bc) = 0;
}
