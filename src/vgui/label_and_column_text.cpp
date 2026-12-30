#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ILocalizeVtbl
{
    u8 m_pad00[0x58];
    const void* (*Find)(void* self, const char* token);
};

struct ILocalize
{
    ILocalizeVtbl* vtbl;
};

struct LabelVtbl
{
    u8 m_pad00[0x28];
    void (*InvalidateLayout)(void* self);
    u8 m_pad30[0x210];
    void (*SetBounds)(void* self, s32 x, s32 y);
    u8 m_pad248[0x5B8];
    void (*SizeToContents)(void* self, u16 len);
    u8 m_pad808[0x78];
    s32 (*SetTextW)(void* self, const void* text);
    s32 (*SetTextA)(void* self, const char* text);
};

struct Label
{
    LabelVtbl* vtbl;
    u8 m_pad08[0x280];
    void* m_pTextImage;  // +0x288
    u8 m_pad290[0x69];
    u8 m_bFlag2F9;       // +0x2F9
    u8 m_bFlag2FA;       // +0x2FA
    u8 m_bFlag2FB;       // +0x2FB
    u8 m_bFlag2FC;       // +0x2FC
};

extern "C" ILocalize* g_pLocalize_14D40B388;
extern "C" void TextImage_Resize_1404FEE10(void* image, const char* text, const void* params, size_t count);

struct ListColumn
{
    Label* header;
    byte padding[0x70];
};

struct ListPanel
{
    byte reserved[0x288];
    ListColumn* columns;
    byte padding[0x40];
    byte* order;
};

FORCEINLINE void SetLabelText(Label* label, const char* text, const void* params, size_t count)
{
    TextImage_Resize_1404FEE10(label->m_pTextImage, text, !count ? nullptr : params, count);

    LabelVtbl* vtbl = label->vtbl;
    s32 len;
    if (text[0] == '#')
        len = vtbl->SetTextW(label, g_pLocalize_14D40B388->vtbl->Find(g_pLocalize_14D40B388, text));
    else
        len = vtbl->SetTextA(label, text);

    vtbl->SizeToContents(label, static_cast<u16>(len));
    label->m_bFlag2FA = label->m_bFlag2F9;
    label->m_bFlag2FC = label->m_bFlag2FB;
    label->vtbl->SetBounds(label, 0, 0);
    label->vtbl->InvalidateLayout(label);
}

}

// @decomp va=0x1404b0450 symbol=ListPanel_SetColumnHeaderText_1404B0450 status=cleaned name=vgui::ListPanel::SetColumnHeaderText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_SetColumnHeaderText_1404B0450(ListPanel* panel, int column, const char* text)
{
    Label* label = panel->columns[panel->order[column]].header;
    text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(text))));
    SetLabelText(label, text, nullptr, 0);
}

// @decomp va=0x1404ab740 symbol=Label_SetText_1404AB740 status=cleaned name=vgui::Label::SetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_SetText_1404AB740(Label* label, const char* text, const void* params, size_t count)
{
    text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(text))));
    SetLabelText(label, text, params, count);
}
