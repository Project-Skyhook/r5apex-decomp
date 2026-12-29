// @decomp-flags /std:c++17
#include "tier0/platform.h"
#include <utility>

// ---------------------------------------------------------------------------
// Source Engine client entity helper: initializes slot-backed entity state.
// ---------------------------------------------------------------------------

namespace ClientSlots
{
struct Slot { int value; volatile int handle; };
struct Entity
{
    void* primary;
    void* reserved;
    void* interfaces[4];
    u8 gap[0x9d0];
    Slot slots[129];
};
template<size_t... I>
FORCEINLINE void ClearHandles(Entity* self, std::index_sequence<I...>*)
{
    ((self->slots[I].handle = -1), ...);
}
}
using namespace ClientSlots;
extern "C" void BaseCtor_1406161B0(Entity*);
extern "C" void* Table_141446568[];
extern "C" void* Table_141445EF0[];
extern "C" void* Table_14144AD60[];
extern "C" void* Table_14144ABB0[];
extern "C" void* Table_14144CC48[];

// @decomp va=0x140839f40 symbol=ClientSlotEntity_Init status=cleaned name=ClientSlotEntity_Init subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* ClientSlotEntity_Init(Entity* self)
{
    BaseCtor_1406161B0(self);
    self->primary = Table_141446568;
    self->interfaces[0] = Table_141445EF0;
    self->interfaces[1] = Table_14144AD60;
    self->interfaces[2] = Table_14144ABB0;
    self->interfaces[3] = Table_14144CC48;
    ClearHandles(self, static_cast<std::make_index_sequence<129>*>(nullptr));
    return self;
}
