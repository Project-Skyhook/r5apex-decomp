// @decomp-flags /volatile:iso
// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>

namespace DropshipSpawn
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern "C" Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Ship
{
    struct Methods
    {
        void* pad[297];
        void (*Init)(Ship*);
        void* gap[87];
        void (*Precache)(Ship*);
        void* gap2[14];
        int (*GetIndex)(Ship*, int);
    };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0x328 - 0x5a];
    Collision collision;
    char gap2[0x5ac - 0x354];
    int target;
    char gap3[0x6a80 - 0x5b0];
    int state;
    char gap4[8];
    unsigned char active;
    int id;

    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

struct Record { char data[0xb8]; };
extern "C" Record g_Records_165C4EF30[];
extern "C" void SetSolidFlags_140B72A90(Collision*, unsigned);
extern "C" void Spawn_140D2C9B0(Ship*);
extern "C" void SetBounds_140CAD950(Ship*, float, float, float);
extern "C" void Apply_140EC7720(Ship*, Record*);

inline void RemoveSolidFlags(Collision* collision, unsigned flags)
{
    SetSolidFlags_140B72A90(collision, collision->flags & ~flags);
}
}
using namespace DropshipSpawn;

// @decomp va=0x140d70140 size=267 symbol=SpawnDropship status=cleaned name=CNPC_Dropship::vfunc_23 subsys=server_and_world
extern "C" void SpawnDropship(Ship* self)
{
    self->methods->Precache(self);
    Spawn_140D2C9B0(self);
    RemoveSolidFlags(&self->collision, 16);
    SetBounds_140CAD950(self, 128, 128, 256);
    if (self->active != 1)
    {
        self->Changed();
        self->active = true;
    }
    self->methods->Init(self);

    // Reset the ship ID before querying its new record.
    _ReadBarrier();
    static_cast<volatile Ship*>(self)->id = -1;
    int id = static_cast<volatile Ship*>(self)->methods->GetIndex(self, 1);
    Record* record = &g_Records_165C4EF30[id];
    if (record)
        Apply_140EC7720(self, record);

    self->state = 0;
    _ReadWriteBarrier();
    if (self->target != -1)
    {
        self->Changed();
        self->target = -1;
    }
}
