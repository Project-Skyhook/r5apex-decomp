// Client modal panel hide and unpause handling.
#include "tier0/platform.h"

namespace ClientModalPanelHide
{
struct GameRulesState
{
    u8 m_pad00[0x3c];
    s32 m_nMode;              // +0x3c
};

struct IPanelVtbl
{
    u64 (*GetVPanel)(void* self);                 // +0x00
    u8 m_pad08[0x128];
    void (*SetVisible)(void* self, bool visible); // +0x130
    bool (*IsVisible)(void* self);                // +0x138
};

struct IPanel
{
    IPanelVtbl* vtbl;
    u8 m_pad08[0x3b0];
    u64 m_hPrevFocus;         // +0x3b8
    u8 m_bHasFocus;           // +0x3c0
    u8 m_pad3c1[0x07];
    u64 m_hAppModal;          // +0x3c8
};

struct IInputVtbl
{
    u8 m_pad00[0xb0];
    void (*SetAppModalSurface)(void* self, u64 vpanel); // +0xb0
    void (*ReleaseAppModalSurface)(void* self);         // +0xb8
};

struct IInput
{
    IInputVtbl* vtbl;
};

struct IGameUIVtbl
{
    u8 m_pad00[0x38];
    void (*OnUnpause)(void* self);                // +0x38
};

struct IGameUI
{
    IGameUIVtbl* vtbl;
};

struct IEngineUIVtbl
{
    u8 m_pad00[0xb8];
    void (*ClientCmd)(void* self, const char* cmd); // +0xb8
    u8 m_padc0[0x568];
    bool (*IsInGame)(void* self);                   // +0x628
};

struct IEngineUI
{
    IEngineUIVtbl* vtbl;
};

struct PanelStack
{
    IPanel** m_pMemory;
    u8 m_pad08[0x10];
    s32 m_Size;
};

extern "C" u8 g_bUpdatingModal_14D46CBD9;
extern "C" PanelStack g_ModalStack_1647B5680;
extern "C" IPanel* g_pTopModal_1422C75F8;
extern "C" void* g_pPauseCheck_14D4DCFE8;
extern "C" IGameUI* g_pGameUI_14D4EC358;
extern "C" IEngineUI* g_pEngineUI_14D415040;
extern "C" GameRulesState* g_pGameMode_14171F448;
extern "C" IInput* g_pInput_14D40B3B8;

extern "C" bool ShouldSkipPause_14092B0E0(void* obj);
extern "C" void ModalDeactivate_140786680(IPanel* panel);
} // namespace ClientModalPanelHide

using namespace ClientModalPanelHide;

// @decomp va=0x1407868b0 symbol=ModalPanel_Hide_1407868B0 status=cleaned name=ModalPanel::Hide subsys=client_entities
extern "C" DECOMP_NOINLINE void ModalPanel_Hide_1407868B0(IPanel* self)
{
    g_bUpdatingModal_14D46CBD9 = 1;
    if (self->m_bHasFocus)
    {
        g_pInput_14D40B3B8->vtbl->ReleaseAppModalSurface(g_pInput_14D40B3B8);
        self->m_hAppModal = 0;
    }
    self->m_hPrevFocus = 0xFFFFFFFFFFFFFFFFull;
    ModalDeactivate_140786680(self);

    if (self->vtbl->IsVisible(self))
    {
        self->vtbl->SetVisible(self, false);

        s32 found = -1;
        for (s32 i = 0; i < g_ModalStack_1647B5680.m_Size; ++i)
        {
            if (g_ModalStack_1647B5680.m_pMemory[i] == self)
            {
                found = i;
                break;
            }
        }
        if (found != -1 && g_ModalStack_1647B5680.m_Size > 0)
        {
            s32 last = g_ModalStack_1647B5680.m_Size - 1;
            if (found != last)
                g_ModalStack_1647B5680.m_pMemory[found] = g_ModalStack_1647B5680.m_pMemory[last];
            --g_ModalStack_1647B5680.m_Size;
        }

        if (g_ModalStack_1647B5680.m_Size <= 0)
        {
            if (!ShouldSkipPause_14092B0E0(g_pPauseCheck_14D4DCFE8))
            {
                g_pGameUI_14D4EC358->vtbl->OnUnpause(g_pGameUI_14D4EC358);
                if (g_pEngineUI_14D415040->vtbl->IsInGame(g_pEngineUI_14D415040) &&
                    g_pGameMode_14171F448 && g_pGameMode_14171F448->m_nMode == 3)
                {
                    g_pEngineUI_14D415040->vtbl->ClientCmd(g_pEngineUI_14D415040, "unpause nomsg");
                }
            }
        }

        if (g_ModalStack_1647B5680.m_Size > 0)
        {
            IPanel* top = g_ModalStack_1647B5680.m_pMemory[g_ModalStack_1647B5680.m_Size - 1];
            g_pTopModal_1422C75F8 = top;
            if (top->m_bHasFocus)
            {
                IInput* input = g_pInput_14D40B3B8;
                input->vtbl->SetAppModalSurface(input, top->vtbl->GetVPanel(top));
            }
        }
    }
    g_bUpdatingModal_14D46CBD9 = 0;
}
