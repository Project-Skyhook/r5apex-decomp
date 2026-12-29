// Server CHealthKit respawn handler.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct HealthKit
{
    struct Methods
    {
        void* pad[174];
        void (*DestroyPhysics)(HealthKit*);
    }* methods;
    u8 pad[0x320];
    u8 collision[0x28];
    unsigned solidFlags;
    u8 gap[0x13c];
    void* touch;
};

struct Vector
{
    float x, y, z;
};

extern "C" void AddEffects_140B59DB0(HealthKit*, int);
extern "C" void SetMoveType_140CFA4A0(HealthKit*, int, int);
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void SetSolidFlags_140B72A90(void*, unsigned);
extern "C" void DropToFloor_140E36C90(HealthKit*, int, Vector);
}

// @decomp va=0x140d66bf0 symbol=HealthKit_Respawn_140D66BF0 status=cleaned name=CHealthKit::Respawn subsys=server_and_world
extern "C" DECOMP_NOINLINE HealthKit* HealthKit_Respawn_140D66BF0(HealthKit* self)
{
    self->touch = nullptr;
    AddEffects_140B59DB0(self, 0x20);
    self->methods->DestroyPhysics(self);
    SetMoveType_140CFA4A0(self, 0, 0);
    SetSolid_140B72690(self->collision, 2);
    SetSolidFlags_140B72A90(self->collision, self->solidFlags | 8);
    Vector up = {0.0f, 0.0f, 1.0f};
    DropToFloor_140E36C90(self, 0x200420b, up);
    return self;
}
