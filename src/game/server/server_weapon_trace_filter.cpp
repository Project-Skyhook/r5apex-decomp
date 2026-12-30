#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct TraceFilterObj
{
    void** vtbl;
    void* m_pIgnore;   // 0x08
    uint8_t m_bResult; // 0x10
};

struct HandleRef8
{
    uint8_t pad_0000[0x8];
    uint32_t m_hEnt; // 0x08
};

struct ServerEntInfo
{
    void* pEntity;
    int32_t serial;
    uint8_t pad_0c[0x24];
};

struct ServerEntBasic
{
    void** vtbl;
    void* pad_0008;       // 0x08
    void* m_pNext10;      // 0x10
    uint8_t pad_0018[0x40];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x6e];
    uint32_t m_flagsC8;   // 0xc8
    uint8_t pad_00cc[0xc];
    struct ServerSubD8* m_pD8; // 0xd8
    uint8_t pad_00e0[0x154];
    uint32_t m_flags234;  // 0x234
    uint8_t pad_0238[0xc0];
    int32_t m_i2f8;       // 0x2f8
    int32_t m_i2fc;       // 0x2fc
    uint8_t pad_0300[0x10];
    uint32_t m_h310;      // 0x310
    uint8_t pad_0314[0x3c];
    uint32_t m_flags350;  // 0x350
    uint8_t pad_0354[0x50];
    int32_t m_type3a4;    // 0x3a4
    uint8_t pad_03a8[0x10];
    void* m_p3b8;         // 0x3b8
    uint8_t pad_03c0[0xd0];
    void* m_pThink490;    // 0x490
    uint8_t pad_0498[0x1];
    uint8_t m_b499;       // 0x499
    uint8_t pad_049a[0xfa];
    int32_t m_team594;    // 0x594
    uint8_t pad_0598[0x1c];
    uint32_t m_flags5b4;  // 0x5b4
};

extern "C" ServerEntInfo g_ServerEntList_14241F1A8[];
extern "C" bool Client_TraceFlagCheck_1409DFD80(void*, void*);

static FORCEINLINE ServerEntBasic* ResolveHandle(u32 h)
{
    if (h == ~0u)
        return nullptr;
    ServerEntInfo& slot = g_ServerEntList_14241F1A8[static_cast<u16>(h)];
    return slot.serial == static_cast<s32>(h >> 16) ? static_cast<ServerEntBasic*>(slot.pEntity) : nullptr;
}
}

// @decomp va=0x140fb0440 size=168 symbol=Server_TraceFilterFB0440_140FB0440 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int32_t Server_TraceFilterFB0440_140FB0440(TraceFilterObj* self, const HandleRef8* ref)
{
    ServerEntBasic* ent = ResolveHandle(ref->m_hEnt);
    _ReadWriteBarrier();
    if (!ent || !reinterpret_cast<bool(*)(void*)>(ent->vtbl[0x2b8 / 8])(ent))
        return 0;
    if (ent->m_type3a4 != 0x15 &&
        !reinterpret_cast<bool(*)(void*)>(ent->vtbl[0x2c8 / 8])(ent) &&
        !(ent->m_flags350 & 0x80000u))
        return 0;
    if (!Client_TraceFlagCheck_1409DFD80(self->m_pIgnore, ent->m_pNext10))
        return 0;
    self->m_bResult = 0;
    return 1;
}
