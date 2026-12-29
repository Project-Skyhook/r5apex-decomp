// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CNPC_Titan::TitanStartTask implementation.
#include "tier0/platform.h"
#include <cmath>
#include <intrin.h>

namespace
{
struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Angles { float pitch, yaw, roll; };

template<typename T>
FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
}

extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" void SetActivity_140E96BC0(byte*, int, byte*, byte*, byte*);
extern "C" float GetYaw_140C40E80(byte*);
extern "C" float Floor_141201848(float);
extern "C" float AngleDiff_14042FF30(float, float);
extern "C" void Complete_140E9A020(byte*);
extern "C" void ContinueTurn_140ED5AE0(byte*);
extern "C" void BaseStart_140EF3320(byte*, int*);

// @decomp va=0x14102e6a0 symbol=TitanStartTask_14102E6A0 status=cleaned name=CNPC_Titan::TitanStartTask subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TitanStartTask_14102E6A0(byte* self, int* task)
{
    switch (*task)
    {
    case 0x89:
    {
        byte*& model = Field<byte*>(self, 0xfd8);
        if (!model && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        _ReadWriteBarrier();
        if (model && Field<void*>(model, 8))
        {
            Field<int>(self, 0x5ab0) = 0x198;
            SetActivity_140E96BC0(self, 0x198, self + 0x5ab4, self + 0x5ab8, self + 0x5abc);
        }
        return;
    }
    case 0x88:
    {
        float target = GetYaw_140C40E80(self + 0x6ac8);
        Field<float>(Field<byte*>(self, 0x5c48), 0x9c) = target;
        byte* motor = Field<byte*>(self, 0x5c48);
        Angles angles = Field<Angles>(Field<byte*>(motor, 8), 0x560);
        float turns = angles.yaw / 360.f;
        float yaw = (turns - Floor_141201848(turns)) * 360.f;
        float diff = AngleDiff_14042FF30(Field<float>(motor, 0x9c), yaw);
        if (float(fabs(double(diff))) <= 15.f)
            Complete_140E9A020(self);
        else
            ContinueTurn_140ED5AE0(self);
        return;
    }
    case 0x3f:
    {
        using GetTarget = byte*(*)(byte*);
        byte* target = Field<GetTarget*>(self, 0)[0x3f8 / 8](self);
        Field<int>(self, 0x6ac0) = target ? Field<int>(target, 8) : -1;
        BaseStart_140EF3320(self, task);
        Field<int>(self, 0x6ac0) = -1;
        return;
    }
    case 12:
        Field<int>(self, 0x5cd8) &= ~0x200;
        break;
    }
    BaseStart_140EF3320(self, task);
}
