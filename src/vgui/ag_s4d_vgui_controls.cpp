// @decomp-ltcg
// VGUI control virtual functions: ListPanel, ScrollBarButton, AnimatingImagePanel,
// CheckButton, CBuildModeNavCombo, ListViewPanel, Slider, RichTextCommon,
// GuiMessageBox, and shared panel dispatch/layout overrides.

#include "tier0/platform.h"

namespace AgS4dVguiControls
{

struct IMemAlloc
{
    void** vtable;
    void* Alloc(size_t size)
    {
        typedef void* (*Fn)(IMemAlloc*, size_t);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
    void Free(void* ptr)
    {
        typedef void (*Fn)(IMemAlloc*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, ptr);
    }
};

struct IVGuiPanelMgr
{
    void** vtable;
    s32 GetItemId128()
    {
        typedef s32 (*Fn)(IVGuiPanelMgr*);
        return (*(Fn*)((u8*)vtable + 0x128))(this);
    }
    void GetItemText(char* buf, s32 maxLen, s32 itemId, void* arg)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, char*, s32, s32, void*);
        (*(Fn*)((u8*)vtable + 0x88))(this, buf, maxLen, itemId, arg);
    }
};

struct VGuiPanel
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    void Invalidate()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void SetVisible(bool b)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x78))(this, b);
    }
    void* GetParent170()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x170))(this);
    }
    void SendMessage1C0(void* msg)
    {
        typedef void (*Fn)(VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x1C0))(this, msg);
    }
    bool IsEnabled1F8()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    bool IsFlag1F8Int(s32 a)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this, a);
    }
    bool Func298()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x298))(this);
    }
    void Func398(bool a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, bool, s32);
        (*(Fn*)((u8*)vtable + 0x398))(this, a, b);
    }
    void OnKey410(u16 key)
    {
        typedef void (*Fn)(VGuiPanel*, u16);
        (*(Fn*)((u8*)vtable + 0x410))(this, key);
    }
    bool Func480()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x480))(this);
    }
    void SetChild790(VGuiPanel* a, void* msg, VGuiPanel* b, void* c)
    {
        typedef void (*Fn)(VGuiPanel*, VGuiPanel*, void*, VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x790))(this, a, msg, b, c);
    }
    void Func7F8()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x7F8))(this);
    }
    void Func838()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x838))(this);
    }
    void SetText840(const char* text, bool flag)
    {
        typedef void (*Fn)(VGuiPanel*, const char*, bool);
        (*(Fn*)((u8*)vtable + 0x840))(this, text, flag);
    }
    bool IsEdit8F0()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8F0))(this);
    }
    void Func8F0Int(s32 a)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x8F0))(this, a);
    }
    void OnBeforeSelect8F8()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x8F8))(this);
    }
    void OnSelect908(s32 idx)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x908))(this, idx);
    }
    bool Func930()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x930))(this);
    }
    bool Func950(s32 a)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x950))(this, a);
    }
    void SetState9A8(s32 idx, bool state)
    {
        typedef void (*Fn)(VGuiPanel*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x9A8))(this, idx, state);
    }
    void Release(s32 flags)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x08))(this, flags);
    }
    void SetKeyFocus(void* vpanel)
    {
        typedef void (*Fn)(VGuiPanel*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, vpanel);
    }
    s32 GetTime30()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
    void GetSize10(s32& w, s32& h)
    {
        typedef void (*Fn)(VGuiPanel*, s32&, s32&);
        (*(Fn*)((u8*)vtable + 0x10))(this, w, h);
    }
    void SetSize20(s32 w, s32 h)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x20))(this, w, h);
    }
    void* GetKey48(void* a, void* b)
    {
        typedef void* (*Fn)(VGuiPanel*, void*, void*);
        return (*(Fn*)((u8*)vtable + 0x48))(this, a, b);
    }
    bool IsFlag158(void* vp)
    {
        typedef bool (*Fn)(VGuiPanel*, void*);
        return (*(Fn*)((u8*)vtable + 0x158))(this, vp);
    }
    void SendKey6A0(void* vp, void* key)
    {
        typedef void (*Fn)(VGuiPanel*, void*, void*);
        (*(Fn*)((u8*)vtable + 0x6A0))(this, vp, key);
    }
};

struct ListPanel3b0 : public VGuiPanel
{
    u8         pad_008[0x148];
    VGuiPanel* m_pChildren[2]; // +0x150
    u8         pad_160[0x250];
    s32        m_nSelected;    // +0x3B0
};

