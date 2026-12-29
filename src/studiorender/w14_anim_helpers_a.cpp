// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace W14HelpersA
{

struct HandleEntry
{
    void* m_pEnt;            // +0x00
    u32   m_nSerial;         // +0x08
    u8    pad0C[0x14];
};

struct GadgetEnt
{
    u8  pad000[0x16DC];
    u32 m_hOffhand[6];       // +0x16DC
};

extern "C"
{
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern HandleEntry g_EntityList_141F33F58[];
}

static FORCEINLINE void* ResolveEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    HandleEntry* e = &g_EntityList_141F33F58[static_cast<u16>(h)];
    if (e->m_nSerial != (h >> 16))
        return nullptr;
    return e->m_pEnt;
}

} // namespace W14HelpersA

// @decomp va=0x1407d0510 symbol=W14_GetOffhandWeapon status=matched name=sub_1407d0510 subsys=animation
extern "C" void* W14_GetOffhandWeapon(W14HelpersA::GadgetEnt* self, s32 idx)
{
    using namespace W14HelpersA;
    if (idx >= 0 && idx <= 5)
    {
        if (static_cast<u32>(idx) < 6u)
            return ResolveEnt(self->m_hOffhand[idx]);
        return nullptr;
    }
    Warning_1408DDB70("GetOffhandWeapon(): Invalid offhand index [%d].  Range is [0, %d]", idx, 5);
    return nullptr;
}
