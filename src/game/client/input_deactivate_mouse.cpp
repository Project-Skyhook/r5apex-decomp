#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct InputButtonState
{
    s32 m_x;
    s32 m_y;
    u8  m_pad08[0xE28];
};

struct CInputMouse
{
    u8               m_pad00[0x08];
    u8               m_bActive;        // +0x08
    u8               m_bDeactivated;   // +0x09
    u8               m_pad0A[0x0E];
    InputButtonState m_states[1];      // +0x18 (stride 0xE30)
    void*            m_pCursor;        // +0xE48
    void*            m_pClip;          // +0xE50
};

struct IInputSystemVtbl
{
    void* m_pad00[0x48 / 8];
    void  (*UnlockCursor)(void* self, void* handle);        // +0x48
    void* m_pad50;
    void* m_pad58;
    void  (*EnableInput)(void* self, void* ctx, bool on);   // +0x60
};

struct IInputSystem
{
    IInputSystemVtbl* vtbl;
};

struct ISurfaceVtbl
{
    void* m_pad00[0x150 / 8];
    void  (*GetScreenSize)(void* self, s32* w, s32* h);     // +0x150
};

struct ISurface
{
    ISurfaceVtbl* vtbl;
};
}

extern "C" IInputSystem* g_pInputSystem_14D40B350;
extern "C" ISurface*     g_pSurface_14D413E30;
extern "C" void CInput_ResetAccum_1407064C0(CInputMouse* self);

// @decomp va=0x140706330 symbol=CInput_DeactivateMouse_140706330 status=cleaned name=CInput::DeactivateMouse subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_DeactivateMouse_140706330(CInputMouse* self, bool bUnlockCursor)
{
    if (self->m_bDeactivated)
        return;
    if (self->m_bActive)
    {
        self->m_bDeactivated = 1;
        CInput_ResetAccum_1407064C0(self);
        g_pInputSystem_14D40B350->vtbl->EnableInput(g_pInputSystem_14D40B350, self->m_pCursor, false);
        for (s32 i = 0; i < static_cast<s32>(sizeof(self->m_states) / sizeof(self->m_states[0])); ++i)
        {
            InputButtonState* horizontal = (i == -1) ? &self->m_states[0] : &self->m_states[i];
            horizontal->m_x = 0;
            InputButtonState* verticalInput = (i == -1) ? &self->m_states[0] : &self->m_states[i];
            u64 verticalBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(verticalInput)));
            InputButtonState* vertical = reinterpret_cast<InputButtonState*>(verticalBits);
            vertical->m_y = 0;
        }
        s32 w, h;
        g_pSurface_14D413E30->vtbl->GetScreenSize(g_pSurface_14D413E30, &w, &h);
        if (bUnlockCursor && self->m_pClip)
        {
            g_pInputSystem_14D40B350->vtbl->UnlockCursor(g_pInputSystem_14D40B350, &self->m_pClip);
            self->m_pClip = nullptr;
        }
    }
    else
    {
        CInput_ResetAccum_1407064C0(self);
        g_pInputSystem_14D40B350->vtbl->EnableInput(g_pInputSystem_14D40B350, self->m_pCursor, false);
    }
}
