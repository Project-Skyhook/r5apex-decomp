#include "tier0/platform.h"

namespace vgui
{

typedef u64 VPANEL;

struct PolyPoint
{
    float x;
    float y;
};

struct PanelPolyEntry
{
    PolyPoint m_Verts[6];              // 0x00..0x2F
    int m_nVertCount;                  // 0x30
    PolyPoint m_Axes[6];               // 0x34..0x63
    int m_nAxisCount;                  // 0x64
    u8 m_pad68[0x18];                  // 0x68..0x7F
    PolyPoint m_AxisBounds[6];         // 0x80..0xAF (stride 8: min, max at +0x4C / +0x50 from axis!)
};                                     // sizeof == 0xB0

class IClientPanelVP
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void Think() = 0;                                                  // 0x10
    virtual void pad_03() = 0;
    virtual void PaintTraverse(bool forceRepaint, bool allowForce, bool b3) = 0; // 0x20
    virtual void Repaint() = 0;                                                // 0x28
    virtual void pad_06() = 0;
    virtual VPANEL IsWithinTraverse(int x, int y, bool traversePopups) = 0;    // 0x38
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void OnChildAdded(VPANEL child) = 0;                               // 0x50
    virtual void OnSizeChanged(int newWide, int newTall) = 0;                  // 0x58
    virtual void OnEnabledChanged(bool enabled) = 0;                           // 0x60
    virtual void InternalFocusChanged(bool lost) = 0;                          // 0x68
    virtual bool RequestInfo(void* outputData) = 0;                            // 0x70
    virtual void RequestFocus(int direction) = 0;                              // 0x78
    virtual bool RequestFocusPrev(VPANEL existingPanel) = 0;                   // 0x80
    virtual bool RequestFocusNext(VPANEL existingPanel) = 0;                   // 0x88
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void OnMessage(void* params, VPANEL fromPanel) = 0;                // 0xA8
    virtual const char* GetName() = 0;                                         // 0xB0
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void OnCursorEntered() = 0;                                        // 0xD8
    virtual void OnCursorExited() = 0;                                         // 0xE0
    virtual void OnMouseReleased() = 0;                                        // 0xE8
    virtual void pad_30() = 0;
    virtual void* GetPanel() = 0;                                              // 0xF8
    virtual const char* GetModuleName() = 0;                                   // 0x100
};

class ISurfaceVPanel
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual VPANEL GetEmbeddedPanel() = 0;                                     // 0x48
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual void pad_90() = 0;
    virtual void pad_91() = 0;
    virtual void pad_92() = 0;
    virtual void pad_93() = 0;
    virtual void pad_94() = 0;
    virtual void pad_95() = 0;
    virtual void pad_96() = 0;
    virtual void pad_97() = 0;
    virtual void pad_98() = 0;
    virtual void pad_99() = 0;
    virtual void pad_100() = 0;
    virtual void pad_101() = 0;
    virtual void pad_102() = 0;
    virtual void pad_103() = 0;
    virtual void pad_104() = 0;
    virtual void pad_105() = 0;
    virtual void pad_106() = 0;
    virtual void pad_107() = 0;
    virtual void pad_108() = 0;
    virtual void pad_109() = 0;
    virtual void pad_110() = 0;
    virtual void pad_111() = 0;
    virtual void pad_112() = 0;
    virtual void pad_113() = 0;
    virtual void pad_114() = 0;
    virtual void pad_115() = 0;
    virtual void pad_116() = 0;
    virtual void pad_117() = 0;
    virtual void pad_118() = 0;
    virtual void pad_119() = 0;
    virtual void pad_120() = 0;
    virtual void pad_121() = 0;
    virtual void pad_122() = 0;
    virtual void pad_123() = 0;
    virtual void pad_124() = 0;
    virtual void pad_125() = 0;
    virtual void pad_126() = 0;
    virtual void pad_127() = 0;
    virtual void pad_128() = 0;
    virtual void pad_129() = 0;
    virtual void pad_130() = 0;
    virtual void pad_131() = 0;
    virtual void pad_132() = 0;
    virtual void pad_133() = 0;
    virtual void pad_134() = 0;
    virtual void pad_135() = 0;
    virtual void pad_136() = 0;
    virtual void pad_137() = 0;
    virtual void pad_138() = 0;
    virtual void pad_139() = 0;
    virtual void pad_140() = 0;
    virtual void pad_141() = 0;
    virtual void pad_142() = 0;
    virtual void pad_143() = 0;
    virtual void pad_144() = 0;
    virtual void pad_145() = 0;
    virtual void pad_146() = 0;
    virtual void pad_147() = 0;
    virtual void pad_148() = 0;
    virtual void pad_149() = 0;
    virtual void pad_150() = 0;
    virtual void pad_151() = 0;
    virtual void pad_152() = 0;
    virtual void pad_153() = 0;
    virtual void pad_154() = 0;
    virtual void pad_155() = 0;
    virtual void pad_156() = 0;
    virtual void pad_157() = 0;
    virtual void pad_158() = 0;
    virtual void pad_159() = 0;
    virtual void pad_160() = 0;
    virtual void pad_161() = 0;
    virtual void pad_162() = 0;
    virtual void pad_163() = 0;
    virtual void pad_164() = 0;
    virtual void pad_165() = 0;
    virtual void pad_166() = 0;
    virtual void pad_167() = 0;
    virtual void pad_168() = 0;
    virtual void ApplyScreenOffset(int& x, int& y) = 0;                         // 0x548
    virtual void pad_170() = 0;
    virtual void GetPopupPosOffset(int popupIndex, int& x, int& y) = 0;        // 0x558
};

