// @decomp-flags /volatile:iso
// Particle slot owner initialization routine
#include "tier0/platform.h"
#include <utility>

extern "C" const u8 g_slotOwnerTable_1414D9E88[];
extern "C" const u8 g_slotTable_1414D89C0[];
extern "C" void InitSlotOwnerBase_140CE3770(void*, int);

namespace
{
struct Slot
{
    const u8* table;
    u32 reserved;
    int handle;
};

struct SlotOwner
{
    const u8* table;
    u8 base[0xb08];
    Slot slots[128];
};

template<size_t... I>
static FORCEINLINE void InitializeSlots(volatile Slot* slots, std::index_sequence<I...>*)
{
    int unused[] = { (slots[I].table = g_slotTable_1414D89C0, slots[I].handle = -1, 0)... };
}
}

// @decomp va=0x140bc3ae0 symbol=ParticleSlotOwner_Init status=cleaned name=ParticleSlotOwner_Init subsys=particles
extern "C" DECOMP_NOINLINE SlotOwner* ParticleSlotOwner_Init(SlotOwner* self)
{
    InitSlotOwnerBase_140CE3770(self, 0);
    self->table = g_slotOwnerTable_1414D9E88;
    InitializeSlots(self->slots, static_cast<std::make_index_sequence<128>*>(nullptr));
    return self;
}
