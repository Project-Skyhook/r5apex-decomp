// @decomp-flags /fp:precise
// Server mode parsers for particle stop types and camera offset modes.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerModes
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

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern "C" void Warning_1408DDB70(const char*, ...);

struct Camera
{
    virtual void NetworkStateChanged(u8* field) = 0;
};

static FORCEINLINE void SetCameraFlag(u8* entity, size_t offset, u8 value)
{
    if (entity[offset] != value)
    {
        reinterpret_cast<Camera*>(entity + 0x6590)->NetworkStateChanged(entity + offset);
        entity[offset] = value;
    }
}
}
using namespace ServerModes;

// @decomp va=0x140d745e0 symbol=SetParticleStopType_140D745E0 status=cleaned name=SetParticleStopType subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetParticleStopType_140D745E0(u8* entity, const char* mode)
{
    if (!Compare_140466D30(mode, "normal"))
    {
        Set(entity, 0xb24, 0);
        return;
    }
    if (!Compare_140466D30(mode, "destroyImmediately"))
    {
        Set(entity, 0xb24, 1);
        return;
    }
    if (!Compare_140466D30(mode, "playEndcap"))
    {
        Set(entity, 0xb24, 2);
        return;
    }
    Warning_1408DDB70("Invalid stop type. Options are: \"normal\" (stops emission); \"destroyImmediately\" (stops emission and kills existing particles immediately); \"playEndcap\" (stops emission and play endcap). (default is \"playEndcap\".)");
}

// @decomp va=0x140dc4a60 symbol=SetCameraOffsetMode_140DC4A60 status=cleaned name=SetCameraOffsetMode subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetCameraOffsetMode_140DC4A60(u8* entity, const char* mode)
{
    if (!Compare_140466D30(mode, "scriptOffset"))
    {
        SetCameraFlag(entity, 0x65a7, 1);
        SetCameraFlag(entity, 0x65a8, 0);
        return;
    }
    if (!Compare_140466D30(mode, "scriptOffsetClientOnly"))
    {
        SetCameraFlag(entity, 0x65a7, 1);
        SetCameraFlag(entity, 0x65a8, 1);
        return;
    }
    if (!Compare_140466D30(mode, "convar"))
    {
        SetCameraFlag(entity, 0x65a7, 0);
        SetCameraFlag(entity, 0x65a8, 0);
        return;
    }
    Warning_1408DDB70("Invalid mode. Valid modes: scriptOffset, convar.\n");
}