class VPanel
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual bool IsPopup() = 0;                                                // 0x30
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void SetPos(int x, int y) = 0;                                     // 0x58
    virtual void GetPos(int& x, int& y) = 0;                                   // 0x60
    virtual void SetPinOffset(float x, float y) = 0;                           // 0x68
    virtual void GetPinOffset(float& x, float& y) = 0;                         // 0x70
    virtual void pad_15() = 0;
    virtual void SetParentScale(void* p) = 0;                                  // 0x80
    virtual void SetSize(int wide, int tall) = 0;                              // 0x88
    virtual void GetSize(int& wide, int& tall) = 0;                            // 0x90
    virtual void SetAlpha(float alpha) = 0;                                    // 0x98
    virtual void pad_20() = 0;
    virtual void SetMinimumSize(int wide, int tall) = 0;                       // 0xA8
    virtual void GetMinimumSize(int& wide, int& tall) = 0;                     // 0xB0
    virtual void SetZPos(int z) = 0;                                           // 0xB8
    virtual void pad_24() = 0;
    virtual void GetAbsPos(int& x, int& y) = 0;                                // 0xC8
    virtual void GetPosRelativeToRoot(int& x, int& y) = 0;                     // 0xD0
    virtual void GetClipRect(int& x0, int& y0, int& x1, int& y1) = 0;          // 0xD8
    virtual void GetBounds(int& x0, int& y0, int& x1, int& y1) = 0;            // 0xE0
    virtual void SetInset(int left, int top, int right, int bottom) = 0;       // 0xE8
    virtual void GetInset(int& left, int& top, int& right, int& bottom) = 0;   // 0xF0
    virtual void GetPoly(const PolyPoint*& verts, int& count) = 0;             // 0xF8
    virtual void SetPoly(const PolyPoint* verts, int count) = 0;               // 0x100
    virtual void pad_33() = 0;
    virtual void SetRotation(int cx, int cy, float angle) = 0;                 // 0x110
    virtual bool IsPointInsidePoly(int x, int y) = 0;                          // 0x118
    virtual void Solve() = 0;                                                  // 0x120
    virtual void SetVisible(bool state) = 0;                                   // 0x128
    virtual void pad_38() = 0;
    virtual void SetParent(VPanel* newParent) = 0;                             // 0x138
    virtual void SetEnabled(bool state) = 0;                                   // 0x140
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual VPanel* GetChild(int index) = 0;                                   // 0x158
    virtual void pad_44() = 0;
    virtual VPanel* GetParent() = 0;                                           // 0x168
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual bool HasParent(VPanel* potentialParent) = 0;                       // 0x180
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void SetKeyBoardInputEnabled(bool state) = 0;                      // 0x1A0
    virtual void SetMouseInputEnabled(bool state) = 0;                         // 0x1A8
    virtual void SetTopmostPopup(bool state) = 0;                              // 0x1B0
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void SetMessageContextId(int id) = 0;                              // 0x1D0
    virtual void SetPlat(int id) = 0;                                          // 0x1D8
    virtual void pad_60() = 0;
    virtual void SetPopupMode(bool state) = 0;                                 // 0x1E8
    virtual void SetPopupIndex(int idx) = 0;                                   // 0x1F0
    virtual void pad_63() = 0;
    virtual void SetSkipChild(void* p, bool b1, bool b2) = 0;                  // 0x200

    u8 m_pad008[0x20];                 // 0x08..0x27
    VPanel* m_pParent;                 // 0x28
    u8 m_pad030[0x10];                 // 0x30..0x3F
    IClientPanelVP* m_pClient;         // 0x40
    u32 m_pad048;                      // 0x48
    s16 m_PosX;                        // 0x4C
    s16 m_PosY;                        // 0x4E
    s16 m_SizeX;                       // 0x50
    s16 m_SizeY;                       // 0x52
    u32 m_pad054;                      // 0x54
    s16 m_MinSizeX;                    // 0x58
    s16 m_MinSizeY;                    // 0x5A
    s16 m_InsetLeft;                   // 0x5C
    s16 m_InsetTop;                    // 0x5E
    s16 m_InsetRight;                  // 0x60
    s16 m_InsetBottom;                 // 0x62
    s16 m_ClipX0;                      // 0x64
    s16 m_ClipY0;                      // 0x66
    s16 m_ClipX1;                      // 0x68
    s16 m_ClipY1;                      // 0x6A
    s16 m_AbsPosX;                     // 0x6C
    s16 m_AbsPosY;                     // 0x6E
    u8 m_pad070[0x0C];                 // 0x70..0x7B
    s16 m_BoundsX0;                    // 0x7C
    s16 m_BoundsY0;                    // 0x7E
    s16 m_BoundsX1;                    // 0x80
    s16 m_BoundsY1;                    // 0x82
    u8 m_nPolyIndex;                   // 0x84
    u8 m_pad085[0x09];                 // 0x85..0x8D
    u8 m_Flags;                        // 0x8E
    u8 m_pad08F;                       // 0x8F
    int m_nPopupIndex;                 // 0x90
    u32 m_pad094;                      // 0x94
    void* m_pSkipChild;                // 0x98
    bool m_bSkipFlag1;                 // 0xA0
    bool m_bSkipFlag2;                 // 0xA1
};

