// @decomp-ltcg
#include <string.h>
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

struct HeaderPanel;
struct HeaderPanelVTable
{
    u8 pad[0x240];
    void (*InvalidateLayout)(HeaderPanel*, bool, bool);
};
struct HeaderPanel
{
    HeaderPanelVTable* vtbl;
};

extern "C" wchar_t* CopyText_1411BC214(wchar_t*, const wchar_t*, size_t);

struct SectionCol {
    char m_szName[0x20];
    wchar_t m_szText[0x40];
    u8 pad_A0[0x0C];
}; // size 0xAC

struct SectionHeader {
    s32 m_nId;           // +0x00
    u32 m_pad04;
    HeaderPanel* m_pHeader;   // +0x08
    SectionCol* m_pCols; // +0x10
    u8 pad_18[0x10];
    s32 m_nColCount;     // +0x28
    u8 pad_2C[0x0C];
}; // size 0x38

struct SectionedListPanel {
    u8 pad_000[0x298];
    SectionHeader* m_pSections; // +0x298
    u8 pad_2A0[0x10];
    s32 m_nSectionCount;        // +0x2B0
};

// @decomp va=0x1404e9f00 size=260 status=cleaned symbol=SectionedListPanel__vfunc_247 name=SectionedListPanel::SetColumnText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool SectionedListPanel__vfunc_247(SectionedListPanel* self, s32 sectionId, const char* colName, const wchar_t* text) {
    s32 secIdx = -1;
    for (s32 i = 0; i < self->m_nSectionCount; ++i) {
        if (self->m_pSections[i].m_nId == sectionId) {
            secIdx = i;
            break;
        }
    }
    if (secIdx < 0)
        return false;
    SectionHeader* sec = &self->m_pSections[secIdx];
    s32 colIdx = 0;
    for (; colIdx < sec->m_nColCount; ++colIdx) {
        if (Compare_140466D30(sec->m_pCols[colIdx].m_szName, colName) == 0)
            break;
    }
    if (colIdx < 0)
        return false;
    if (colIdx >= sec->m_nColCount)
        return false;
    SectionCol* col = &sec->m_pCols[colIdx];
    CopyText_1411BC214(col->m_szText, text, 0x40);
    col->m_szText[63] = 0;
    sec->m_pHeader->vtbl->InvalidateLayout(sec->m_pHeader, false, false);
    return true;
}
}
