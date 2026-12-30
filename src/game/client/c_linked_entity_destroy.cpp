// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
extern "C" u8* g_PrimaryHead_14D4D96D0;
extern "C" u8* g_SecondaryHead_14D4D9688;
extern "C" byte g_Methods_1414569A8, g_Methods_1414511F0, g_Methods_141451368, g_Methods_14144D760, g_Methods_1414554A0;
extern "C" void DtorUnregister_140692980(u8*);
static DECOMP_NOINLINE void UnlinkPrimary_14088E8E0(u8* self)
{
    self[0x140c] = 0;
    u8* prev = *(u8**)(self + 0x1410);
    if (prev)
        *(u8**)(prev + 0x1418) = *(u8**)(self + 0x1418);
    u8* next = *(u8**)(self + 0x1418);
    if (next)
        *(u8**)(next + 0x1410) = *(u8**)(self + 0x1410);
    if (self == g_PrimaryHead_14D4D96D0)
        g_PrimaryHead_14D4D96D0 = *(u8**)(self + 0x1418);
    *(u8**)(self + 0x1418) = nullptr;
    *(u8**)(self + 0x1410) = nullptr;
}

static DECOMP_NOINLINE void UnlinkSecondary_14088E950(u8* self)
{
    self[0x1420] = 0;
    u8* prev = *(u8**)(self + 0x1428);
    if (prev)
        *(u8**)(prev + 0x1430) = *(u8**)(self + 0x1430);
    u8* next = *(u8**)(self + 0x1430);
    if (next)
        *(u8**)(next + 0x1428) = *(u8**)(self + 0x1428);
    if (self == g_SecondaryHead_14D4D9688)
        g_SecondaryHead_14D4D9688 = *(u8**)(self + 0x1430);
    *(u8**)(self + 0x1430) = nullptr;
    *(u8**)(self + 0x1428) = nullptr;
}
}

// @decomp va=0x14088ee20 symbol=DestroyLinkedClientEntity_14088EE20 status=matched name=sub_14088ee20 subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyLinkedClientEntity_14088EE20(u8* self)
{
    const bool linked = self[0x140c] != 0;
    *reinterpret_cast<void**>(self + 0x00) = &g_Methods_1414569A8;
    *reinterpret_cast<void**>(self + 0x10) = &g_Methods_1414511F0;
    *reinterpret_cast<void**>(self + 0x18) = &g_Methods_141451368;
    *reinterpret_cast<void**>(self + 0x20) = &g_Methods_14144D760;
    *reinterpret_cast<void**>(self + 0x28) = &g_Methods_1414554A0;
    if (linked)
        UnlinkPrimary_14088E8E0(self);
    if (self[0x1420])
        UnlinkSecondary_14088E950(self);
    DtorUnregister_140692980(self);
}
