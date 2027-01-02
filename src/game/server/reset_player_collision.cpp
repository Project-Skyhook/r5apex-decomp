#include <cassert>
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <cfloat>
#include <cstring>
#include <intrin.h>

namespace
{
struct Globals
{
    byte reserved[16];
    float time;
    byte reserved2[100];
    short* dirtyFlags;
};
static_assert(offsetof(Globals, dirtyFlags) == 120, "network edict table offset");

extern "C" Globals* g_ServerGlobals_14D4EC368;
extern "C" u32 g_BoundsOffset_1423864AC;
extern "C" u32 g_MinOffset_142387D60;
extern "C" u32 g_MaxOffset_142387E38;
extern "C" void SetCollisionType_140B72690(byte*, int);
extern "C" void SetCollisionFlags_140B72A90(byte*, unsigned);
extern "C" void SetCollisionBounds_140B73330(void*, const Vector*, const Vector*);
extern "C" void ResetPlayerBounds_140BE1E40(byte*);
extern "C" void Player_ClearTarget_140BF3F80(byte*);

template <typename T>
static FORCEINLINE T Read(const byte* self, size_t offset)
{
    T value;
    std::memcpy(&value, self + offset, sizeof(value));
    return value;
}

template <>
FORCEINLINE float Read<float>(const byte* self, size_t offset)
{
    return *reinterpret_cast<const float*>(self + offset);
}

template <typename T>
static FORCEINLINE void Write(byte* self, size_t offset, T value)
{
    std::memcpy(self + offset, &value, sizeof(value));
}

static FORCEINLINE void Notify(byte* owner, size_t slot, byte* field)
{
    using Method = void (*)(byte*, byte*);
    Read<Method>(Read<byte*>(owner, 0), slot)(owner, field);
}

template <typename T>
static FORCEINLINE void SetField(byte* self, size_t component, size_t offset, T value)
{
    if (Read<T>(self, offset) != value)
    {
        Notify(self + component, 0, self + offset);
        Write(self, offset, value);
    }
}

static FORCEINLINE void Dirty(byte* self, Globals* globals)
{
    const s16 index = Read<s16>(self, 88);
    assert(index >= -1);
    if (index != -1)
        _InterlockedOr16(globals->dirtyFlags + index + 32, 0x200);
}

static FORCEINLINE void ClearTime(byte* self, size_t offset)
{
    if (Read<float>(self, offset) != 0.0f)
    {
        Dirty(self, g_ServerGlobals_14D4EC368);
        Write(self, offset, 0.0f);
    }
}
}

// @decomp va=0x140be8a60 symbol=ResetPlayerCollision_140BE8A60 status=cleaned name=ResetPlayerCollision subsys=server_and_world
extern "C" DECOMP_NOINLINE int ResetPlayerCollision_140BE8A60(byte* self)
{
    Write(self, 24040, Read<u32>(self, 112));
    SetCollisionType_140B72690(self + 808, 11);
    SetCollisionFlags_140B72A90(self + 808, Read<u32>(self, 848) | 0x10u);

    if (Read<float>(self, 1072) != 1.0f)
    {
        Notify(self, 1880, self + 1072);
        Write(self, 1072, 1.0f);
    }
    SetField<byte>(self, 23184, 23292, 1);
    SetField<byte>(self, 23184, 23300, 1);
    SetField<int>(self, 23184, 23676, 0);
    SetField<int>(self, 23184, 23680, -1);
    SetField<float>(self, 23184, 23660, -FLT_MAX);
    SetField<float>(self, 23184, 23664, -FLT_MAX);

    if (self[220])
    {
        Dirty(self, g_ServerGlobals_14D4EC368);
        self[220] = 0;
    }
    auto* globals = g_ServerGlobals_14D4EC368;
    const float time = globals->time;
    if (Read<float>(self, 5564) != time)
    {
        const s16 index = Read<s16>(self, 88);
        float updatedTime = time;
        assert(index >= -1);
        if (index != -1)
        {
            _InterlockedOr16(globals->dirtyFlags + index + 32, 0x200);
            updatedTime = globals->time;
        }
        Write(self, 5564, updatedTime);
    }

    ResetPlayerBounds_140BE1E40(self);
    SetField<float>(self, 23184, 23256, 0.0f);
    const int mode = Read<int>(self, 25216);
    // Modes other than 0 and 5 use the external bounds, as in ResetPlayerBounds.
    assert(mode == 0 || mode == 5 || Read<byte*>(self, 24328));
    const auto bounds = g_BoundsOffset_1423864AC;
    {
        const byte* mins;
        if (mode != 0 && mode != 5)
            mins = Read<byte*>(self, 24328) + g_MinOffset_142387D60 + bounds;
        else if ((static_cast<byte>(Read<u32>(self, 564) >> 1) & 1u))
            mins = self + 26132;
        else
            mins = self + 26108;

        const byte* maxs;
        if (mode != 0 && mode != 5)
            maxs = Read<byte*>(self, 24328) + g_MaxOffset_142387E38 + bounds;
        else if ((static_cast<byte>(Read<u32>(self, 564) >> 1) & 1u))
            maxs = self + 26144;
        else
            maxs = self + 26120;
        SetCollisionBounds_140B73330(self + 808, reinterpret_cast<const Vector*>(mins),
                                  reinterpret_cast<const Vector*>(maxs));
    }
    Player_ClearTarget_140BF3F80(self);

    SetField<byte>(self, 28352, 28364, 0);
    SetField<byte>(self, 28352, 28365, 0);
    SetField<byte>(self, 28352, 28366, 0);
    SetField<int>(self, 28352, 28384, 0);
    SetField<byte>(self, 28352, 28388, 0);
    SetField<float>(self, 28352, 28380, 0.0f);
    self[23668] = 0;
    ClearTime(self, 5560);
    ClearTime(self, 5556);
    std::memset(self + 25452, 0, 35);
    return 0;
}