class VPanelWrapper
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual IClientPanelVP* Client(VPANEL vguiPanel) = 0;                      // 0x2B0
    virtual const char* GetModuleName(VPANEL vguiPanel) = 0;                   // 0x2B8
};

extern "C"
{
extern float g_flVPanelScaleX;
extern float g_flVPanelScaleY;
}

} // namespace vgui

// =========================================================================
// VPanelWrapper
// =========================================================================

// @decomp va=0x14052c350 symbol=VPanelWrapper_SetPinOffset status=cleaned name=VPanelWrapper::vfunc_4 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetPinOffset(vgui::VPanelWrapper* self, vgui::VPanel* panel, float x, float y)
{
    (void)self;
    panel->SetPinOffset(x, y);
}

// @decomp va=0x14052c390 symbol=VPanelWrapper_SetParentScale status=cleaned name=VPanelWrapper::vfunc_7 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetParentScale(vgui::VPanelWrapper* self, vgui::VPanel* panel, void* p)
{
    (void)self;
    panel->SetParentScale(p);
}

// @decomp va=0x14052c420 symbol=VPanelWrapper_SetAlpha status=cleaned name=VPanelWrapper::vfunc_13 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetAlpha(vgui::VPanelWrapper* self, vgui::VPanel* panel, float alpha)
{
    (void)self;
    panel->SetAlpha(alpha);
}

// @decomp va=0x14052c480 symbol=VPanelWrapper_SetZPos status=cleaned name=VPanelWrapper::SetZPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetZPos(vgui::VPanelWrapper* self, vgui::VPanel* panel, int z)
{
    (void)self;
    panel->SetZPos(z);
}

// @decomp va=0x14052c700 symbol=VPanelWrapper_SetParent status=cleaned name=VPanelWrapper::SetParent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetParent(vgui::VPanelWrapper* self, vgui::VPanel* panel, vgui::VPanel* newParent)
{
    (void)self;
    panel->SetParent(newParent);
}

// @decomp va=0x14052c720 symbol=VPanelWrapper_GetChild status=cleaned name=VPanelWrapper::GetChild subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPanel* VPanelWrapper_GetChild(vgui::VPanelWrapper* self, vgui::VPanel* panel, int index)
{
    (void)self;
    return panel->GetChild(index);
}

