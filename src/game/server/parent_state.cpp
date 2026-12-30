// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"

template<bool KeepHandle = false>
static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (KeepHandle ? !ServerHandles::IsAssigned(handle) : handle == ~0u)
        return nullptr;
    if (ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].serial == (handle >> 16))
        return ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].entity;
    return nullptr;
}

namespace
{
struct Time { u8 reserved[0x10]; float now; };
extern "C" Time* g_Time_14D4EC368;
using Query = bool (*)(u8*, bool);
}

// @decomp va=0x140b5a030 symbol=CheckParentState_140B5A030 status=cleaned name=CheckParentState subsys=animation
extern "C" DECOMP_NOINLINE bool CheckParentState_140B5A030(u8* self, bool option)
{
    u8 flags = u8(*reinterpret_cast<u32*>(self + 0xc8) >> 11);
    if (flags & 1)
        return false;
    float now = g_Time_14D4EC368->now;
    if (*reinterpret_cast<float*>(self + 0x104) > now)
    {
        float start = *reinterpret_cast<float*>(self + 0x108);
        if (option)
            start -= *reinterpret_cast<float*>(self + 0x110);
        if (!(now >= start && *reinterpret_cast<float*>(self + 0x10c) > now))
            return false;
        return true;
    }
    u8* parent = ResolveOwner<true>(*reinterpret_cast<u32*>(self + 0x310));
    using Inherit = bool (*)(u8*);
    if (parent && (*reinterpret_cast<Inherit**>(self))[0x6d8 / 8](self))
        return (*reinterpret_cast<Query**>(parent))[0x6d0 / 8](parent, option);
    return false;
}
