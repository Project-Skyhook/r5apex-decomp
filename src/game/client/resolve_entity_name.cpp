#include "tier0/platform.h"
#include <intrin.h>

namespace EntityNameLookup
{

struct HandleEntry
{
    void* ptr;
    u32 serial;
    u32 pad0C;
    u8 pad10[0x10];
};

extern "C" {
    extern HandleEntry g_HandleTable_141F33F58[];
    extern void* g_Check620_14D414740;
    extern u8 g_EmptyStr_141324120[];
    void* CheckEnt620_14068DB80(void* ent, u32 val);
}
static DECOMP_FORCEINLINE u8* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    HandleEntry* e = &g_HandleTable_141F33F58[static_cast<u16>(h)];
    return e->serial == (h >> 16) ? static_cast<u8*>(e->ptr) : nullptr;
}

} // namespace EntityNameLookup

using namespace EntityNameLookup;

// @decomp va=0x140620900 symbol=GetEntName620_140620900 status=cleaned name=sub_140620900 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetEntName620_140620900(const u8* self)
{
    const u32 handle = *reinterpret_cast<const u32*>(self + 0x124);
    if (!ResolveHandle(handle)) return g_EmptyStr_141324120;
    auto* ent = ResolveHandle(handle);
    if (g_Check620_14D414740)
    {

        void* res = CheckEnt620_14068DB80(ent, *reinterpret_cast<const u32*>(ent + 0x38));
        if (res)
            return res;
    }
    return g_EmptyStr_141324120;
}
