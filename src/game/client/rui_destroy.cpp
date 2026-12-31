#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    byte reserved[6];
    u8 group;
    byte reserved07[0x11];
    u8 state;
    byte reserved19[15];
};
static_assert(sizeof(Panel) == 0x28, "RUI panel slot size");

struct Block { byte reserved[12]; int used; };
struct Queue { byte reserved[24]; Block* block; };

extern "C" Panel g_Panels_1646E4680[];
extern "C" Queue g_MainQueue_164713340;
extern "C" Queue g_DrawQueue_164713320;
extern "C" void* Arena_Alloc_140437FB0(Queue*, u32);
extern "C" byte* ApplyDestroy_1407B4ED0(byte*);
}

// @decomp-flags /Os
// @decomp va=0x1407212c0 symbol=Rui_Destroy_1407212C0 status=cleaned name=Rui_Destroy subsys=client_entities
extern "C" DECOMP_NOINLINE void Rui_Destroy_1407212C0(u32 handle)
{
    const u32 index = handle & 0xfffu;
    Panel& panel = g_Panels_1646E4680[index];
    Queue* queue = panel.group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
    panel.state = 2;

    byte* command = static_cast<byte*>(Arena_Alloc_140437FB0(queue, 8));
    *reinterpret_cast<decltype(&ApplyDestroy_1407B4ED0)*>(command) = ApplyDestroy_1407B4ED0;
    u32 payload;
    _addcarry_u32(0, static_cast<u32>(reinterpret_cast<uintptr_t>(command)), sizeof(void*), &payload);
    const u32 padding = -payload & 7u;
    *reinterpret_cast<u32*>(command + padding + 12) = index;
    queue->block->used += padding + 16;
}
