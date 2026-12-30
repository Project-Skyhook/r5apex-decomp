// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct IInputVtbl {
    void* pad0[21];
    void* (*GetAppModalSurface)(void* self);               // +0xA8
    void  (*SetAppModalSurface)(void* self, void* vp); // +0xB0
    void  (*ReleaseAppModalSurface)(void* self);               // +0xB8
};
struct IInput { IInputVtbl* vtbl; };
struct ISurfaceVtbl {
    void* pad0[111];
    void (*CalculateAlpha)(void* self, void* vp);          // +0x378
};
struct ISurface { ISurfaceVtbl* vtbl; };
struct VGuiFrame {
    void** vtable;
    u8     pad_08[0x370];
    float  m_flFadeOutTime; // +0x378
    u8     pad_37C[0x14];
    void*  m_pModal;       // +0x390
    u8     pad_398[4];
    u8     m_nFlagsA;      // +0x39C
    u8     m_nFlagsB;      // +0x39D
    void* GetVPanel() {
        typedef void* (*Fn)(VGuiFrame*);
        return reinterpret_cast<Fn>(vtable[0])(this);
    }
    void SetVisible(bool v) {
        typedef void (*Fn)(VGuiFrame*, bool);
        reinterpret_cast<Fn>(vtable[38])(this, v);
    }
    void DeletePanel() {
        typedef void (*Fn)(VGuiFrame*);
        reinterpret_cast<Fn>(vtable[86])(this);
    }
    void OnCommand() {
        typedef void (*Fn)(VGuiFrame*);
        reinterpret_cast<Fn>(vtable[241])(this);
    }
    void OnFinishedClose() {
        typedef void (*Fn)(VGuiFrame*);
        reinterpret_cast<Fn>(vtable[298])(this);
    }
};

extern "C" {
    extern IInput*   g_pIInput_14d40b3b8;
    extern ISurface* g_pISurface_14d40b3b0;
    void* GetAnimController_1404847a0();
    void  StartAnim_140487790(void* ctrl, void* panel, const char* name, float target, float delay, float dur, s32 interp, float param);
}
}

// @decomp va=0x1404a6f70 symbol=Frame_OnClose_1404A6F70 status=cleaned name=vgui::Frame::OnClose subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_OnClose_1404A6F70(VGuiFrame* self) {
    auto modal = g_pIInput_14d40b3b8->vtbl->GetAppModalSurface(g_pIInput_14d40b3b8);

    if (modal == self->GetVPanel()) {
        g_pIInput_14d40b3b8->vtbl->ReleaseAppModalSurface(g_pIInput_14d40b3b8);
        if (self->m_pModal) {
            g_pIInput_14d40b3b8->vtbl->SetAppModalSurface(g_pIInput_14d40b3b8, self->m_pModal);
            self->m_pModal = nullptr;
        }
    }
    self->OnCommand();
    if (self->m_flFadeOutTime != 0.0f && !(self->m_nFlagsB & 2)) {
        StartAnim_140487790(GetAnimController_1404847a0(), self, "alpha", 0.0f, 0.0f, self->m_flFadeOutTime, 0, 0.0f);
        self->m_nFlagsA |= 0x80;
        ISurface* surf = g_pISurface_14d40b3b0;
        ISurfaceVtbl* sVtbl = surf->vtbl;
        sVtbl->CalculateAlpha(surf, self->GetVPanel());
    } else {
        self->SetVisible(false);
        self->m_nFlagsA &= 0x3F;
        self->OnFinishedClose();
        if (self->m_nFlagsB & 1)
            self->DeletePanel();
    }
}
