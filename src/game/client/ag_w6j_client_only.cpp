// Exact-matched client-only entity flag helper (wave 6J).
#include "tier0/platform.h"

namespace AgW6jClientOnly
{
struct CState617
{
    u8 pad00[0x6C];
    s32 m_n6C;
};

struct CEnt617
{
    struct Vtbl
    {
        void* pad00[0x328 / 8];
        void (*Fn328)(CEnt617*);
        void* pad330[(0x550 - 0x330) / 8];
        void (*Fn550)(CEnt617*);
    }* vtbl;
    u8 pad08[0x3E4];
    u32 m_fFlags;
    u8 pad3F0[0x130];
    u8 m_bClientOnly;
};

extern "C"
{
    void Warning_1408DDB70(const char* fmt, ...);
    extern CState617* g_State_142302C88;
}

static FORCEINLINE bool IsClientOnly_617(CEnt617* self)
{
    if (!self)
    {
        Warning_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return self->m_bClientOnly != 0;
}
} // namespace AgW6jClientOnly

using namespace AgW6jClientOnly;

// @decomp va=0x140617cd0 symbol=SetClientOnlyFlag_617CD0 status=cleaned name=sub_140617cd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetClientOnlyFlag_617CD0(CEnt617* self)
{
    if (!IsClientOnly_617(self))
    {
        Warning_1408DDB70("You can only change client only entities on the client.\n");
        return;
    }
    if ((self->m_fFlags & 0x20u) == 0 || g_State_142302C88->m_n6C == 0)
    {
        self->m_fFlags |= 0x20u;
        self->vtbl->Fn550(self);
        self->vtbl->Fn328(self);
    }
}
