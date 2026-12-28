// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"
namespace ClientSchedule
{
struct Timing { char pad[0x68]; float delay; };
struct Globals { char pad[0x10]; float time; };
struct Entity
{
    struct Methods
    {
        void* reserved[116];
        void (*schedule)(Entity*,float);
    } *methods;
};
extern Timing* timing_1422C83B8;
extern Globals* globals_14171F448;
}
using namespace ClientSchedule;

// @decomp va=0x1406de000 symbol=SetScheduledFloat_1406DE000 status=matched name=sub_1406de000 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetScheduledFloat_1406DE000(Entity* self, float value)
{
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(self) + 0xa38) = value;
    self->methods->schedule(self, timing_1422C83B8->delay + globals_14171F448->time);
}

// @decomp va=0x1406de0d0 symbol=SetScheduledFloat_1406DE0D0 status=matched name=sub_1406de0d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetScheduledFloat_1406DE0D0(Entity* self, float value)
{
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(self) + 0xa58) = value;
    self->methods->schedule(self, timing_1422C83B8->delay + globals_14171F448->time);
}

// @decomp va=0x1406de100 symbol=SetScheduledFloat_1406DE100 status=matched name=sub_1406de100 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetScheduledFloat_1406DE100(Entity* self, float value)
{
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(self) + 0xa20) = value;
    self->methods->schedule(self, timing_1422C83B8->delay + globals_14171F448->time);
}

// @decomp va=0x1406de1a0 symbol=SetScheduledFloat_1406DE1A0 status=matched name=sub_1406de1a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetScheduledFloat_1406DE1A0(Entity* self, float value)
{
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(self) + 0xa28) = value;
    self->methods->schedule(self, timing_1422C83B8->delay + globals_14171F448->time);
}

// @decomp va=0x1406de1d0 symbol=SetScheduledFloat_1406DE1D0 status=matched name=sub_1406de1d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetScheduledFloat_1406DE1D0(Entity* self, float value)
{
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(self) + 0xa2c) = value;
    self->methods->schedule(self, timing_1422C83B8->delay + globals_14171F448->time);
}

// @decomp va=0x1406de230 symbol=SetScheduledFloat_1406DE230 status=matched name=sub_1406de230 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetScheduledFloat_1406DE230(Entity* self, float value)
{
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(self) + 0xa34) = value;
    self->methods->schedule(self, timing_1422C83B8->delay + globals_14171F448->time);
}
