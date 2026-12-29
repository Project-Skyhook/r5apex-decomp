#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Low-branch and straight-line VGUI control helpers
// ---------------------------------------------------------------------------

namespace VguiStraightControlsImpl
{

struct ISurface
{
    virtual void vf000() = 0; virtual void vf008() = 0;
    virtual void SetPos(u64 vpanel, int x, int y) = 0;         // +0x10
    virtual void GetPos(u64 vpanel, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual void SetSize(u64 vpanel, int wide, int tall) = 0;  // +0x58
    virtual void GetSize(u64 vpanel, int& wide, int& tall) = 0;// +0x60
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0;
    virtual void Vf0b0(u64 vpanel, void* a, void* b, void* c, void* d) = 0; // +0xb0
    virtual void vf0b8() = 0;
    virtual void Vf0c0(u64 vpanel, void* a, void* b, void* c, void* d) = 0; // +0xc0
};

struct PanelBase
{
    virtual u64 GetVPanel() = 0;                                                         // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void SetBgColorOrInit() = 0;                                                 // +0x028
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0; virtual void vf068() = 0;
    virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void SetCursor(int cursor) = 0;                                              // +0x220
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0;
    virtual void SetPaintBackgroundEnabled(bool state) = 0;                              // +0x268
    virtual void SetPaintBorderEnabled(bool state) = 0;                                  // +0x270
};

struct FrameChildPanel : PanelBase
{
    u8 pad_008[0x890];
    virtual bool IsMaximizable() = 0;                                                    // +0x898
};

struct GripFrameObj
{
    void** vtbl;
    u8     pad_008[0x2f8];
    PanelBase* m_p0; // +0x300
    PanelBase* m_p1; // +0x308
    PanelBase* m_p2; // +0x310
    PanelBase* m_p3; // +0x318
    PanelBase* m_p4; // +0x320
    PanelBase* m_p5; // +0x328
    PanelBase* m_p6; // +0x330
    PanelBase* m_p7; // +0x338

    bool IsSizeable()
    {
        return reinterpret_cast<bool(*)(GripFrameObj*)>(vtbl[0x898 / 8])(this);
    }
};

struct GridSnapObj
{
    u8  pad_000[0x10];
    int m_nGridX; // +0x10
    int m_nGridY; // +0x14
};

struct LabelObj : PanelBase
{
#pragma pack(push, 1)
    u8   pad_008[0x278];
    u32  m_280;           // +0x280
    u8   pad_284[0x02c];
    u64  m_2b0;           // +0x2b0
    u32  m_disFg1;        // +0x2b8
    u32  m_disFg2;        // +0x2bc
    u8   pad_2c0[0x008];
    u32  m_2c8;           // +0x2c8
    u8   pad_2cc[0x004];
    s64  m_2d0;           // +0x2d0
    u64  m_2d8;           // +0x2d8
    u64  m_2e0;           // +0x2e0
    u64  m_2e8;           // +0x2e8
    u64  m_2f0;           // +0x2f0
    u8   pad_2f8;         // +0x2f8
    u16  m_2f9;           // +0x2f9
    u32  m_2fb;           // +0x2fb
    u8   pad_2ff;         // +0x2ff
    u16  m_300;           // +0x300
    u8   pad_302[2];
    u32  m_304;           // +0x304
    u64  m_308;           // +0x308
    u64  m_310;           // +0x310
#pragma pack(pop)
};

struct ListPanelCol
{
    void* pTextImage; // +0x00
    u8    pad_08[0x70];
};
static_assert(sizeof(ListPanelCol) == 0x78, "ListPanelCol must be 0x78");

struct ListPanelColWrap
{
    ListPanelCol* m_pData; // +0x00
};

struct ListPanelObj
{
    u8            pad_000[0x288];
    ListPanelCol* m_pColumns;       // +0x288
    u8            pad_290[0x040];
    u8*           m_pColOrder;      // +0x2d0
    u8            pad_2d8[0x120];
    void***       m_ppItemPtrTable; // +0x3f8
};

struct TextImageSlot
{
    u8 pad_00[0x34];
    int m_nWidth; // +0x34
    u8 pad_38[0x18];
    u8 m_flags;   // +0x50
};

struct PanelInner30
{
    u8 pad_00[0x78];
    u8 m_b78;     // +0x78
};

struct FrameSysBtnParent
{
    void** vtbl;
    bool IsSmallCaption()
    {
        return reinterpret_cast<bool(*)(FrameSysBtnParent*)>(vtbl[0x910 / 8])(this);
    }
};

struct FrameSysBtnObj
{
    void**         vtbl;          // +0x000
    u8             pad_008[0x28]; // +0x008
    PanelInner30*  m_p30;         // +0x030
    u8             pad_038[0x248];// +0x038
    u32            m_280;         // +0x280
    u8             pad_284[0x04]; // +0x284
    TextImageSlot* m_pTextImage;  // +0x288
    u8             pad_290[0x20]; // +0x290
    int            m_nPadX;       // +0x2b0
    int            m_nPadY;       // +0x2b4
    u8             pad_2b8[0x1b0];// +0x2b8
    u64            m_468;         // +0x468
    u64            m_470;         // +0x470
    u64            m_478;         // +0x478
    u64            m_480;         // +0x480
    u64            m_488;         // +0x488
    u8             m_490;         // +0x490

