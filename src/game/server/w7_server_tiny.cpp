// Server-side networked RGB render-color setter helpers.

#include "tier0/platform.h"
#include <intrin.h>

struct CEdictFlags
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobalVars
{
    u8 pad00[0x78];
    CEdictFlags* m_pEdicts; // +0x78
};

extern "C" CGlobalVars* g_pGlobals;

static FORCEINLINE void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals->m_pEdicts->m_Flags[idx], 0x200);
}

// Unpacks RGB channels from a variant payload at src+0x10 and updates entity render color (+0xE0..+0xE2).
// @decomp va=0x140cfba90 symbol=Entity_SetColorPacked status=cleaned name=CBaseEntity::SetColorPacked subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetColorPacked(u8* self, const u8* src)
{
    u32 c = *reinterpret_cast<const u32*>(src + 0x10);
    u8 r = static_cast<u8>(c);
    u8 g = static_cast<u8>(c >> 8);
    u8 b = static_cast<u8>(c >> 16);
    if (self[0xe0] != r)
    {
        MarkEdictChanged(self);
        self[0xe0] = r;
    }
    if (self[0xe1] != g)
    {
        MarkEdictChanged(self);
        self[0xe1] = g;
    }
    if (self[0xe2] != b)
    {
        MarkEdictChanged(self);
        self[0xe2] = b;
    }
}

// Updates entity RGB render color bytes at +0xE0..+0xE2, marking the edict dirty per modified channel.
// @decomp va=0x140c30530 symbol=Entity_SetColorRGB status=cleaned name=CBaseEntity::SetColorRGB subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetColorRGB(u8* self, u8 r, u8 g, u8 b)
{
    if (self[0xe0] != r)
    {
        MarkEdictChanged(self);
        self[0xe0] = r;
    }
    if (self[0xe1] != g)
    {
        MarkEdictChanged(self);
        self[0xe1] = g;
    }
    if (self[0xe2] != b)
    {
        MarkEdictChanged(self);
        self[0xe2] = b;
    }
}
