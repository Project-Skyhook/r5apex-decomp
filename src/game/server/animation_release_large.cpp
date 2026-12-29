// Server animating entity animation state release helper.
// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerAnimationRelease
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

struct Entry { int type; u8 reserved[12]; };
extern "C" Entry g_entries_14D4EB700[];
extern "C" void Release_140CBE870(u8*);
extern "C" void Invalidate_140B5DFD0(u8*, int);
extern "C" void Finish_140B447C0(u8*);
}
using namespace ServerAnimationRelease;

// @decomp va=0x140cc9420 symbol=ReleaseAnimationState_140CC9420 status=cleaned name=ReleaseAnimationState subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReleaseAnimationState_140CC9420(u8* entity)
{
    Set(entity, 0xdc0, u8(0));
    u8*& animation = *reinterpret_cast<u8**>(entity + 0xdd0);
    u8* value = animation;
    if (value)
    {
        if (!value[0x32c])
        {
            volatile short& references = *reinterpret_cast<volatile short*>(value + 0x32e);
            int index = *reinterpret_cast<int*>(value + 0x320);
            short remaining = references - 1;
            references = remaining;
            if (g_entries_14D4EB700[index].type != 0xa000080 && remaining <= 0)
                Release_140CBE870(value);
        }
        animation = nullptr;
        *reinterpret_cast<int*>(entity + 0xdd8) = 0;
    }
    Invalidate_140B5DFD0(entity, 8);
    Finish_140B447C0(entity);
}
