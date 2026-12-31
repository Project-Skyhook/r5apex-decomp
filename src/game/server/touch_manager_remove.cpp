// @decomp-flags /d2SSAOptimizer- /volatile:iso
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CBaseEntity
{
    u8 pad[0x233];
    u8 m_nFlags233;
};
struct TouchManager
{
    u8 pad00[0x08];
    CBaseEntity** m_pItems;
    u8 pad10[0x10];
    s32 m_nCount;
};
}

// @decomp va=0x140d38060 size=135 symbol=TouchManager_RemoveEntity_140D38060 status=cleaned name=CEntityTouchManager::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TouchManager_RemoveEntity_140D38060(TouchManager* self, CBaseEntity* ent)
{
    if ((ent->m_nFlags233 & 1) == 0)
        return;
    s32 countInput = self->m_nCount;
    unsigned countBits;
    _addcarry_u32(0, static_cast<unsigned>(countInput), 0, &countBits);
    const s32 count = static_cast<s32>(countBits);
    _ReadWriteBarrier();
    for (s32 i = 0; i < count; ++i)
    {
        if (self->m_pItems[i] == ent)
        {
            if (i >= 0 && i < self->m_nCount && count > 0)
            {
                s32 finish = count;
                if (i != count - 1)
                {
                    self->m_pItems[i] = self->m_pItems[static_cast<s64>(count) - 1];
                    finish = self->m_nCount;
                }
                self->m_nCount = finish - 1;
            }
            return;
        }
    }
}