struct SizeObj
{
    void** vtable;
    void ComputeSize()
    {
        typedef void (*Fn)(SizeObj*);
        (*(Fn*)((u8*)vtable + 0x10))(this);
    }
    u8  pad_008[0x20];
    s32 m_nWidth;  // +0x28
    s32 m_nHeight; // +0x2C
};

struct SizeOwner
{
    u8       pad_00[0x240];
    SizeObj* m_pSize; // +0x240
};

struct AnimImagePanel : public VGuiPanel
{
    u8  pad_008[0x274];
    s32 m_nCurFrame;   // +0x27C
    s32 m_nNextTime;   // +0x280
    s32 m_nFrameDelay; // +0x284
    u8  pad_288[0x18];
    s32 m_nNumFrames;  // +0x2A0
    u8  pad_2A4[0x0C];
    u8  m_bPlaying;    // +0x2B0
};

struct CheckBtn : public VGuiPanel
{
    u8 pad_008[0x46C];
    u8 m_bChecked; // +0x474
};

struct NavComboSub : public VGuiPanel
{
    u8  pad_008[0x350];
    s32 m_nSel; // +0x358
};

struct NavCombo : public VGuiPanel
{
    u8           pad_008[0x768];
    NavComboSub* m_pList; // +0x770
};

struct SliderPanel : public VGuiPanel
{
    u8         pad_008[0x2C0];
    VGuiPanel* m_pKnobA; // +0x2C8
    VGuiPanel* m_pKnobB; // +0x2D0
};

struct RichTextPanel
{
    void** vtable;
    u8  pad_08[0x281];
    u8  m_bEnabled;    // +0x289
    u8  pad_28A[0x06];
    u16* m_pChars;     // +0x290
    u8  pad_298[0x10];
    s32 m_nLen;        // +0x2A8
    u8  pad_2AC[0x50];
    s32 m_nCursorPos;  // +0x2FC
    u8  m_bDirty;      // +0x300
    u8  pad_301[0x03];
    s32 m_nSelStart;   // +0x304
    s32 m_nSelEnd;     // +0x308
};

struct MsgBoxPanel
{
    u8    pad_00[0x3D8];
    void* m_pKV; // +0x3D8
};

extern "C"
{
    extern VGuiPanel*     g_pInput_14d40b3b8;
    extern VGuiPanel*     g_pIVGui_14d40b358;
    extern VGuiPanel*     g_pSystem_14d40b370;
    extern IVGuiPanelMgr* g_pKeyValues_14d40b388;
    extern IMemAlloc      g_KVAlloc_141f105c0;

    extern bool  CheckPanel_1404c5740(void* vpanel);
    extern void  BuildMode_Update_1404ab7f0(VGuiPanel* self, const char* text, s32 flags);
    extern void* KV_InitBool_140472fb0(void* kv, const char* name, const char* key, bool val);
    extern void* KV_InitBoolInt_140472fb0(void* kv, const char* name, const char* key, s32 val);
    extern void* KV_InitStr_140472dc0(void* kv, const char* name, const char* key, const void* val);
    extern void  CheckBtn_SetState_140497b30(CheckBtn* self, bool state);
    extern void  NavCombo_OnChanged_14049c8c0(NavCombo* self, s32 sel);
    extern void  NavCombo_BaseKey_1404f75d0(NavCombo* self, u16 key);
    extern void  SliderBaseLayout_1404c91e0(SliderPanel* self);
    extern s32   iswspace_1411bbe04(u16 ch);
    extern void  StrFree_140473210(void* kv);
}

// @decomp va=0x1404b1da0 symbol=ListPanel_vfunc_290 status=cleaned name=vgui::ListPanel::vfunc_290 subsys=vgui_and_input
void ListPanel_vfunc_290(ListPanel3b0* self, s32 idx)
{
    if (self->m_nSelected != idx)
    {
        self->OnBeforeSelect8F8();
        self->OnSelect908(idx);
        for (int i = 0; i < 2; ++i)
        {
            if (self->m_pChildren[i])
                self->m_pChildren[i]->Release(3);
        }
    }
}

// @decomp va=0x1404c51b0 symbol=shared_vfunc_4c51b0 status=cleaned name=shared_vfunc_4c51b0 subsys=vgui_and_input
void shared_vfunc_4c51b0(VGuiPanel* self, s32 a, s32 b)
{
    if (!self->Func298() && self->Func480() && CheckPanel_1404c5740(self->GetVPanel()))
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)self->vtable + 0x390))(self, a, b);
    }
}

// @decomp va=0x1404c5220 symbol=shared_vfunc_4c5220 status=cleaned name=shared_vfunc_4c5220 subsys=vgui_and_input
void shared_vfunc_4c5220(VGuiPanel* self, s32 a, s32 b)
{
    if (!self->Func298() && self->Func480() && CheckPanel_1404c5740(self->GetVPanel()))
        self->Func398(a != 0, b);
}

