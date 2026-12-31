// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Image;

struct Panel {
    void** vtbl;
};

struct Localize {
    void** vtbl;
    const wchar_t* Find(const char* token) {
        using Fn = const wchar_t* (*)(Localize*, const char*);
        return reinterpret_cast<Fn>(vtbl[0x58 / 8])(this, token);
    }
};

struct LabelPanel : Panel {
    u8 pad08[0x280];
    Image* m_pText;                                      // +0x288
    u8 pad290[0x69];
    bool m_bWrap;                                        // +0x2F9
    bool m_bCurWrap;                                     // +0x2FA
    bool m_bCenter;                                      // +0x2FB
    bool m_bCurCenter;                                   // +0x2FC
};

struct ListViewItem : LabelPanel {
    u8 pad300[0x38];
    void* m_pKV;                                         // +0x338
};

struct ListViewSlot {
    ListViewItem* m_pItem;                               // +0x00
    s32 m_nNext;                                         // +0x08
    s32 m_nPrev;                                         // +0x0C
};

struct ListViewPanel {
    u8 pad00[0x288];
    ListViewSlot* m_pSlots;                              // +0x288
    s32 m_nCapacity;                                     // +0x290
    u8 pad294[0x20];
    s32 m_nMaxIdx;                                       // +0x2B4
};

extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, s32);
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" void UpdateListViewItem_1404B7C00(ListViewItem*);

static FORCEINLINE void Label_SetTextCore(LabelPanel* self, const char* text, const char** args, s32 nargs) {
    if (!nargs)
        args = nullptr;
    SetText_1404FEE10(self->m_pText, text, args, nargs);
    void** vtbl = PointerOps::ThroughCarry(self->vtbl);
    u16 key;
    if (*text == '#') {
        const wchar_t* wide = g_Localize_14D40B388->Find(text);
        key = reinterpret_cast<u16 (*)(LabelPanel*, const wchar_t*)>(vtbl[0x880 / 8])(self, wide);
    } else {
        key = reinterpret_cast<u16 (*)(LabelPanel*, const char*)>(vtbl[0x888 / 8])(self, text);
    }
    reinterpret_cast<void (*)(LabelPanel*, u16)>(vtbl[0x800 / 8])(self, key);
    self->m_bCurWrap = self->m_bWrap;
    self->m_bCurCenter = self->m_bCenter;
    reinterpret_cast<void (*)(LabelPanel*, bool, bool)>(self->vtbl[0x240 / 8])(self, false, false);
}

}

// @decomp va=0x1404b8890 size=387 status=cleaned subsys=vgui_and_input symbol=ListViewPanel_UpdateItem_1404B8890
extern "C" DECOMP_NOINLINE void ListViewPanel_UpdateItem_1404B8890(ListViewPanel* self, s32 idx) {
    if (static_cast<u32>(idx) >= static_cast<u32>(self->m_nCapacity) || idx > self->m_nMaxIdx)
        return;
    ListViewSlot* slots = self->m_pSlots;
    s32 i = idx;
    if (slots[i].m_nNext == idx && slots[i].m_nPrev != idx)
        return;
    ListViewItem* item = PointerOps::ThroughSimd(slots)[i].m_pItem;
    const char* text = GetString_140474AE0(item->m_pKV, "text", "");
    Label_SetTextCore(item, text, nullptr, 0);
    reinterpret_cast<void (*)(ListViewItem*)>(item->vtbl[0x28 / 8])(item);
    reinterpret_cast<void (*)(ListViewItem*, s32)>(item->vtbl[0x870 / 8])(item, 1);
    reinterpret_cast<void (*)(ListViewItem*, s32, s32)>(item->vtbl[0x830 / 8])(item, 1, 5);
    Panel* img = reinterpret_cast<Panel* (*)(ListViewItem*)>(item->vtbl[0x868 / 8])(item);
    s32 w, h;
    reinterpret_cast<void (*)(Panel*, s32*, s32*)>(img->vtbl[0x10 / 8])(img, &w, &h);
    reinterpret_cast<void (*)(Panel*, s32, s32)>(img->vtbl[0x20 / 8])(img, w, h);
    UpdateListViewItem_1404B7C00(item);
    reinterpret_cast<void (*)(ListViewItem*)>(item->vtbl[0x878 / 8])(item);
    reinterpret_cast<void (*)(ListViewItem*, bool, bool)>(item->vtbl[0x240 / 8])(item, false, false);
}
