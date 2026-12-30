#include "panel_action_messages.h"

namespace
{
struct IInput
{
    void** vtable;
    bool IsKeyDown90(s32 code)
    {
        typedef bool (*Fn)(IInput*, s32);
        return (*(Fn*)((u8*)vtable + 0x90))(this, code);
    }
    void OnKeyCodeTyped1E8(s32 code)
    {
        typedef void (*Fn)(IInput*, s32);
        (*(Fn*)((u8*)vtable + 0x1E8))(this, code);
    }
};

struct ISurface
{
    void** vtable;
    void* GetModalSurface48()
    {
        typedef void* (*Fn)(ISurface*);
        return (*(Fn*)((u8*)vtable + 0x48))(this);
    }
    void PlaySound338(const char* name)
    {
        typedef void (*Fn)(ISurface*, const char*);
        (*(Fn*)((u8*)vtable + 0x338))(this, name);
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
    void NavigateNext80(s32 dir)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x80))(this, dir);
    }
    void NavigatePrev88(s32 dir)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x88))(this, dir);
    }
    void* NavFocusPrev5B8()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x5B8))(this);
    }
    void* NavFocusNext5C0()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x5C0))(this);
    }
};
struct Flags108Obj : public VGuiPanel
{
    u8 pad_008[0x100];
    u8 m_nFlags108; // +0x108
};

extern "C"
{
    extern IInput*          g_pInput_14d40b3b8;
    extern ISurface*        g_pSurface_14d40b3b0;
    extern s32              KeyCode_ToVirtual_1402298b0(s32 code);
    extern void*            KV_CtorInt_140472fb0(void* mem, const char* name, const char* key, s32 val);
    extern void             Panel_PostMsgFree_1404c4fb0(VGuiPanel* self, KeyValues* kv);
}
}

// @decomp va=0x1404c76a0 symbol=Panel_OnKeyTyped status=cleaned name=Panel_OnKeyTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_OnKeyTyped(Flags108Obj* self, s32 code)
{
    s32 vk = KeyCode_ToVirtual_1402298b0(code);
    if (self->m_nFlags108 & 8)
    {
        if ((u32)(code - 0x73) <= 0xC1 || (u32)(vk - 0x58) <= 3)
            return;
    }
    if (vk == 0x43)
    {
        bool shift = g_pInput_14d40b3b8->IsKeyDown90(0x4F) || g_pInput_14d40b3b8->IsKeyDown90(0x50);
        if (self->m_nFlags108 & 8)
        {
            if (shift)
            {
                if (self->NavFocusPrev5B8())
                    g_pSurface_14d40b3b0->PlaySound338("Menu.Focus");
                return;
            }
            if (self->NavFocusNext5C0())
                g_pSurface_14d40b3b0->PlaySound338("Menu.Focus");
        }
        else if (shift)
        {
            self->NavigateNext80(0);
        }
        else
        {
            self->NavigatePrev88(0);
        }
        return;
    }
    auto modal = g_pSurface_14d40b3b0->GetModalSurface48();

    if (self->GetVPanel() == modal)
        g_pInput_14d40b3b8->OnKeyCodeTyped1E8(code);
    void* raw = g_KeyValuesSystem_141F105C0.AllocKeyValuesMemory(0x50);
    KeyValues* kv = raw ? (KeyValues*)KV_CtorInt_140472fb0(raw, "KeyCodeTyped", "code", code) : nullptr;
    Panel_PostMsgFree_1404c4fb0(self, kv);
}
