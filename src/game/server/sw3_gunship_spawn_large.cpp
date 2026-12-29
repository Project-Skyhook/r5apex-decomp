// Server CNPC_Gunship helper: spawn gunship.
#include <intrin.h>
namespace GunshipSpawn
{
struct Ship
{
    struct Methods
    {
        void* pad[223];
        void (*Changed)(Ship*, unsigned*);
        void* gap[73];
        void (*Init)(Ship*);
        void* gap2[87];
        void (*Precache)(Ship*);
    };
    Methods* methods;
    char pad[0x234 - 8];
    unsigned flags;
    char gap[0x5bf8 - 0x238];
    unsigned capabilities;
    char gap2[0x5c28 - 0x5bfc];
    void* controller;
};
extern void Configure_140F11590(void*, int);
extern void Spawn_140D2C9B0(Ship*);
extern void SetMoveType_140CFA4A0(Ship*, int, int);
extern void SetBounds_140CAD950(Ship*, float, float, float);
}
using namespace GunshipSpawn;

// @decomp va=0x140d70540 symbol=SpawnGunship status=cleaned name=CNPC_Gunship::vfunc_23 subsys=server_and_world
extern "C" void SpawnGunship(Ship* self)
{
    self->capabilities |= 0x200984;
    Configure_140F11590(self->controller, 2);
    unsigned flags = self->flags | 0x400;
    _ReadWriteBarrier();
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }
    self->methods->Precache(self);
    Spawn_140D2C9B0(self);
    SetMoveType_140CFA4A0(self, 4, 0);
    SetBounds_140CAD950(self, 128, 128, 800);
    self->methods->Init(self);
}