// @decomp va=0x1404ab8e0 symbol=shared_vfunc_4ab8e0 status=cleaned name=shared_vfunc_4ab8e0 subsys=vgui_and_input
void shared_vfunc_4ab8e0(VGuiPanel* self, void* arg)
{
    IVGuiPanelMgr* sub = *(IVGuiPanelMgr**)((u8*)self + 0x288);
    s32 id = sub->GetItemId128();
    if (id != -1)
    {
        char buf[0x800];
        g_pKeyValues_14d40b388->GetItemText(buf, 0x800, id, arg);
        BuildMode_Update_1404ab7f0(self, buf, 0);
    }
}

// @decomp va=0x1404c8e70 symbol=shared_vfunc_4c8e70 status=cleaned name=shared_vfunc_4c8e70 subsys=vgui_and_input
void shared_vfunc_4c8e70(SizeOwner* self, s32* outW, s32* outH)
{
    SizeObj* s = self->m_pSize;
    if (s)
    {
        if (s->m_nWidth == -1 || s->m_nHeight == -1)
            s->ComputeSize();
        *outW = s->m_nWidth;
        *outH = s->m_nHeight;
        return;
    }
    *outW = 5;
    *outH = 5;
}

// @decomp va=0x1404e3890 symbol=ScrollBarButton_vfunc_112 status=cleaned name=ScrollBarButton::vfunc_112 subsys=vgui_and_input
void ScrollBarButton_vfunc_112(VGuiPanel* self, s32 btn)
{
    if (self->IsFlag1F8Int(btn) && self->Func950(btn) && self->Func930())
    {
        self->Func8F0Int(0);
        self->Invalidate();
        g_pInput_14d40b3b8->SetKeyFocus(nullptr);
    }
}

// @decomp va=0x1404a7e60 symbol=shared_vfunc_4a7e60 status=cleaned name=shared_vfunc_4a7e60 subsys=vgui_and_input
void shared_vfunc_4a7e60(VGuiPanel* self, void* arg)
{
    IVGuiPanelMgr* sub = *(IVGuiPanelMgr**)((u8*)self + 0x2F8);
    s32 id = sub->GetItemId128();
    if (id != -1)
    {
        char buf[0x800];
        g_pKeyValues_14d40b388->GetItemText(buf, 0x800, id, arg);
        self->SetText840(buf, true);
    }
}

// @decomp va=0x1404842f0 symbol=AnimatingImagePanel_vfunc_33 status=cleaned name=vgui::AnimatingImagePanel::vfunc_33 subsys=vgui_and_input
void AnimatingImagePanel_vfunc_33(AnimImagePanel* self)
{
    if (self->m_bPlaying)
    {
        if (g_pSystem_14d40b370->GetTime30() >= self->m_nNextTime)
        {
            self->m_nNextTime = g_pSystem_14d40b370->GetTime30() + self->m_nFrameDelay;
            ++self->m_nCurFrame;
            if (self->m_nCurFrame < 0 || self->m_nCurFrame >= self->m_nNumFrames)
                self->m_nCurFrame = 0;
            self->Invalidate();
        }
    }
}

// @decomp va=0x140498650 symbol=shared_vfunc_498650 status=cleaned name=shared_vfunc_498650 subsys=vgui_and_input
void shared_vfunc_498650(VGuiPanel* self)
{
    if (self->IsEnabled1F8())
    {
        self->SetState9A8(1, false);
        self->SetState9A8(3, true);
        self->SetState9A8(2, false);
    }
    else
    {
        self->SetState9A8(1, false);
        self->SetState9A8(3, false);
        self->SetState9A8(2, true);
    }
}

// @decomp va=0x14049ae00 symbol=CheckButton_vfunc_286 status=cleaned name=vgui::CheckButton::vfunc_286 subsys=vgui_and_input
void CheckButton_vfunc_286(CheckBtn* self, bool state)
{
    if (self->m_bChecked)
    {
        void* mem = g_KVAlloc_141f105c0.Alloc(0x50);
        void* kv = mem ? KV_InitBool_140472fb0(mem, "CheckButtonChecked", "state", state) : nullptr;
        self->SendMessage1C0(kv);
        CheckBtn_SetState_140497b30(self, state);
    }
}

