// Server CSpotlightEnd spawn and linear or angular move completion helpers.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerMoveState
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

struct Vector { float x, y, z; };

extern "C" Vector g_zero_167215060;
extern "C" Vector g_zeroAngles_167215070;
extern "C" void SetSolid_140B72690(u8*, int);
extern "C" void SetMovement_140CFA4A0(u8*, int, int);
extern "C" void SetBounds_140B73330(u8*, const Vector*, const Vector*);
extern "C" void SetOrigin_140D02110(u8*, const Vector*);
extern "C" void SetVelocity_140D01D90(u8*, const Vector*);
extern "C" void SetAngles_140D02300(u8*, const Vector*);
extern "C" void SetAngularVelocity_140D026B0(u8*, const Vector*);
extern "C" void CancelThink_140B5D130(u8*);
}
using namespace ServerMoveState;

// @decomp va=0x140e0d870 symbol=SpotlightEnd_Spawn_140E0D870 status=cleaned name=CSpotlightEnd::Spawn subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpotlightEnd_Spawn_140E0D870(u8* entity)
{
    using Precache = void (*)(u8*);
    (*reinterpret_cast<Precache**>(entity))[0xc0 / 8](entity);
    Set(entity, 0xb10, 100.0f);
    SetSolid_140B72690(entity + 0x328, 0);
    SetMovement_140CFA4A0(entity, 0, 0);
    SetBounds_140B73330(entity + 0x328, &g_zero_167215060, &g_zero_167215060);
}

// @decomp va=0x140e108b0 symbol=FinishLinearOrAngularMove_140E108B0 status=cleaned name=FinishLinearOrAngularMove subsys=server_and_world
extern "C" DECOMP_NOINLINE void FinishLinearOrAngularMove_140E108B0(u8* entity)
{
    switch (*reinterpret_cast<int*>(entity + 0xb7c))
    {
    case 1:
        SetOrigin_140D02110(entity, reinterpret_cast<Vector*>(entity + 0xb64));
        SetVelocity_140D01D90(entity, &g_zero_167215060);
        *reinterpret_cast<float*>(entity + 0x43c) = -1.0f;
        CancelThink_140B5D130(entity);
        break;
    case 2:
        SetAngles_140D02300(entity, reinterpret_cast<Vector*>(entity + 0xb70));
        SetAngularVelocity_140D026B0(entity, &g_zeroAngles_167215070);
        *reinterpret_cast<float*>(entity + 0x43c) = -1.0f;
        CancelThink_140B5D130(entity);
        break;
    }
    Set(entity, 0xb7c, 0);
    using Callback = void (*)(u8*);
    Callback done = *reinterpret_cast<Callback*>(entity + 0x30);
    if (done)
        done(entity);
}
