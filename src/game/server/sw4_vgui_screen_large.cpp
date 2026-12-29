// Server CVGuiScreen helper: spawn v gui screen.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerScreen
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

extern EntityList* list_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(list_14D4EC368->flags + (short)index + 32, 0x200);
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

static FORCEINLINE void Change(unsigned* flags, u32 value)
{
    if (*flags != value)
    {
        auto self = reinterpret_cast<byte*>(flags) - 0x234;
        using Notify = void (*)(byte*, u32*);
        (*reinterpret_cast<Notify**>(self))[223](self, flags);
        *flags = value;
    }
}

extern void SetSolid_140B72690(void*, int);
extern void SetSolidFlags_140B72A90(void*, int);
extern void SetActualSize_140E3FF50(byte*, float, float);
}
using namespace ServerScreen;

// @decomp va=0x140e3fb30 symbol=SpawnVGuiScreen_140E3FB30 status=cleaned name=CVGuiScreen::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnVGuiScreen_140E3FB30(u8* self)
{
    using Precache = void (*)(u8*);
    (*reinterpret_cast<Precache**>(self))[24](self);
    Set(self, 0xb28, 0);
    SetSolid_140B72690(self + 0x328, 3);
    SetSolidFlags_140B72A90(self + 0x328, *reinterpret_cast<int*>(self + 0x350) | 4);
    SetActualSize_140E3FF50(self, *reinterpret_cast<float*>(self + 0xb1c), *reinterpret_cast<float*>(self + 0xb20));
    Set(self, 0xb30, 1);
    Set(self, 0x4a4, u8(0));
    auto flags = reinterpret_cast<unsigned*>(self + 0x234);
    Change(flags, *flags & ~0x800u);
    Set(self, 0x4a8, 0);
    Change(flags, *flags | 0x8000u);
    if (!self[0xb18])
        Set(self, 0xb30, *reinterpret_cast<unsigned*>(self + 0xb30) & ~8u);
    else
        Set(self, 0xb30, *reinterpret_cast<unsigned*>(self + 0xb30) | 8u);
}
