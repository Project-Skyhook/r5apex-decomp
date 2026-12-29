// Server CTriggerPlayerMovement and CTriggerNoZipline spawn handlers.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerTrigger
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

extern "C" void Init_140CFA810(u8*);
extern "C" void InitTrigger_140E271F0(u8*);
extern "C" void Refresh_140D649B0(u8*);
extern "C" void SetSolidFlags_140B72A90(u8*, int);
}
using namespace ServerTrigger;

// @decomp va=0x140e311c0 symbol=TriggerPlayerMovement_Spawn_140E311C0 status=cleaned name=CTriggerPlayerMovement::Spawn subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerPlayerMovement_Spawn_140E311C0(u8* trigger)
{
    Init_140CFA810(trigger);
    InitTrigger_140E271F0(trigger);
    if (*reinterpret_cast<int*>(trigger + 0x5b4) & 0x1800)
    {
        Set(trigger, 0xca8, u8(1));
        int flags = *reinterpret_cast<int*>(trigger + 0xc8);
        if (flags & 0x20)
        {
            int next = flags & ~0x20;
            if (flags != next)
            {
                NetworkStateChanged(trigger);
                *reinterpret_cast<int*>(trigger + 0xc8) = next;
            }
        }
        short index = *reinterpret_cast<short*>(trigger + 0x58);
        _InterlockedAnd16(g_entityList->flags + index + 32, short(~0x40));
        Refresh_140D649B0(trigger);
    }
}

// @decomp va=0x140e31930 symbol=TriggerNoZipline_Spawn_140E31930 status=cleaned name=CTriggerNoZipline::Spawn subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerNoZipline_Spawn_140E31930(u8* trigger)
{
    Init_140CFA810(trigger);
    trigger[0xca9] = 1;
    trigger[0xcaa] = 0;
    u64& mask = *reinterpret_cast<u64*>(trigger + 0xcb0);
    if (mask != 0x7f9e4)
    {
        using Changed = void (*)(u8*, u64*);
        (*reinterpret_cast<Changed**>(trigger))[0x8e0 / 8](trigger, &mask);
        mask = 0x7f9e4;
    }
    InitTrigger_140E271F0(trigger);
    Set(trigger, 0xca8, u8(1));
    u8* collision = trigger + 0x328;
    SetSolidFlags_140B72A90(collision, *reinterpret_cast<int*>(collision + 0x28) & ~4);
    Set(trigger, 0x3a4, 21);
}
