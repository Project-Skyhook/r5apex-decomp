// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace {
struct TimedEntity { const void* const* methods; };
struct ClientClock { u8 pad[0x10]; float time; };
struct Timing { u8 pad[0x68]; float delay; };
using Schedule = void (*)(TimedEntity*, float);
}

extern "C" Timing* g_Timing_1422C83B8;
extern "C" ClientClock* g_Clock_14171F448;

// @decomp va=0x1406de200 symbol=Client_UpdateTimedField_6DE200 status=matched name=sub_1406de200 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_UpdateTimedField_6DE200(TimedEntity* self, u8 value)
{
    *reinterpret_cast<u8*>(reinterpret_cast<u8*>(self) + 0xa30) = value;
    reinterpret_cast<Schedule>(self->methods[116])(self, g_Timing_1422C83B8->delay + g_Clock_14171F448->time);
}

// @decomp va=0x1406de4b0 symbol=Client_UpdateTimedField_6DE4B0 status=matched name=sub_1406de4b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_UpdateTimedField_6DE4B0(TimedEntity* self, int value)
{
    *reinterpret_cast<int*>(reinterpret_cast<u8*>(self) + 0xa4c) = value;
    reinterpret_cast<Schedule>(self->methods[116])(self, g_Timing_1422C83B8->delay + g_Clock_14171F448->time);
}

// @decomp va=0x1406de4e0 symbol=Client_UpdateTimedField_6DE4E0 status=matched name=sub_1406de4e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_UpdateTimedField_6DE4E0(TimedEntity* self, int value)
{
    *reinterpret_cast<int*>(reinterpret_cast<u8*>(self) + 0xa54) = value;
    reinterpret_cast<Schedule>(self->methods[116])(self, g_Timing_1422C83B8->delay + g_Clock_14171F448->time);
}
