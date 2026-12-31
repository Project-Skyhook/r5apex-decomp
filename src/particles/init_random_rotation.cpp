#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ParticleRotation;
struct RotationMethods { void* reserved[0x188 / 8]; int (*GetField)(ParticleRotation*); };
struct ParticleRotation
{
    RotationMethods* methods;
    byte prefix[0x7c];
    float minimum;
    float maximum;
    byte padding[4];
    float bias;
    bool rotationMode;
};
extern "C" void InitRandRot_140AAF160(ParticleRotation*, int, float, float, float, void*, int, int, bool, float);

}

// @decomp va=0x140ab56c0 symbol=InitializeRandomRotation_140AB56C0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeRandomRotation_140AB56C0(ParticleRotation* self, void* particles, int start, int count)
{
    const int field = self->methods->GetField(self);
    unsigned stagedField;
    _addcarry_u32(0, field, 0, &stagedField);
    InitRandRot_140AAF160(self, static_cast<int>(stagedField), self->minimum, self->maximum, self->bias, particles, start, count, self->rotationMode, 0.0f);
}
