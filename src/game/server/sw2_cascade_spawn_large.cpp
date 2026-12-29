// Server CCascadeLight cascade light spawn.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct CascadeLight;
struct Methods
{
    void* slots[24];
    void (*precache)(CascadeLight*);
};
struct CascadeLight
{
    Methods* methods;
    byte pad[0x58 - 8];
    short index;
    byte reserved[0x328 - 0x5a];
    byte collision[0xb28 - 0x328];
    bool enabled;
    bool startDisabled;

    template<class T>
    FORCEINLINE void Set(T& target, const T& value)
    {
        if (target != value)
        {
            if (index != -1)
                _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
            target = value;
        }
    }
};
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void Update_140D46650(CascadeLight*);
extern "C" void Finish_140CFA810(CascadeLight*);
}

// @decomp va=0x140d465a0 symbol=CascadeLightSpawn_140D465A0 status=cleaned name=CCascadeLight::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CascadeLightSpawn_140D465A0(CascadeLight* self)
{
    self->methods->precache(self);
    SetSolid_140B72690(self->collision, 0);
    if (self->startDisabled)
        self->Set(self->enabled, false);
    else
        self->Set(self->enabled, true);
    Update_140D46650(self);
    Finish_140CFA810(self);
}
