// @decomp-flags /GA
#include "game/server/entity_slot_handle.h"
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"

namespace
{
extern "C" byte g_MovieDisplayMethods_141520F88[];
extern "C" void UTIL_Remove_140e37010(void*);
extern "C" void Destroy_140CE49C0(byte*);
extern "C" void FreeSized_1401B3280(void*, size_t);
}

// @decomp va=0x140d6bab0 symbol=DestroyMovieDisplay_140D6BAB0 status=cleaned name=DestroyMovieDisplay subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* DestroyMovieDisplay_140D6BAB0(byte* self, unsigned flags)
{
    *reinterpret_cast<void**>(self) = g_MovieDisplayMethods_141520F88;
    u32 handleBits;
    _addcarry_u32(0, *reinterpret_cast<u32*>(self + 0xd14), 0, &handleBits);
    const ServerHandles::SlotHandle handle{handleBits};
    if (auto* child = handle.Resolve<false>())
        UTIL_Remove_140e37010(child + 0x40);
    Destroy_140CE49C0(PointerOps::ThroughCarry(self));

    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->FreeImpl(self);
        }
        else
            FreeSized_1401B3280(self, 0xd20);
    }
    return self;
}
