#include "tier0/platform.h"

namespace
{
struct SecListOwner
{
    struct Methods
    {
        void* slots[0x408 / 8];
        void  (*OnKey)(SecListOwner*, s32);
    }* methods;
    u8 pad_08[0x36b];
    u8 enabled; // +0x373
    u8 pad_374[0x0c];
    u8 singleClickEdit; // +0x380
};

struct ItemButton
{
    u8            pad_00[0x320];
    SecListOwner* list;    // +0x320
    u8            pad_328[0x08];
    s32           activeColumn;  // +0x330
    u8            pad_334[0x57];
    u8            playClickSound;    // +0x38b
    u8            pad_38c[4];
    u8            soundColumns; // +0x390
};

struct SoundSys
{
    struct Methods
    {
        void* slots[0x338 / 8];
        void  (*PlayUISound)(SoundSys*, const char*);
    }* methods;
};

extern "C"
{
    extern SoundSys* g_pSoundSys_14D40B3B0;
    s32  HitColumn_1404E7BC0(ItemButton* self);
    void Section_Select_1404EB0A0(SecListOwner* list, ItemButton* btn);
}
}

// @decomp va=0x1404e7dd0 size=286 symbol=CItemButton_vfunc_111 status=cleaned name=vgui::CItemButton::vfunc_111 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CItemButton_vfunc_111(ItemButton* self, s32 key)
{
    SecListOwner* list = self->list;
    if (!list || !list->enabled)
        return;
    if (key == 0x6c)
    {
        if (!list->singleClickEdit)
        {
            self->activeColumn = HitColumn_1404E7BC0(self);
            self->list->methods->OnKey(self->list, 0x40);
            self->activeColumn = -1;
        }
    }
    else
    {
        if (key == 0x6d && list->singleClickEdit)
        {
            Section_Select_1404EB0A0(list, self);
            s32 hit = HitColumn_1404E7BC0(self);
            self->activeColumn = hit;
            if (hit != -1)
            {
                self->list->methods->OnKey(self->list, 0x6d);
                s32 col = self->activeColumn;
                if (col >= 0 && self->playClickSound && ((1u << col) & self->soundColumns))
                    g_pSoundSys_14D40B3B0->methods->PlayUISound(g_pSoundSys_14D40B3B0, "UI_Menu_Accept");
            }
            self->activeColumn = -1;
        }
        Section_Select_1404EB0A0(self->list, self);
    }
    Section_Select_1404EB0A0(self->list, self);
}
