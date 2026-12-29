// Server CTriggerCamera spawn handler.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerCamera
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

struct Camera
{
    u8 base[0x484];
    float speed;
    u8 reserved[0xb3c - 0x488];
    float initialSpeed;
    float acceleration;
    float deceleration;
    int state;
};

extern "C" void Init_140CFA810(u8*);
extern "C" void SetMoveType_140CFA4A0(u8*, int, int);
extern "C" void SetSolid_140B72690(u8*, int);
}
using namespace ServerCamera;

// @decomp va=0x140e2bbe0 symbol=TriggerCamera_Spawn_140E2BBE0 status=cleaned name=CTriggerCamera::Spawn subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerCamera_Spawn_140E2BBE0(Camera* self)
{
    u8* camera = self->base;
    Init_140CFA810(camera);
    SetMoveType_140CFA4A0(camera, 9, 0);
    SetSolid_140B72690(camera + 0x328, 0);
    Set(camera, 0xe3, u8(0));
    Set(camera, 0xdd, u8(2));
    self->state = 0;
    self->initialSpeed = self->speed;
    if (self->acceleration == 0.0f)
        self->acceleration = 500.0f;
    if (self->deceleration == 0.0f)
        self->deceleration = 500.0f;
}
