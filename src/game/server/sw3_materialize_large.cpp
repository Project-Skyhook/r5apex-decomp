// Server CHealthKit helper: materialize health kit.
#include <intrin.h>
namespace HealthKit
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Kit
{
    char pad[0x58];
    short index;
    char gap[0xc8 - 0x5a];
    unsigned effects;
    char gap2[0x490 - 0xcc];
    void (*touch)(Kit*, void*);
};
extern bool CreatePhysics_140D66340(Kit*);
extern void EmitSound_14103EAB0(Kit*, const char*);
extern void Update_140D649B0(Kit*);
extern void Touch_140D66B00(Kit*, void*);
}
using namespace HealthKit;

// @decomp va=0x140d66ca0 symbol=MaterializeHealthKit status=cleaned name=CHealthKit::vfunc_304 subsys=server_and_world
extern "C" void MaterializeHealthKit(Kit* self)
{
    CreatePhysics_140D66340(self);
    if (static_cast<unsigned char>(self->effects >> 5) & 1)
    {
        EmitSound_14103EAB0(self, "Item.Materialize");
        if (self->effects & 32)
        {
            unsigned value = self->effects & ~32u;
            if (self->effects != value)
            {
                if (self->index != -1)
                    _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[self->index], 0x200);
                self->effects = value;
            }
        }
        _InterlockedAnd16(&gpGlobals_14D4EC368->edicts->flags[self->index], ~64);
        Update_140D649B0(self);
    }
    self->touch = Touch_140D66B00;
}
