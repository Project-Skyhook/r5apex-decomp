// @decomp-flags /fp:fast
// Source Engine: Grapple spatial enumerator visibility trace check.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerHandleHolder
{
    uint8_t pad_0000[0x8];
    uint32_t m_hSelf;   // 0x08
};

struct ServerEnt
{
    void** vtable;
    uint8_t pad_0008[0x8];
    void* m_pPhysics;   // 0x10
};

struct ServerEntInfo
{
    ServerEnt* m_pEntity;
    int32_t m_SerialNumber;
    uint8_t pad_000c[0x24];
};
static_assert(sizeof(ServerEntInfo) == 0x30, "ServerEntInfo size");

struct TraceRay
{
    uint8_t data[0x70];
};

struct TraceResult
{
    uint8_t pad_0000[0x34];
    uint32_t m_contents; // 0x34
    uint8_t pad_0038[0x180 - 0x38];
};

struct EngineTrace
{
    void** vtable;
};

struct GrappleEnum
{
    uint8_t pad_0000[0x8];
    uint8_t m_bBlocked; // 0x08
    uint8_t pad_0009[0x7];
    void* m_pStartPos;  // 0x10
};
} // namespace

extern "C" ServerEntInfo g_ServerEntityList_14241F1A8[];
extern "C" EngineTrace* g_pEngineTrace_14D4EC380;
extern "C" void Ray_Init_1401D1EB0(TraceRay* ray, void* start, void* end);

static FORCEINLINE ServerEnt* ResolveHandle(uint32_t h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    ServerEntInfo* info = &g_ServerEntityList_14241F1A8[static_cast<u16>(h)];
    if (info->m_SerialNumber == static_cast<int32_t>(h >> 16))
        return info->m_pEntity;
    return nullptr;
}

// @decomp va=0x140f9c630 size=212 symbol=GrappleAllowedEnumerator_EnumElement_140F9C630 status=cleaned name=GrappleAllowedEnumerator_EnumElement subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GrappleAllowedEnumerator_EnumElement_140F9C630(
    GrappleEnum* self,
    const ServerHandleHolder* pHandleHolder)
{
    ServerEnt* ent = ResolveHandle(pHandleHolder->m_hSelf);
    _ReadWriteBarrier();
    if (!ent)
        return 0;
    if (!reinterpret_cast<bool(*)(ServerEnt*)>(ent->vtable[0x2c8 / 8])(ent))
        return 0;

    TraceRay ray;
    *reinterpret_cast<uint64_t*>(ray.data + 0x50) = 0;
    Ray_Init_1401D1EB0(&ray, self->m_pStartPos, self->m_pStartPos);

    TraceResult tr;
    reinterpret_cast<void(*)(EngineTrace*, TraceRay*, uint32_t, void*, TraceResult*)>(
        g_pEngineTrace_14D4EC380->vtable[0x10 / 8])(
        g_pEngineTrace_14D4EC380, &ray, 0x200420bu, ent->m_pPhysics, &tr);

    if (tr.m_contents & 0x200420bu)
    {
        self->m_bBlocked = 0;
        return 1;
    }
    return 0;
}
