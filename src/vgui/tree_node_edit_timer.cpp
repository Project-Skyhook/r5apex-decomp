// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct TreeNodeText {
    void** vtbl;
    u8 pad08[0xD8];
    u32 m_fgColorE0;       // +0xE0
    u8 padE4[0x688];
    u8 m_bFlag76C;         // +0x76C
    u8 pad76D[0x23];
    u8 m_bFlag790;         // +0x790
    u8 pad791;
    u8 m_bEditing792;      // +0x792
    u8 m_bFlag793;         // +0x793
    s32 m_nTime794;        // +0x794
    s32 m_nArg798;         // +0x798
    u32 pad79C;
    void*** m_pOwner7A0;   // +0x7A0
};
extern "C" void* g_pSystem_14D40B370;
extern "C" void* g_pInput_14D40B3C0;
extern "C" void TreeNodeText_Edit_140504240(void*);
}

// @decomp va=0x140503e90 size=148 status=cleaned symbol=TreeNodeText__vfunc_33
extern "C" DECOMP_NOINLINE void TreeNodeText__vfunc_33(TreeNodeText* self) {
    if (!self->m_bEditing792) {
        return;
    }
    using GetTimeFn = s32 (__fastcall*)(void*);
    using GetVpFn = void* (__fastcall*)(TreeNodeText*);
    using ReleaseFn = void (__fastcall*)(void*, void*);
    using CanEditFn = bool (__fastcall*)(void*, s32);
    s32 now = reinterpret_cast<GetTimeFn>((*reinterpret_cast<void***>(g_pSystem_14D40B370))[0x30 / 8])(g_pSystem_14D40B370);
    if (now - self->m_nTime794 <= 500) {
        return;
    }
    self->m_bEditing792 = 0;
    self->m_bFlag793 = 0;
    void* input = g_pInput_14D40B3C0;
    void** ivtbl = *reinterpret_cast<void***>(input);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    reinterpret_cast<ReleaseFn>(ivtbl[0xB0 / 8])(input, vp);
    void*** owner = self->m_pOwner7A0;
    if (reinterpret_cast<CanEditFn>(owner[0][0x8D0 / 8])(owner, self->m_nArg798)) {
        TreeNodeText_Edit_140504240(self);
    }
}
