// @decomp-flags /fp:precise
// Server entity motion reset and leech action start/end handlers.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerActions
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


extern "C" const char* g_actions_14131AF90[];
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" const Vector g_default_167215060;
extern "C" const Vector g_default_167215070;
extern "C" void ResetVector_140D025E0(u8*, const Vector*);
extern "C" void ResetVector_140D026B0(u8*, const Vector*);
extern "C" void Think_140C214D0(u8*);
extern "C" void Think_140C21110(u8*);
extern "C" void SetNextThink_140B5CEC0(u8*, float, const char*);
struct Settings
{
    u8 reserved[0x68];
    float delay;
};
extern "C" Settings* g_settings_1427BCCB8;
}
using namespace ServerActions;

// @decomp va=0x140c22b90 symbol=ResetEntityMotion_140C22B90 status=cleaned name=ResetEntityMotion_140C22B90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetEntityMotion_140C22B90(u8* entity)
{
    ResetVector_140D025E0(entity, &g_default_167215060);
    Set(entity, 0x14dc, 0);
    if (*reinterpret_cast<int*>(entity + 0x158c) == 0)
    {
        auto& think = *reinterpret_cast<void (**)(u8*)>(entity + 0x38);
        if (entity[0x5dc])
        {
            think = Think_140C214D0;
            SetNextThink_140B5CEC0(entity, g_settings_1427BCCB8->delay + g_entityList->time + 1.0f, nullptr);
        }
        else
        {
            think = Think_140C21110;
            SetNextThink_140B5CEC0(entity, -1.0f, nullptr);
        }
    }
}

// @decomp va=0x140c22c50 symbol=ResetEntityMotion_140C22C50 status=cleaned name=ResetEntityMotion_140C22C50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetEntityMotion_140C22C50(u8* entity)
{
    ResetVector_140D026B0(entity, &g_default_167215070);
    Set(entity, 0x158c, 0);
    if (*reinterpret_cast<int*>(entity + 0x14dc) == 0)
    {
        auto& think = *reinterpret_cast<void (**)(u8*)>(entity + 0x38);
        if (entity[0x5dc])
        {
            think = Think_140C214D0;
            SetNextThink_140B5CEC0(entity, g_settings_1427BCCB8->delay + g_entityList->time + 1.0f, nullptr);
        }
        else
        {
            think = Think_140C21110;
            SetNextThink_140B5CEC0(entity, -1.0f, nullptr);
        }
    }
}

// @decomp va=0x140cd7e70 symbol=BeginLeech_140CD7E70 status=cleaned name=BeginLeech subsys=server_and_world
extern "C" DECOMP_NOINLINE void BeginLeech_140CD7E70(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    if (action == 6)
    {
        NetworkStateChanged(entity);
        action = 7;
    }
    else if (action != 0)
        Warn_1408DDB70("Already performing a context action: %s", g_actions_14131AF90[action]);
    else
    {
        NetworkStateChanged(entity);
        action = 4;
    }
}

// @decomp va=0x140cd7f10 symbol=EndLeech_140CD7F10 status=cleaned name=EndLeech subsys=server_and_world
extern "C" DECOMP_NOINLINE void EndLeech_140CD7F10(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    if (action == 7)
    {
        NetworkStateChanged(entity);
        action = 6;
    }
    else if (action != 4)
        Warn_1408DDB70("Not currently leeching: %s", g_actions_14131AF90[action]);
    else
    {
        NetworkStateChanged(entity);
        action = 0;
    }
}
