#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct TreeNode {
    void** vtbl;
    u8 pad08[0x28];
    u8* m_pFlag30;         // +0x30
    u8 pad38[0xA8];
    u32 m_fgColorE0;       // +0xE0
    u32 m_bgColorE4;       // +0xE4
    u8 padE8[0x1C8];
    u8 m_bExpanded2B0;     // +0x2B0
    u8 pad2B1[0x0F];
    void*** m_pText2C0;    // +0x2C0
    u8 pad2C8[0x18];
    u8* m_pTree2E0;        // +0x2E0
};
extern "C" void Panel_ApplySchemeSettings_1404C98C0(TreeNode*, void*);
extern "C" void UpdateTreeNode_140505470(TreeNode*, int);
}

// @decomp va=0x1405060a0 size=139 status=cleaned symbol=TreeNode__vfunc_94
extern "C" DECOMP_NOINLINE void TreeNode__vfunc_94(TreeNode* self, void* scheme) {
    Panel_ApplySchemeSettings_1404C98C0(self, scheme);
    using SetBorderFn = void (__fastcall*)(TreeNode*, void*);
    using SetColFn = void (__fastcall*)(void*, u32);
    using GetRowFn = s32 (__fastcall*)(void*);
    reinterpret_cast<SetBorderFn>(self->vtbl[0x250 / 8])(self, nullptr);
    u32 fg = *reinterpret_cast<u32*>(self->m_pTree2E0 + 0xE0);
    self->m_fgColorE0 = fg;
    _ReadBarrier();
    if (self->m_pText2C0) {
        reinterpret_cast<SetColFn>(self->m_pText2C0[0][0x218 / 8])(self->m_pText2C0, fg);
    }
    u32 bg = *reinterpret_cast<u32*>(self->m_pTree2E0 + 0xE4);
    self->m_bgColorE4 = bg;
    _ReadBarrier();
    if (self->m_pText2C0) {
        reinterpret_cast<SetColFn>(self->m_pText2C0[0][0x210 / 8])(self->m_pText2C0, bg);
    }
    s32 arg = reinterpret_cast<GetRowFn>((*reinterpret_cast<void***>(self->m_pTree2E0))[0x898 / 8])(self->m_pTree2E0);
    UpdateTreeNode_140505470(self, arg);
}