// @decomp va=0x14052cc80 symbol=VPanelWrapper_SetMessageContextId status=cleaned name=VPanelWrapper::SetMessageContextId subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetMessageContextId(vgui::VPanelWrapper* self, vgui::VPanel* panel, int id)
{
    (void)self;
    panel->SetMessageContextId(id);
}

// @decomp va=0x14052cc90 symbol=VPanelWrapper_SetPlat status=cleaned name=VPanelWrapper::vfunc_58 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetPlat(vgui::VPanelWrapper* self, vgui::VPanel* panel, int id)
{
    (void)self;
    panel->SetPlat(id);
}

// @decomp va=0x14052cca0 symbol=VPanelWrapper_SetPopupIndex status=cleaned name=VPanelWrapper::vfunc_83 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetPopupIndex(vgui::VPanelWrapper* self, vgui::VPanel* panel, int idx)
{
    (void)self;
    panel->SetPopupIndex(idx);
}

// @decomp va=0x14052c3c0 symbol=VPanelWrapper_SetScreenScale status=cleaned name=VPanelWrapper::vfunc_10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetScreenScale(vgui::VPanelWrapper* self, float sx, float sy)
{
    (void)self;
    vgui::g_flVPanelScaleX = sx;
    vgui::g_flVPanelScaleY = sy;
}

// @decomp va=0x14052c670 symbol=VPanelWrapper_SetVisible status=cleaned name=VPanelWrapper::SetVisible subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetVisible(vgui::VPanelWrapper* self, vgui::VPanel* panel, bool state)
{
    (void)self;
    panel->SetVisible(state);
}

// @decomp va=0x14052c690 symbol=VPanelWrapper_SetEnabled status=cleaned name=VPanelWrapper::SetEnabled subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetEnabled(vgui::VPanelWrapper* self, vgui::VPanel* panel, bool state)
{
    (void)self;
    panel->SetEnabled(state);
}

// @decomp va=0x14052c6e0 symbol=VPanelWrapper_SetPopupMode status=cleaned name=VPanelWrapper::vfunc_82 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetPopupMode(vgui::VPanelWrapper* self, vgui::VPanel* panel, bool state)
{
    (void)self;
    panel->SetPopupMode(state);
}

// @decomp va=0x14052cc10 symbol=VPanelWrapper_SetMouseInputEnabled status=cleaned name=VPanelWrapper::SetMouseInputEnabled subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetMouseInputEnabled(vgui::VPanelWrapper* self, vgui::VPanel* panel, bool state)
{
    (void)self;
    panel->SetMouseInputEnabled(state);
}

// @decomp va=0x14052cc30 symbol=VPanelWrapper_SetTopmostPopup status=cleaned name=VPanelWrapper::SetTopmostPopup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetTopmostPopup(vgui::VPanelWrapper* self, vgui::VPanel* panel, bool state)
{
    (void)self;
    panel->SetTopmostPopup(state);
}

// @decomp va=0x14052c310 symbol=VPanelWrapper_SetPos status=cleaned name=VPanelWrapper::SetPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetPos(vgui::VPanelWrapper* self, vgui::VPanel* panel, int x, int y)
{
    (void)self;
    panel->SetPos(x, y);
}

// @decomp va=0x14052c330 symbol=VPanelWrapper_GetPos status=cleaned name=VPanelWrapper::GetPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_GetPos(vgui::VPanelWrapper* self, vgui::VPanel* panel, int& x, int& y)
{
    (void)self;
    panel->GetPos(x, y);
}

// @decomp va=0x14052c360 symbol=VPanelWrapper_GetPinOffset status=cleaned name=VPanelWrapper::vfunc_5 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_GetPinOffset(vgui::VPanelWrapper* self, vgui::VPanel* panel, float& x, float& y)
{
    (void)self;
    panel->GetPinOffset(x, y);
}

// @decomp va=0x14052c3e0 symbol=VPanelWrapper_SetSize status=cleaned name=VPanelWrapper::SetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetSize(vgui::VPanelWrapper* self, vgui::VPanel* panel, int wide, int tall)
{
    (void)self;
    panel->SetSize(wide, tall);
}

