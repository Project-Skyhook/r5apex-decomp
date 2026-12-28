// Server-side tiny integer entity helpers.

#include "tier0/platform.h"
#include <intrin.h>

struct CEdictFlags_ST
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_ST
{
    u8 pad00[0x78];
    CEdictFlags_ST* m_pEdicts; // +0x78
};

struct CEntInfo_ST
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CGlobals_ST* g_pGlobals_ST;
extern "C" CEntInfo_ST g_EntList_ST[];
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);

static FORCEINLINE void MarkChanged_ST(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_ST->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE void* ResolveHandle_ST(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_ST* info = &g_EntList_ST[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

// @decomp va=0x140cfba90 symbol=Entity_SetColorPacked_cfba90 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetColorPacked_cfba90(u8* self, const u8* src)
{
    u32 c = *reinterpret_cast<const u32*>(src + 0x10);
    u8 r = static_cast<u8>(c);
    u8 g = static_cast<u8>(c >> 8);
    u8 b = static_cast<u8>(c >> 16);
    if (self[0xe0] != r)
    {
        MarkChanged_ST(self);
        self[0xe0] = r;
    }
    if (self[0xe1] != g)
    {
        MarkChanged_ST(self);
        self[0xe1] = g;
    }
    if (self[0xe2] != b)
    {
        MarkChanged_ST(self);
        self[0xe2] = b;
    }
}

// @decomp va=0x140c30530 symbol=Entity_SetColorRGB_c30530 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetColorRGB_c30530(u8* self, u8 r, u8 g, u8 b)
{
    if (self[0xe0] != r)
    {
        MarkChanged_ST(self);
        self[0xe0] = r;
    }
    if (self[0xe1] != g)
    {
        MarkChanged_ST(self);
        self[0xe1] = g;
    }
    if (self[0xe2] != b)
    {
        MarkChanged_ST(self);
        self[0xe2] = b;
    }
}

extern "C" u32 g_nEntTableCount_e216f0;
extern "C" u8 g_EntTable_e216f0[][0x1a80];

extern "C" const char g_szErrPrefix_dc71c0[];
extern "C" const char g_szErrRange_dc71c0[];
extern "C" const char g_szErrNonPos_dc71c0[];
extern "C" const char g_szErrTooFew_dc71c0[];