    u64 GetVPanel() { return reinterpret_cast<u64(*)(FrameSysBtnObj*)>(vtbl[0])(this); }
    void CallVf28() { reinterpret_cast<void(*)(FrameSysBtnObj*)>(vtbl[0x28 / 8])(this); }
};

} // namespace VguiStraightControlsImpl

using namespace VguiStraightControlsImpl;

extern "C"
{
    extern ISurface* g_pVGuiSurface;
    extern void* g_vtable_FrameSysBtn;
    void vsc_button_ctor(FrameSysBtnObj* self, FrameSysBtnParent* parent, const char* name, void* a4, void* a5, void* a6);
    void vsc_register_color_prop(LabelObj* self, u32* pField, const char* name);
}

// @decomp va=0x1404a4d60 symbol=Frame_UpdateGripCursors status=cleaned name=vgui::Frame::UpdateGripCursors subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_UpdateGripCursors(GripFrameObj* self)
{
    if (self->IsSizeable())
    {
        self->m_p0->SetCursor(11);
        self->m_p1->SetCursor(11);
        self->m_p2->SetCursor(10);
        self->m_p3->SetCursor(10);
        self->m_p4->SetCursor(8);
        self->m_p5->SetCursor(9);
        self->m_p6->SetCursor(9);
        self->m_p7->SetCursor(8);
        self->m_p7->SetPaintBorderEnabled(true);
        self->m_p7->SetPaintBackgroundEnabled(true);
    }
    else
    {
        self->m_p0->SetCursor(2);
        self->m_p1->SetCursor(2);
        self->m_p2->SetCursor(2);
        self->m_p3->SetCursor(2);
        self->m_p4->SetCursor(2);
        self->m_p5->SetCursor(2);
        self->m_p6->SetCursor(2);
        self->m_p7->SetCursor(2);
        self->m_p7->SetPaintBorderEnabled(false);
        self->m_p7->SetPaintBackgroundEnabled(false);
    }
}

// @decomp va=0x1404b0570 symbol=ListPanel_SetColumnText status=cleaned name=vgui::ListPanel::SetColumnText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_SetColumnText(ListPanelObj* self, int col, int row)
{
    void* pImg = self->m_pColumns[self->m_pColOrder[col]].pTextImage;
    void** vt = *reinterpret_cast<void***>(pImg);
    reinterpret_cast<void(*)(void*, int)>(vt[0x870 / 8])(pImg, -1);

    void* pImg2 = self->m_pColumns[self->m_pColOrder[col]].pTextImage;
    void** vt2 = *reinterpret_cast<void***>(pImg2);
    void* pItem = (*self->m_ppItemPtrTable)[row];
    reinterpret_cast<void(*)(void*, int, void*, int)>(vt2[0x828 / 8])(pImg2, 0, pItem, 0);
}

// @decomp va=0x1404c8b90 symbol=VGuiPanel_ForwardVf0c0 status=cleaned name=shared_vfunc_4c8b90 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_ForwardVf0c0(PanelBase* self, void* a, void* b, void* c, void* d)
{
    ISurface* s = g_pVGuiSurface;
    s->Vf0c0(self->GetVPanel(), a, b, c, d);
}

// @decomp va=0x1404c83c0 symbol=VGuiPanel_ForwardVf0b0 status=cleaned name=shared_vfunc_4c83c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_ForwardVf0b0(PanelBase* self, void* a, void* b, void* c, void* d)
{
    ISurface* s = g_pVGuiSurface;
    s->Vf0b0(self->GetVPanel(), a, b, c, d);
}
