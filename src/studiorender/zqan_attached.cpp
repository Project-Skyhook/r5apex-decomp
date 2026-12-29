#include "tier0/platform.h"
namespace
{
struct Slot { void* ptr; u32 serial; byte pad[20]; };
extern "C" Slot g_Slots_141F33F58[];
struct Entity { void (**methods)(Entity*); byte pad[0x1780]; u32 handle; };
}

// @decomp va=0x1407d1e50 symbol=TakeAttachedEntity_1407D1E50 status=cleaned name=TakeAttachedEntity subsys=animation
extern "C" DECOMP_NOINLINE void* TakeAttachedEntity_1407D1E50(Entity* self)
{
    u32 h = self->handle;
    void* result;
    if (h != 0xffffffffu && g_Slots_141F33F58[u16(h)].serial == (h >> 16))
    {
        result = g_Slots_141F33F58[u16(h)].ptr;
    }
    else
        result = nullptr;
    self->methods[0x4c0 / 8](self);
    return result;
}
