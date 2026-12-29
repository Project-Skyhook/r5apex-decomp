// @decomp-flags /fp:precise
// Source Engine server AI: handle equality check and reset helpers.
#include "tier0/platform.h"

namespace AgW4lAiHandles
{
struct EntInfo_48
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8  pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

extern "C"
{
    extern EntInfo_48 g_EntList_14241F1A8[];
    bool sub_140b5df30(void* self, u8* target);
    void sub_140ea3e40(void* self, s32 a2, s32 a3);
}

struct CHandle_ai
{
    u32 v;
    __forceinline u8* Get() const
    {
        if (v == 0xFFFFFFFFu)
            return nullptr;
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(v)];
        if (info->m_nSerial == static_cast<s32>(v >> 16))
            return info->m_pEntity;
        return nullptr;
    }
};

struct Owner_ec3_inner
{
    u8 pad00[0x10];
    u64 m_q10;
    u8 pad18[0x50];
    CHandle_ai m_hEnt68;
};

struct Owner_ec3_mid
{
    u8 pad00[0x40];
    Owner_ec3_inner* m_pInner;
};

struct Owner_ec3
{
    u8 pad00[0x5C28];
    Owner_ec3_mid* m_pMid;
};

struct Ai_ec0
{
    void** vtbl;
    u8 pad08[0x5CD8];
    CHandle_ai m_hTarget;
};
} // namespace AgW4lAiHandles

using namespace AgW4lAiHandles;

// @decomp va=0x140ec3820 symbol=AI_CheckNotOwner_140EC3820 status=cleaned name=shared_vfunc_ec3820 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckNotOwner_140EC3820(Owner_ec3* self, u8* target)
{
    Owner_ec3_inner* inner = self->m_pMid->m_pInner;
    if (inner->m_q10)
    {
        if (target == inner->m_hEnt68.Get())
            return false;
    }
    return sub_140b5df30(self, target);
}

// @decomp va=0x140ec0fd0 symbol=AI_ResetMatchingTarget_140EC0FD0 status=cleaned name=sub_140ec0fd0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ResetMatchingTarget_140EC0FD0(Ai_ec0* self)
{
    using GetFn = void* (__fastcall*)(Ai_ec0*);
    void* cur = reinterpret_cast<GetFn>(self->vtbl[0x3F8 / 8])(self);
    if (self->m_hTarget.Get() == cur)
        sub_140ea3e40(self, 0, 0);
    self->m_hTarget.v = 0xFFFFFFFFu;
}