// @decomp va=0x14052c400 symbol=VPanelWrapper_GetSize status=cleaned name=VPanelWrapper::GetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_GetSize(vgui::VPanelWrapper* self, vgui::VPanel* panel, int& wide, int& tall)
{
    (void)self;
    panel->GetSize(wide, tall);
}

// @decomp va=0x14052c440 symbol=VPanelWrapper_SetMinimumSize status=cleaned name=VPanelWrapper::SetMinimumSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetMinimumSize(vgui::VPanelWrapper* self, vgui::VPanel* panel, int wide, int tall)
{
    (void)self;
    panel->SetMinimumSize(wide, tall);
}

// @decomp va=0x14052c460 symbol=VPanelWrapper_GetMinimumSize status=cleaned name=VPanelWrapper::GetMinimumSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_GetMinimumSize(vgui::VPanelWrapper* self, vgui::VPanel* panel, int& wide, int& tall)
{
    (void)self;
    panel->GetMinimumSize(wide, tall);
}

// @decomp va=0x14052c4a0 symbol=VPanelWrapper_GetAbsPos status=cleaned name=VPanelWrapper::GetAbsPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_GetAbsPos(vgui::VPanelWrapper* self, vgui::VPanel* panel, int& x, int& y)
{
    (void)self;
    panel->GetAbsPos(x, y);
}

// @decomp va=0x14052c4c0 symbol=VPanelWrapper_GetPosRelativeToRoot status=cleaned name=VPanelWrapper::vfunc_20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_GetPosRelativeToRoot(vgui::VPanelWrapper* self, vgui::VPanel* panel, int& x, int& y)
{
    (void)self;
    panel->GetPosRelativeToRoot(x, y);
}

// @decomp va=0x14052c5e0 symbol=VPanelWrapper_GetPoly status=cleaned name=VPanelWrapper::vfunc_25 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_GetPoly(vgui::VPanelWrapper* self, vgui::VPanel* panel, const vgui::PolyPoint*& verts, int& count)
{
    (void)self;
    panel->GetPoly(verts, count);
}

// @decomp va=0x14052c600 symbol=VPanelWrapper_SetPoly status=cleaned name=VPanelWrapper::vfunc_26 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetPoly(vgui::VPanelWrapper* self, vgui::VPanel* panel, const vgui::PolyPoint* verts, int count)
{
    (void)self;
    panel->SetPoly(verts, count);
}

// @decomp va=0x14052c650 symbol=VPanelWrapper_IsPointInsidePoly status=cleaned name=VPanelWrapper::vfunc_29 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanelWrapper_IsPointInsidePoly(vgui::VPanelWrapper* self, vgui::VPanel* panel, int x, int y)
{
    (void)self;
    return panel->IsPointInsidePoly(x, y);
}

// @decomp va=0x14052c7a0 symbol=VPanelWrapper_HasParent status=cleaned name=VPanelWrapper::HasParent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanelWrapper_HasParent(vgui::VPanelWrapper* self, vgui::VPanel* panel, vgui::VPanel* potentialParent)
{
    (void)self;
    if (!panel)
        return false;
    return panel->HasParent(potentialParent);
}

// @decomp va=0x14052c630 symbol=VPanelWrapper_SetRotation status=cleaned name=VPanelWrapper::vfunc_28 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetRotation(vgui::VPanelWrapper* self, vgui::VPanel* panel, int cx, int cy, float angle)
{
    (void)self;
    panel->SetRotation(cx, cy, angle);
}

// @decomp va=0x14052ccc0 symbol=VPanelWrapper_SetSkipChild status=cleaned name=VPanelWrapper::vfunc_85 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_SetSkipChild(vgui::VPanelWrapper* self, vgui::VPanel* panel, void* p, bool b1, bool b2)
{
    (void)self;
    panel->SetSkipChild(p, b1, b2);
}

// =========================================================================
// vgui::VPanel
// =========================================================================

// @decomp va=0x14052c090 symbol=VPanel_SetPopup status=cleaned name=vgui::VPanel::vfunc_7 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetPopup(vgui::VPanel* self, bool state)
{
    self->m_Flags = (self->m_Flags & ~0x04) | ((u8)state << 2);
}

// @decomp va=0x14052c0c0 symbol=VPanel_SetPopupMode status=cleaned name=vgui::VPanel::vfunc_61 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetPopupMode(vgui::VPanel* self, bool state)
{
    self->m_Flags = (self->m_Flags & ~0x20) | ((u8)state << 5);
}

