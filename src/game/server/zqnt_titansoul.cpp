// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[0x2f8 / 8];
        bool (*IsTitanSoul)(Entity*);
        void* gap[(0x480 - 0x300) / 8];
        Entity* (*GetTitanSoul)(Entity*);
        void* gap2[(0xbb0 - 0x488) / 8];
        void (*SoulChanged)(Entity*, void*);
    }* methods;
    unsigned handle;
    byte pad[0x58 - 12];
    short index;
    byte gap[0xd00 - 0x5a];
    unsigned titan;
    byte gap2[0x1770 - 0xd04];
    unsigned soul;
};

struct Slot
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct Flags { byte pad[0x40]; short entries[0x10000]; };
struct Globals { byte pad[0x78]; Flags* flags; };

extern "C" Slot g_slots_14241F1A8[];
extern "C" Globals* g_globals_14D4EC368;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void SetTitan_140D0FDF0(unsigned*, Entity*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
}

// @decomp va=0x140cd7c80 symbol=SetTitanSoul_140CD7C80 status=cleaned name=SetTitanSoul subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTitanSoul_140CD7C80(Entity* self, Entity* soul)
{
    self = (Entity*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self));
    if (soul && !soul->methods->IsTitanSoul(soul))
    {
        Error_1408DDB70("titanSoul is not a titan soul.");
        return;
    }

    Entity* old = self->methods->GetTitanSoul(self);
    if (soul)
    {
        if (old)
        {
            Error_1408DDB70("Titan already has a soul.");
            return;
        }
        if (Entity* owner = Resolve(soul->titan))
            SetTitanSoul_140CD7C80(owner, nullptr);
    }
    else
    {
        if (!old)
            return;
        if (Resolve(old->titan))
        {
            if (old->index != -1)
                _InterlockedOr16(&g_globals_14D4EC368->flags->entries[old->index], 0x200);
            old->titan = 0xffffffff;
        }
    }

    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(Resolve(self->soul)), &address);
    Entity* current = reinterpret_cast<Entity*>(address);
    if (current != soul)
    {
        self->methods->SoulChanged(self, &self->soul);
        if (soul)
            self->soul = soul->handle;
        else
            self->soul = 0xffffffff;
    }
    if (soul)
        SetTitan_140D0FDF0(&soul->titan, self);
}
