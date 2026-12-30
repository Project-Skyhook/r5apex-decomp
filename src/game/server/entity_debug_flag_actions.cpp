#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CFlaggedEntity
{
    u8 pad[0x5e0];
    u32 m_nFlags;
};
extern "C" CFlaggedEntity* FindTarget_140D304C0(void*, const char*, CFlaggedEntity*);
}

// @decomp va=0x140d30940 size=174 symbol=UpdateEntityFlagsByName_140D30940 status=cleaned name=sub_140d30940 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateEntityFlagsByName_140D30940(void* ctx, const char* name, u32 bits, s32 op)
{
    CFlaggedEntity* ent = FindTarget_140D304C0(ctx, name, nullptr);
    while (ent)
    {
        switch (_mm_cvtsi128_si32(_mm_cvtsi32_si128(op)))
        {
        case 0:
            if (bits & ~ent->m_nFlags)
                ent->m_nFlags |= bits;
            break;
        case 1:
            if (ent->m_nFlags & bits)
                ent->m_nFlags &= ~bits;
            break;
        case 2:
            if (ent->m_nFlags & bits)
                ent->m_nFlags &= ~bits;
            else
                ent->m_nFlags |= bits;
            break;
        }
        ent = FindTarget_140D304C0(ctx, name, ent);
    }
}
