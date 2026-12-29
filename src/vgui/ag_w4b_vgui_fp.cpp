// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
// VGUI controls compiled with /fp:precise: ListPanel and SectionedListPanel.

#include <stdint.h>
#include <math.h>
#include "tier0/platform.h"

namespace AgW4bVguiFp {

struct IMemAlloc {
    void** vtable;
    void* Alloc(size_t n) {
        typedef void* (*Fn)(IMemAlloc*, size_t);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x08))(this, n);
    }
};

struct IInputPanel {
    void** vtable;
    void* GetPanel(void* hPanel) {
        typedef void* (*Fn)(IInputPanel*, void*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x98))(this, hPanel);
    }
};

struct IVGuiPanel {
    void** vtable;
    void* CastPanel(void* p, void* tag) {
        typedef void* (*Fn)(IVGuiPanel*, void*, void*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x270))(this, p, tag);
    }
};

struct ISystem {
    void** vtable;
    double GetTime() {
        typedef double (*Fn)(ISystem*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x28))(this);
    }
};

struct ScrollBar {
    void** vtable;
    s32 GetValue() {
        typedef s32 (*Fn)(ScrollBar*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x780))(this);
    }
    void SetValue(s32 val) {
        typedef void (*Fn)(ScrollBar*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x778))(this, val);
    }
};

struct ListPanelBase {
    u8 pad_00[0x348];
    void* m_hSecParent;   // +0x348 (SectionedListPanel)
    u8 pad_350[0x10];
    ScrollBar* m_pSecBar; // +0x360 (SectionedListPanel)
    u8 pad_368[0x10];
    ScrollBar* m_pBar;    // +0x378 (ListPanel)
    u8 pad_380[0x88];
    void* m_hParent;      // +0x408 (ListPanel)
};

struct ListPanelThink {
    u8 pad_00[0x378];
    ScrollBar* m_pVBar;      // +0x378
    u8 pad_380[0x44];
    float m_flScrollScale;   // +0x3C4
    float m_flScrollAccum;   // +0x3C8
    float m_flScrollVel;     // +0x3CC
    u8 pad_3D0[0x48];
    double m_dLastThinkTime; // +0x418
};

struct KeyValues;

extern IMemAlloc g_MemAlloc;
extern IInputPanel* g_pVGuiInput;
extern IVGuiPanel* g_pVGuiPanel;
extern ISystem* g_pVGuiSystem;
extern u8 g_PanelCastTag[];

KeyValues* KeyValues_CtorInt(KeyValues* self, const char* setName, const char* firstKey, s32 firstValue);
void Panel_PostMessage(void* self, KeyValues* msg);
void Panel_OnThink(void* self);

extern "C" {

// @decomp va=0x1404b3d20 symbol=AgW4b_ListPanel_OnMouseWheeled status=cleaned name=vgui::ListPanel::OnMouseWheeled subsys=vgui_and_input
void AgW4b_ListPanel_OnMouseWheeled(ListPanelBase* self, s32 delta) {
    if (self->m_hParent != reinterpret_cast<void*>(-1)) {
        void* p = g_pVGuiInput->GetPanel(self->m_hParent);
        if (p && g_pVGuiPanel->CastPanel(p, g_PanelCastTag)) {
            KeyValues* kv = static_cast<KeyValues*>(g_MemAlloc.Alloc(0x50));
            if (kv) {
                kv = KeyValues_CtorInt(kv, "MouseWheeled", "delta", delta);
                Panel_PostMessage(self, kv);
            } else {
                Panel_PostMessage(self, kv);
            }
            return;
        }
    }
    s32 val = self->m_pBar->GetValue();
    val -= delta * 3;
    self->m_pBar->SetValue(val);
}

// @decomp va=0x1404ea7c0 symbol=AgW4b_SectionedListPanel_OnMouseWheeled status=cleaned name=vgui::SectionedListPanel::OnMouseWheeled subsys=vgui_and_input
void AgW4b_SectionedListPanel_OnMouseWheeled(ListPanelBase* self, s32 delta) {
    if (self->m_hSecParent != reinterpret_cast<void*>(-1)) {
        void* p = g_pVGuiInput->GetPanel(self->m_hSecParent);
        if (p && g_pVGuiPanel->CastPanel(p, g_PanelCastTag)) {
            KeyValues* kv = static_cast<KeyValues*>(g_MemAlloc.Alloc(0x50));
            if (kv) {
                kv = KeyValues_CtorInt(kv, "MouseWheeled", "delta", delta);
                Panel_PostMessage(self, kv);
            } else {
                Panel_PostMessage(self, kv);
            }
            return;
        }
    }
    s32 val = self->m_pSecBar->GetValue();
    val -= delta * 60;
    self->m_pSecBar->SetValue(val);
}

// @decomp va=0x1404b3fd0 symbol=AgW4b_ListPanel_OnThink status=cleaned name=vgui::ListPanel::OnThink subsys=vgui_and_input
void AgW4b_ListPanel_OnThink(ListPanelThink* self) {
    double now = g_pVGuiSystem->GetTime();
    float dt = static_cast<float>(static_cast<float>(now) - self->m_dLastThinkTime);
    self->m_flScrollAccum += (self->m_flScrollVel * self->m_flScrollScale) * dt;
    double absAccum = fabs(static_cast<double>(self->m_flScrollAccum));
    if (static_cast<float>(absAccum) > 1.0f) {
        s32 cur = self->m_pVBar->GetValue();
        self->m_pVBar->SetValue(static_cast<s32>(static_cast<float>(cur) + self->m_flScrollAccum));
        self->m_flScrollAccum = 0.0f;
    }
    self->m_dLastThinkTime = now;
    Panel_OnThink(self);
}

} // extern "C"

} // namespace AgW4bVguiFp
