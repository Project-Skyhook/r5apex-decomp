// CLoadingDiscPanel::SetText label update.
#include "tier0/platform.h"

namespace LoadingDiscSetTextImpl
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

struct CLoadingDiscPanel
{
    u8 m_pad00[0x2D0];
    Label* m_pLabel; // +0x2D0
};

extern "C" ILocalize* g_pLocalize_14D40B388;
extern "C" void TextImage_Resize_1404FEE10(void* img, const char* text, s32 a, s32 b);
} // namespace LoadingDiscSetTextImpl

using namespace LoadingDiscSetTextImpl;

// @decomp va=0x14074dbb0 symbol=LoadingDiscPanel_SetText_14074DBB0 status=cleaned name=CLoadingDiscPanel::vfunc_264 subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadingDiscPanel_SetText_14074DBB0(CLoadingDiscPanel* self, const char* text)
{
    Label* label = self->m_pLabel;
    TextImage_Resize_1404FEE10(label->m_pTextImage, text, 0, 0);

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
