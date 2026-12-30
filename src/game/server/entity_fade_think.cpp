// @decomp-flags /fp:precise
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

extern "C" EntityList* g_entityList_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if (static_cast<short>(index) != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + static_cast<short>(index) + 32, 0x200);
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

extern "C" void SetNextThink_140B5CEC0(u8*, float, const char*);
extern "C" void Remove_140E37010(void*);
}
using namespace ServerFadeState;

// @decomp va=0x140d04200 symbol=FadeThink_140D04200 status=cleaned name=FadeThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void FadeThink_140D04200(u8* __restrict entity)
{
    float delta = g_entityList_14D4EC368->frameTime;
    delta = delta > 0.1f ? 0.1f : delta;
    Set(entity, 0xdd, byte(2));
    float amount = delta * 256.0f;
    float speed = float(int(amount < 1.0f ? 1.0f : amount));
    float value = entity[0xe3];
    float diff = 0.0f - value;
    if (diff > speed)
        value += speed;
    else if (diff < -speed)
        value -= speed;
    else
        value = 0.0f;
    Set(entity, 0xe3, byte(value));
    u64 address;
    _addcarry_u64(0, 0, u64(entity + 0x40), &address);
    void* instance = reinterpret_cast<void*>(address);
    if (!entity[0xe3])
        return Remove_140E37010(instance);
    SetNextThink_140B5CEC0(entity, g_entityList_14D4EC368->time, nullptr);
}
