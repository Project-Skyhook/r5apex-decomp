#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntitySlot
{
    u8* entity;
    u32 serial;
    byte pad[20];
};

extern "C" EntitySlot g_ClientEntityList_141F33F58[];

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    EntitySlot& slot = g_ClientEntityList_141F33F58[static_cast<u16>(handle)];
    return slot.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? slot.entity : nullptr;
}
}

extern "C" int g_GameMode_142331238;
extern "C" void EntCallback_140620530(u8*);
extern "C" void UpdateMaxPair_71b5e0(s32*, int);

static FORCEINLINE void ReportOwner(u8* self, size_t handleOffset)
{
    EntCallback_140620530(self);
    u32 handle = *reinterpret_cast<u32*>(self + handleOffset);
    if (handle == ~0u)
        return;
    u8* owner = ResolveHandle(handle);
    if (owner && owner[0x7fc])
        return;
    s32 key = static_cast<s32>(handle);
    if (g_GameMode_142331238 != 0x14)
        UpdateMaxPair_71b5e0(&key, 2);
}

// @decomp va=0x1409e7c30 symbol=ClientReportOwner_1409E7C30 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientReportOwner_1409E7C30(u8* self)
{
    ReportOwner(self, 0x43c);
}

// @decomp va=0x140609c70 symbol=ClientReportEntityOwner_140609C70 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientReportEntityOwner_140609C70(u8* self)
{
    ReportOwner(self, 0x1788);
}
