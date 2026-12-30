#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ISurfacePos
{
    void** volatile vtable;
    void GetPos(s32 id, s32* x, s32* y)
    {
        typedef void (*Fn)(ISurfacePos*, s32, s32*, s32*);
        reinterpret_cast<Fn>(vtable[0x558 / 8])(this, id, x, y);
    }
};

struct VPanel
{
    void** volatile vtable;
    bool IsPopup()
    {
        typedef bool (*Fn)(VPanel*);
        return reinterpret_cast<Fn>(vtable[0x30 / 8])(this);
    }
    void OnMoved()
    {
        typedef void (*Fn)(VPanel*);
        reinterpret_cast<Fn>(vtable[0x120 / 8])(this);
    }
    u8  pad_008[0x44];
    s16 m_nPosX;     // +0x4C
    s16 m_nPosY;     // +0x4E
    u8  pad_050[0x40];
    s32 m_nPopupId;  // +0x90
};
extern "C" ISurfacePos* g_Surface_14D410958;
}

// @decomp va=0x14052aa30 symbol=VPanel_SetPos status=cleaned name=vgui::VPanel::vfunc_11 subsys=vgui_and_input
extern "C" void VPanel_SetPos(VPanel* self, s32 x, s32 y)
{
    if (self->m_nPopupId != -1 && self->IsPopup())
    {
        s32 sx, sy;
        g_Surface_14D410958->GetPos(self->m_nPopupId, &sx, &sy);
        x += sx;
        y += sy;
    }
    if (self->m_nPosX == x && self->m_nPosY == y)
        return;
    self->m_nPosX = static_cast<s16>(x);
    static_cast<volatile VPanel*>(self)->m_nPosY = static_cast<s16>(y);
    self->OnMoved();
}
