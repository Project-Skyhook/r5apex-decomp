// Zipline endpoint entity spawn and zipline link binding.
#include <emmintrin.h>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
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

struct Globals
{
    byte pad[0x78];
    short* flags;
};
}

extern "C" EntityEntry g_Entries_14241F1A8[];
extern "C" Globals* g_Globals_14D4EC368;
extern "C" byte* g_EntityLinks_14D4ECEF8;
extern "C" void BaseSpawn_140CFA810(byte*);
extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" void UpdateBounds_140B75090(byte*);
extern "C" void UpdateCollision_140B74D70(byte*);

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[_mm_cvtsi128_si64(_mm_cvtsi64_si128(handle & 65535))];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

static FORCEINLINE u32& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<u32*>(self + offset);
}

// @decomp va=0x140fd15b0 symbol=ZiplineEndSpawn_140FD15B0 status=cleaned name=CZiplineEnd::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ZiplineEndSpawn_140FD15B0(byte* self)
{
    BaseSpawn_140CFA810(self);
    SetFlags_140B72A90(self + 0x328, Field(self, 0x350) | 0x4000);
    UpdateBounds_140B75090(self + 0x328);
    UpdateCollision_140B74D70(self + 0x328);
    u32 link = Field(self, 0xac4);
    while (link != 0x3fff)
    {
        size_t slot = byte(link);
        size_t group = link >> 8;
        byte* page = reinterpret_cast<byte*>(Resolve(Field(g_EntityLinks_14D4ECEF8, 0xb80 + group * 4)));
        if (page)
        {
            Entity* entity = Resolve(Field(page, 0xf14 + slot * 4));
            using IsZipline = bool (*)(Entity*);
            if (entity && static_cast<IsZipline*>(entity->methods)[0x310 / 8](entity))
            {
                if (Resolve(Field(self, 0xb18)) != entity)
                {
                    MarkChanged(self);
                    Field(self, 0xb18) = entity->handle;
                }
                return;
            }
        }
        byte* next = reinterpret_cast<byte*>(Resolve(Field(g_EntityLinks_14D4ECEF8, 0xb80 + group * 4)));
        if (!next)
            return;
        link = Field(next, 0xb14 + _mm_cvtsi128_si64(_mm_cvtsi64_si128(slot)) * 4);
    }
}
