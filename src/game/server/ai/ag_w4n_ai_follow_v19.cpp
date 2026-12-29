// @decomp-ltcg
// Source Engine server AI: follow behavior cleanup vfunc.
#include "tier0/platform.h"

namespace AgW4nAiFollowV19
{
struct FollowBehavior
{
    u8 pad00[0x50];
    u32 handle50;
    u8 pad54[0x118 - 0x54];
    void* target118;
};

extern "C" void Clobber_140EEB299(void*);

static DECOMP_NOINLINE void Detach_140EEB2C0(void* unused, void** slot)
{
    (void)unused;
    Clobber_140EEB299(*slot);
    if (slot && *slot)
        *slot = nullptr;
}
} // namespace AgW4nAiFollowV19

using namespace AgW4nAiFollowV19;

// @decomp va=0x140ee2f30 size=64 status=cleaned symbol=CAI_FollowBehavior_Vfunc19_140EE2F30 name=CAI_FollowBehavior::vfunc_19 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_FollowBehavior_Vfunc19_140EE2F30(FollowBehavior* self)
{
    if (self->target118)
    {
        Detach_140EEB2C0(self, &self->target118);
        self->target118 = nullptr;
        self->handle50 = 0xFFFFFFFFu;
    }
}