// @decomp va=0x14049c840 symbol=CBuildModeNavCombo_vfunc_130 status=cleaned name=CBuildModeNavCombo::vfunc_130 subsys=vgui_and_input
void CBuildModeNavCombo_vfunc_130(NavCombo* self, u16 key)
{
    if (!self->IsEdit8F0() && key != 9)
    {
        s32 prev = self->m_pList->m_nSel;
        self->m_pList->OnKey410(key);
        if (self->m_pList->m_nSel != prev)
            NavCombo_OnChanged_14049c8c0(self, self->m_pList->m_nSel);
        else
            NavCombo_BaseKey_1404f75d0(self, key);
    }
    else
    {
        NavCombo_BaseKey_1404f75d0(self, key);
    }
}

// @decomp va=0x14049b8d0 symbol=CBuildModeNavCombo_vfunc_334 status=cleaned name=CBuildModeNavCombo::vfunc_334 subsys=vgui_and_input
void CBuildModeNavCombo_vfunc_334(NavCombo* self, void* text, void* data)
{
    void* mem = g_KVAlloc_141f105c0.Alloc(0x50);
    void* kv = mem ? KV_InitStr_140472dc0(mem, "SetText", "text", text) : nullptr;
    self->m_pList->SetChild790((VGuiPanel*)text, kv, self, data);
}

// @decomp va=0x14049f9b0 symbol=shared_vfunc_49f9b0 status=cleaned name=shared_vfunc_49f9b0 subsys=vgui_and_input
void shared_vfunc_49f9b0(VGuiPanel* self, void* a, void* b)
{
    if (!g_pIVGui_14d40b358->IsFlag158(a))
        b = ((VGuiPanel*)((u8*)self + 0x288))->GetKey48(a, b);
    void* vp = self->GetVPanel();
    VGuiPanel* parent = (VGuiPanel*)self->GetParent170();
    if (parent)
        parent->SendKey6A0(vp, b);
}

// @decomp va=0x1404b98c0 symbol=ListViewPanel_vfunc_110 status=cleaned name=vgui::ListViewPanel::vfunc_110 subsys=vgui_and_input
void ListViewPanel_vfunc_110(VGuiPanel* self, s32 code)
{
    if (code == 0x6C || code == 0x6D)
    {
        self->Func7F8();
        self->SetVisible(false);
        if (code == 0x6D)
        {
            void* mem = g_KVAlloc_141f105c0.Alloc(0x50);
            void* kv = mem ? KV_InitBoolInt_140472fb0(mem, "OpenContextMenu", "itemID", -1) : nullptr;
            self->SendMessage1C0(kv);
        }
    }
}

// @decomp va=0x1404ec940 symbol=Slider_vfunc_139 status=cleaned name=vgui::Slider::vfunc_139 subsys=vgui_and_input
void Slider_vfunc_139(SliderPanel* self)
{
    SliderBaseLayout_1404c91e0(self);
    self->Func838();
    VGuiPanel* a = self->m_pKnobA;
    if (a)
    {
        s32 w, h;
        a->GetSize10(w, h);
        a->SetSize20(w, h);
    }
    VGuiPanel* b = self->m_pKnobB;
    if (b)
    {
        s32 w, h;
        b->GetSize10(w, h);
        b->SetSize20(w, h);
    }
}

// @decomp va=0x1404dddb0 symbol=RichTextCommon_vfunc_111 status=cleaned name=vgui::RichTextCommon::vfunc_111 subsys=vgui_and_input
void RichTextCommon_vfunc_111(RichTextPanel* self, s32 code)
{
    if (!self->m_bEnabled || code != 0x6C)
        return;
    typedef void (*FnVoid)(void*);
    ((FnVoid)self->vtable[0x370 / 8])(self);
    ((FnVoid)self->vtable[0x8E8 / 8])(self);
    s32 start = self->m_nCursorPos;
    ((FnVoid)self->vtable[0x8E0 / 8])(self);
    s32 pos = self->m_nCursorPos;
    if (pos > 0 && pos - 1 < self->m_nLen && iswspace_1411bbe04(self->m_pChars[pos - 1]))
    {
        --self->m_nCursorPos;
        pos = pos - 1;
    }
    self->m_nSelStart = start;
    self->m_nSelEnd = pos;
    self->m_bDirty = 1;
}

// @decomp va=0x1404bea80 symbol=GuiMessageBox_vfunc_310 status=cleaned name=vgui::GuiMessageBox::vfunc_310 subsys=vgui_and_input
void GuiMessageBox_vfunc_310(MsgBoxPanel* self, const char* cmd)
{
    void* old = self->m_pKV;
    if (old)
    {
        StrFree_140473210(old);
        g_KVAlloc_141f105c0.Free(old);
    }
    void* mem = g_KVAlloc_141f105c0.Alloc(0x50);
    self->m_pKV = mem ? KV_InitStr_140472dc0(mem, "Command", "command", cmd) : nullptr;
}

} // namespace AgS4dVguiControls
