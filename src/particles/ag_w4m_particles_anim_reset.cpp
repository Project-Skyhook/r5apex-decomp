// @decomp-flags /fp:precise
// Particle animation channel reset helper.
#include "tier0/platform.h"

namespace AgW4mAnimReset
{
struct AnimResetEnt
{
    u8 pad00[0xcfd];
    volatile u8 m_bSkipDirty; // +0xcfd
    u8 padCFE[0x84e];
    u8 m_bActive[0x14];       // +0x154c
    s32 m_nVal1560[4];        // +0x1560
    f32 m_flVal1570[4];       // +0x1570
    f32 m_flVal1580[4];       // +0x1580
    f32 m_flVal1590[4];       // +0x1590
    f32 m_flVal15a0[4];       // +0x15a0
};

extern "C" void MarkChanged_140B5DFD0(AnimResetEnt* self, s32 bits);
} // namespace AgW4mAnimReset

using namespace AgW4mAnimReset;

// @decomp va=0x140b43f00 symbol=AnimEnt_ResetChannel_140B43F00 status=cleaned name=sub_140b43f00 subsys=particles
extern "C" DECOMP_NOINLINE void AnimEnt_ResetChannel_140B43F00(AnimResetEnt* self, s32 ch)
{
    if (self->m_bActive[ch])
    {
        self->m_bActive[ch] = 0;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
    if (self->m_nVal1560[ch] != 0)
    {
        self->m_nVal1560[ch] = 0;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 0x28);
    }
    if (self->m_flVal1580[ch] != 1.0f)
    {
        self->m_flVal1580[ch] = 1.0f;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
    if (self->m_flVal1570[ch] != 0.0f)
    {
        self->m_flVal1570[ch] = 0.0f;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
    if (self->m_flVal1590[ch] != 0.2f)
    {
        self->m_flVal1590[ch] = 0.2f;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
    if (self->m_flVal15a0[ch] != 0.2f)
    {
        self->m_flVal15a0[ch] = 0.2f;
        if (!self->m_bSkipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
}
