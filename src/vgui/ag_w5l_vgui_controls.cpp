// VGUI tree node visible count and divider mouse capture (vgui_and_input).
#include "tier0/platform.h"

namespace AgW5lVguiExtra
{

struct VObj { void** vtbl; };

struct TreeNodeF
{
    u8          pad00[0x290];
    TreeNodeF** m_pKids;     // +0x290
    u8          pad298[0x10];
    s32         m_nKidCount; // +0x2A8
    u8          pad2AC[0x04];
    u8          m_bExpanded; // +0x2B0
};

struct DividerPanel
{
    void** vtbl;
    u8     pad08[0x274];
    u8     m_bFlag27C; // +0x27C
    u8     pad27D[3];
    s32    m_nPos280;  // +0x280
    u8     m_bFlag284; // +0x284
};

extern "C" VObj* g_pVGuiInput_w5l_ex;

} // namespace AgW5lVguiExtra

using namespace AgW5lVguiExtra;

// @decomp va=0x140505bf0 size=150 symbol=TreeNode_CountVisible_140505BF0 status=cleaned name=sub_140505bf0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 TreeNode_CountVisible_140505BF0(TreeNodeF* self)
{
    s32 count = 1;
    if (self->m_bExpanded)
    {
        for (s32 i = 0; i < self->m_nKidCount; ++i)
        {
            TreeNodeF* k = self->m_pKids[i];
            count += TreeNode_CountVisible_140505BF0(k);
        }
    }
    return count;
}

// @decomp va=0x1404ae710 size=108 symbol=Divider_CaptureMouse_1404AE710 status=cleaned name=sub_1404ae710 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Divider_CaptureMouse_1404AE710(DividerPanel* self, s32 code)
{
    (void)code;
    if (!self->m_bFlag284)
        return;
    VObj* inp = g_pVGuiInput_w5l_ex;
    void** iv = inp->vtbl;
    reinterpret_cast<void (*)(VObj*, void*)>(iv[0x10 / 8])(inp, reinterpret_cast<void* (*)(DividerPanel*)>(self->vtbl[0])(self));
    s32 x, y;
    reinterpret_cast<void (*)(VObj*, s32*, s32*)>(g_pVGuiInput_w5l_ex->vtbl[0x40 / 8])(g_pVGuiInput_w5l_ex, &x, &y);
    self->m_nPos280 = x;
    self->m_bFlag27C = 1;
}
