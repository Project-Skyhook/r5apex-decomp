// Rendering: Arena node free helper.
#include "tier0/platform.h"

extern "C" u8 g_RenderArena_3f61b0[];
extern "C" void (*g_RenderFree_3f61b0)(void* arena, void* ptr);

// @decomp va=0x1403f61b0 symbol=Render_ArenaFreeNode status=cleaned name=sub_1403f61b0 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ArenaFreeNode(u8* self, u8* node)
{
    if ((u64)(node - self - 0x80) < 0x92740ULL)
    {
        struct SubObj { u64 pad; void (*freeFn)(void*, u8*); };
        SubObj* sub = (SubObj*)(self + 0x10);
        if (node)
            sub->freeFn(sub, node);
        return;
    }
    u8* hdr = node - 0x18;
    u8* prev = *(u8**)(hdr + 0x08);
    u8* next = *(u8**)(hdr + 0x10);
    *(u8**)(prev + 0x10) = next;
    *(u8**)(next + 0x08) = prev;
    u8* raw = hdr - *(u32*)hdr;
    if (raw)
        g_RenderFree_3f61b0(g_RenderArena_3f61b0, raw);
}
