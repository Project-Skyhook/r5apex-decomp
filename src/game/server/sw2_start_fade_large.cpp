// Server start fade.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerFadeState
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x1c];
    float frameTime;
    u8 gap[12];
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

extern "C" void SetNextThink_140B5CEC0(u8*, float, const char*);
extern "C" void SetAngularVelocity_140D026B0(u8*, const Vector*);
extern "C" void SetCollisionFlags_140B72A90(u8*, int);
extern "C" void FadeThink_140D04200(u8*);
extern "C" Vector g_zeroAngles_167215070;
}
using namespace ServerFadeState;

// @decomp va=0x140d03ee0 symbol=StartFade_140D03EE0 status=cleaned name=StartFade subsys=server_and_world
extern "C" DECOMP_NOINLINE void StartFade_140D03EE0(u8* entity, float delay, bool nonSolid)
{
    *reinterpret_cast<void (**)(u8*)>(entity + 0x38) = FadeThink_140D04200;
    SetNextThink_140B5CEC0(entity, delay + g_entityList->time, nullptr);
    Set(entity, 0xe3, byte(255));
    Set(entity, 0xdd, byte(0));
    if (nonSolid)
    {
        u8* collision = entity + 0x328;
        SetCollisionFlags_140B72A90(collision, *reinterpret_cast<int*>(collision + 0x28) | 4);
        SetAngularVelocity_140D026B0(entity, &g_zeroAngles_167215070);
    }
}