// @decomp va=0x14052c160 symbol=VPanel_SetMouseInputEnabled status=cleaned name=vgui::VPanel::vfunc_53 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetMouseInputEnabled(vgui::VPanel* self, bool state)
{
    self->m_Flags = (self->m_Flags & ~0x10) | ((u8)state << 4);
}

// @decomp va=0x14052c180 symbol=VPanel_SetKeyBoardInputEnabled status=cleaned name=vgui::VPanel::vfunc_54 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetKeyBoardInputEnabled(vgui::VPanel* self, bool state)
{
    self->m_Flags = (self->m_Flags & ~0x08) | ((u8)state << 3);
}

// @decomp va=0x14052c210 symbol=VPanel_SetSkipChild status=cleaned name=vgui::VPanel::vfunc_64 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetSkipChild(vgui::VPanel* self, void* p, bool b1, bool b2)
{
    self->m_pSkipChild = p;
    self->m_bSkipFlag1 = b1;
    self->m_bSkipFlag2 = b2;
}

// @decomp va=0x14052af50 symbol=VPanel_SetInset status=cleaned name=vgui::VPanel::SetInset subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetInset(vgui::VPanel* self, int left, int top, int right, int bottom)
{
    self->m_InsetLeft = (s16)left;
    self->m_InsetTop = (s16)top;
    self->m_InsetRight = (s16)right;
    self->m_InsetBottom = (s16)bottom;
}

// @decomp va=0x14052c0e0 symbol=VPanel_IsFullyVisible status=cleaned name=vgui::VPanel::IsFullyVisible subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_IsFullyVisible(vgui::VPanel* self)
{
    vgui::VPanel* p = self;
    while (p)
    {
        if (!(p->m_Flags & 1))
            return false;
        p = p->m_pParent;
    }
    return true;
}

// @decomp va=0x14052af70 symbol=VPanel_GetInset status=cleaned name=vgui::VPanel::GetInset subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_GetInset(vgui::VPanel* self, int& left, int& top, int& right, int& bottom)
{
    left = self->m_InsetLeft;
    top = self->m_InsetTop;
    right = self->m_InsetRight;
    bottom = self->m_InsetBottom;
}

// @decomp va=0x14052abb0 symbol=VPanel_SetMinimumSize status=cleaned name=vgui::VPanel::SetMinimumSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetMinimumSize(vgui::VPanel* self, int wide, int tall)
{
    self->m_MinSizeX = (s16)wide;
    self->m_MinSizeY = (s16)tall;

    int curWide = self->m_SizeX;
    int curTall = self->m_SizeY;
    int newWide = (curWide >= wide) ? curWide : wide;
    int newTall = (curTall >= tall) ? curTall : tall;

    if (newWide != curWide || newTall != curTall)
        self->SetSize(newWide, newTall);
}

// @decomp va=0x14052ada0 symbol=VPanel_SetEnabled status=cleaned name=vgui::VPanel::SetEnabled subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetEnabled(vgui::VPanel* self, bool state)
{
    if (((self->m_Flags >> 1) & 1) != (u8)state)
    {
        self->m_Flags = (self->m_Flags & ~0x02) | ((u8)state << 1);
        self->m_pClient->OnEnabledChanged((self->m_Flags >> 1) & 1);
    }
}

// @decomp va=0x14052ae10 symbol=VPanel_GetPosRelativeToParent status=cleaned name=vgui::VPanel::vfunc_26 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_GetPosRelativeToParent(vgui::VPanel* self, int& x, int& y)
{
    int px, py;
    self->GetParent()->GetAbsPos(px, py);
    x = self->m_AbsPosX - px;
    y = self->m_AbsPosY - py;
}

// @decomp va=0x14052ab10 symbol=VPanel_SetSize status=cleaned name=vgui::VPanel::SetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetSize(vgui::VPanel* self, int wide, int tall)
{
    if (wide < self->m_MinSizeX)
        wide = self->m_MinSizeX;
    if (tall < self->m_MinSizeY)
        tall = self->m_MinSizeY;

    if (self->m_SizeX == wide && self->m_SizeY == tall)
        return;

    self->m_SizeX = (s16)wide;
    self->m_SizeY = (s16)tall;
    self->Solve();
    self->m_pClient->OnSizeChanged(wide, tall);
}
