#include "tier0/platform.h"

namespace
{
struct CVtblObj { void** m_vtbl; };
}

extern "C" u8* g_pMgr6E6_168160A78;

// @decomp va=0x1406e6f50 symbol=RecordEntitySlot_1406E6F50 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void RecordEntitySlot_1406E6F50(u8* self)
{
    using Fn = void (__fastcall*)(u8*, s32);
    reinterpret_cast<Fn>(reinterpret_cast<CVtblObj*>(self)->m_vtbl[0x20 / 8])(self, 0);
    u8* manager = g_pMgr6E6_168160A78;
    u8* entity = self - 0x18;
    s32 slot = *reinterpret_cast<s32*>(self + 0x9e8);
    s32* dst = reinterpret_cast<s32*>(manager + static_cast<s64>(slot) * 4 + 0xa94);
    *dst = entity ? *reinterpret_cast<s32*>(entity + 0x08) : -1;
    s32 current = *reinterpret_cast<s32*>(manager + 0xb94);
    const s32 next = static_cast<s32>(*reinterpret_cast<const u32*>(self + 0x9e8) + 1u);
    *reinterpret_cast<s32*>(manager + 0xb94) = next <= current ? current : next;
}
