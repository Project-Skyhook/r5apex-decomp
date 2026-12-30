#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<class T> static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}

extern "C" void BaseSpawn_140E97BD0(byte*);
extern "C" void CAI_ThinkAllBehaviors_AT(byte*);
extern "C" void CBaseAnimating_SetModel_140B61AB0(byte*, const char*);
extern "C" void SetCollisionType_140B72690(void*, int);
extern "C" void SetCollisionFlags_140B72A90(void*, int);

static FORCEINLINE const char* Model(byte* p)
{
    const char* model = Field<const char*>(p, 0x68);
    return model ? model : "";
}

static FORCEINLINE void InitCollision(byte* p)
{
    SetCollisionType_140B72690(p + 0x328, 11);
    SetCollisionFlags_140B72A90(p + 0x328, Field<int>(p, 0x350) | 0x10);
}

extern "C" s32 PrecacheModelByName_140CFDCC0(const char*);
extern "C" void SetMovement_140CFA4A0(byte*, int, int);
extern "C" void Entity_ResetAllSlots_140CDF910(byte*);
}

// @decomp va=0x14102cd90 size=272 symbol=Marvin_Spawn_14102CD90 status=cleaned name=CNPC_Marvin::Spawn subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Marvin_Spawn_14102CD90(byte* p)
{
    BaseSpawn_140E97BD0(p);
    PrecacheModelByName_140CFDCC0(Model(p));
    CAI_ThinkAllBehaviors_AT(p);
    CBaseAnimating_SetModel_140B61AB0(p, Model(p));
    InitCollision(p);
    Field<float>(p, 0x15f8) = 0.02f;
    Field<int>(p, 0x5a6c) = 0;
    byte flags = byte(Field<unsigned>(p, 0x5b4) >> 4);
    auto& capabilities = Field<unsigned>(p, 0x5bf8);
    capabilities = 0x40000;
    if (!(flags & 1))
        capabilities |= 0x200400;
    SetMovement_140CFA4A0(p, 3, 0);
    Field<float>(p, 0x15fc) = 0.f;
    Field<float>(p, 0x1600) = 0.f;
    _ReadWriteBarrier();
    Field<float>(p, 0x1604) = 55.0f;
    Field<s64>(p, 0x6740) = -1;
    Entity_ResetAllSlots_140CDF910(p);
    capabilities &= ~0x80000;
    capabilities |= 0x81;
    using Method = void (*)(byte*);
    Field<Method>(Field<byte*>(p, 0), 0xc08)(p);
    Field<unsigned>(Field<byte*>(p, 0x5c28), 0x158) |= 1;
}
