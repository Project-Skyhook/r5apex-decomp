#include "tier0/platform.h"

namespace
{
struct NetTableItem
{
    u8 pad00[0x08];
    u16 slot;     // +0x08
    u8 pad0a[0x56];
}; // size 0x60

struct NetTableBlock
{
    u16 count;             // +0x00
    u8 pad02[0x0e];
    NetTableItem* items;   // +0x10
    u8 pad18[0x18];
}; // size 0x30

struct NetTableGlobal
{
    u8 pad00[0x43750];
    NetTableItem* ptrs[0x20]; // +0x43750
    u8 states[0x100];         // +0x43850
};

extern "C" NetTableBlock g_netTableBase_1670F4C30[]; // 0x1670f4c30
extern "C" NetTableGlobal g_netTableState_14C01BB80; // 0x14c01bb80

}

// @decomp va=0x1402f3870 symbol=Net_SwapTableBlock_1402F3870 status=cleaned name=Net_SwapTableBlock subsys=network
extern "C" DECOMP_NOINLINE void Net_SwapTableBlock_1402F3870(NetTableBlock* dst, NetTableBlock* src, NetTableBlock* oldBlock)
{
    const ptrdiff_t blockIndex = dst - g_netTableBase_1670F4C30;
    if (oldBlock)
    {
        for (u32 i = 0; i < oldBlock->count; ++i)
        {
            NetTableItem* item = &oldBlock->items[i];
            g_netTableState_14C01BB80.ptrs[item->slot] = nullptr;
            g_netTableState_14C01BB80.states[item->slot] = 5;
        }
    }
    if (src)
    {
        *dst = *src;
        for (u32 i = 0; i < src->count; ++i)
        {
            NetTableItem* item = &src->items[i];
            g_netTableState_14C01BB80.ptrs[item->slot] = item;
            g_netTableState_14C01BB80.states[item->slot] = static_cast<u8>(blockIndex);
        }
    }
}
