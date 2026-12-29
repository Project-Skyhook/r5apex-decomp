// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: ConstrainWeapon implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
}

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void StopMotion_140B5D750(byte*);
extern "C" void SetMoveType_140CFA4A0(byte*, int, int);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetFlags_140B72A90(byte*, int);

// @decomp va=0x140ffc740 symbol=ConstrainWeapon_140FFC740 status=cleaned name=ConstrainWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ConstrainWeapon_140FFC740(byte* self)
{
    if (Resolve(Field<u32>(self, 0x11f0)) || Field<int>(self, 0x1220))
        return Error_1408DDB70("Cannot constrain a carried weapon!");

    StopMotion_140B5D750(self);
    int flags = Field<int>(self, 0x5b4) | 1;
    if (Field<int>(self, 0x5b4) != flags)
    {
        MarkChanged(self);
        Field<int>(self, 0x5b4) = flags;
    }
    SetMoveType_140CFA4A0(self, 0, 0);
    SetSolid_140B72690(self + 0x328, 2);
    byte* collision = self + 0x328;
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) | 8);
}
