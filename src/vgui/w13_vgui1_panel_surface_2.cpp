#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Additional VGUI panel/control forwarders and setters
// ---------------------------------------------------------------------------

namespace PanelSurfaceExtImpl
{

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void GetSize(u64 vpanel, int& w, int& h) = 0;                  // +0x060
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0;
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0;
    virtual void* FindChildByName(const char* name, void* parent) = 0;     // +0x270
};

struct ISurfaceMisc
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void UnlockCursor(u64 vpanel) = 0;                             // +0x0b0
};

struct TextImageSlot
{
    u8  pad_00[0x34];
    int m_nWidth; // +0x34
    u8  pad_38[0x18];
    u8  m_flags;  // +0x50
};

struct LabelObj
{
    virtual u64 GetVPanel() = 0;
    u8             pad_008[0x280];
    TextImageSlot* m_pTextImage; // +0x288
    u8             pad_290[0x020];
    int            m_nInsetX;    // +0x2b0
    int            m_nInsetY;    // +0x2b4
};

struct INameConsumer
{
    virtual void vf000() = 0; virtual void vf008() = 0;
    virtual void SetTarget(void* p) = 0; // +0x10
};

struct NamedPanelObj
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void* GetParentPanel() = 0; // +0x100
    u8            pad_008[0x280];
    u8            m_consumer[8];        // +0x288
};

struct MsgBoxObj
{
    void** vtbl;
    u64 GetVPanel() { return reinterpret_cast<u64(*)(MsgBoxObj*)>(vtbl[0])(this); }
    void CallVf9a0() { reinterpret_cast<void(*)(MsgBoxObj*)>(vtbl[0x9a0 / 8])(this); }
};

struct ComboInner
{
    u8  pad_000[0x350];
    u8  m_flags350; // +0x350
    u8  pad_351[0x027];
    int m_nVal378;  // +0x378
};

struct NavComboObj
{
    u8          pad_000[0x770];
    ComboInner* m_pInner; // +0x770
};

} // namespace PanelSurfaceExtImpl

using namespace PanelSurfaceExtImpl;

extern "C"
{
    extern IPanelVGui* g_pVGuiPanel;
    extern ISurfaceMisc* g_pVGuiSurf;
    void pse_combo_base_call(NavComboObj* self, bool b, int v);
}

// @decomp va=0x14049f030 symbol=VGuiPanel_BindChildByName status=cleaned name=vgui::Panel::BindChildByName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_BindChildByName(NamedPanelObj* self, const char* name)
{
    IPanelVGui* p = g_pVGuiPanel;
    void* target = p->FindChildByName(name, self->GetParentPanel());
    reinterpret_cast<INameConsumer*>(&self->m_consumer)->SetTarget(target);
}
