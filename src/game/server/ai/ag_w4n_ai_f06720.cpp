// @decomp-flags /fp:precise
// Server AI: resolve owner handle or return fallback world entity.
#include "tier0/platform.h"

namespace AgW4nAiF06720
{
struct EntInfo
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8  pad10[0x20];
};
static_assert(sizeof(EntInfo) == 0x30, "EntInfo size");

struct WorldState
{
    u8 pad00[0x3C040];
    u8* fallbackEnt;
};

struct Globals
{
    u8 pad00[0x78];
    WorldState* world;
};

extern "C"
{
    extern EntInfo g_EntList_14241F1A8[];
    extern Globals* g_Globals_14D4EC368;
}

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4nAiF06720

using namespace AgW4nAiF06720;

// @decomp va=0x140f06720 size=79 status=cleaned symbol=AI_GetOwnerOrWorld_140F06720 name=sub_140f06720 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8* AI_GetOwnerOrWorld_140F06720(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x3C4);
    return ResolveHandle(h) ? ResolveHandle(h) : g_Globals_14D4EC368->world->fallbackEnt;
}
