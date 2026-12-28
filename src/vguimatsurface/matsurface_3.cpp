// Source Engine vguimatsurface: CMatSystemSurface, CTextureDictionary, CBitmapFont, CFont

#include "tier0/platform.h"
#include <stdarg.h>

#define VPAD1(n) virtual void _vp_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD8(n) VPAD4(n##_a) VPAD4(n##_b)
#define VPAD16(n) VPAD8(n##_a) VPAD8(n##_b)
#define VPAD32(n) VPAD16(n##_a) VPAD16(n##_b)

namespace matsurf3 {

struct FontCharKey {
    u32 m_nFont;
    u16 m_wChar;
};

struct IMaterialSystem3 {
    // slots 0..98 (99 slots)
    VPAD32(m0) VPAD32(m1) VPAD32(m2) VPAD1(m3_0) VPAD1(m3_1) VPAD1(m3_2)
    virtual void FlushHardware() = 0;                             // +0x318 (slot 99)
};

struct ITextureDictionary3 {
    VPAD1(d0) VPAD1(d1) VPAD1(d2)
    virtual bool IsValidId(int id) = 0;                           // +0x018 (slot 3)
    virtual void BindTextureToId(int id) = 0;                     // +0x020 (slot 4)
    virtual void BindTextureToIdEx(int id) = 0;                   // +0x028 (slot 5)
};

struct TexDictHolder3 {
    void** m_pVftable;
    u8 m_pad[0x38];
};

struct IBitmapFont3 {
    VPAD4(b0) VPAD1(b1)
    virtual void GetCharABCWidths(int ch, int& a, int& b, int& c) = 0; // +0x028 (slot 5)
};

struct IPanelEmbedded3 {
    virtual void* GetVPanel() = 0;                                // +0x000
};

struct TexEntry3 {
    float m_flS0;                 // +0x00
    float m_flT0;                 // +0x04
    float m_flS1;                 // +0x08
    float m_flT1;                 // +0x0c
    void* m_pMat;                 // +0x10
    void* m_pTex;                 // +0x18
    u32 m_nHash;                  // +0x20
    int m_nWidth;                 // +0x24
    int m_nHeight;                // +0x28
    u8 m_pad2c[0x24];             // sizeof = 0x50
};

struct TexDictList3 {
    TexEntry3* m_pElems;          // +0x00
};

struct CTextureDictionary3 : ITextureDictionary3 {
    TexDictList3 m_Textures;      // +0x08
};

struct CMatSystemSurface3 {
    u8 m_pad00[0x20];
    float m_flAlphaScale;         // +0x20
    u8 m_pad24[0x14];
    u8 m_nColorR;                 // +0x38
    u8 m_nColorG;                 // +0x39
    u8 m_nColorB;                 // +0x3a
    u8 m_nColorA;                 // +0x3b
    u8 m_pad3c[0x10104];
    s8 m_nStateFlags;             // +0x10140
};

struct FontFace3 {
    u8 m_pad00[0x40];
    int m_nAdvance;               // +0x40
};

struct CFont3 {
    u8 m_pad00[0x78];
    FontFace3* m_pFace78;         // +0x78
};

struct TexEntryFull3 {
    float m_flS0;                 // +0x00
    float m_flT0;                 // +0x04
    float m_flS1;                 // +0x08
    float m_flT1;                 // +0x0c
    u64 m_q10;                    // +0x10
    u64 m_q18;                    // +0x18
    u64 m_q20;                    // +0x20
    u32 m_dw28;                   // +0x28
    u8 m_pad2c[8];
    u32 m_nId34;                  // +0x34
    u32 m_nFlags38;               // +0x38
    u32 m_pad3c;
    u64 m_q40;                    // +0x40
    u16 m_wPrev48;                // +0x48
    u16 m_wNext4a;                // +0x4a
    u32 m_pad4c;                  // sizeof = 0x50
};

struct TexDictLL3 {
    TexEntryFull3* m_pElems;      // +0x00
    u8 m_pad08[0x10];
    u16 m_wHead18;                // +0x18
    u16 m_wTail1a;                // +0x1a
    u16 m_wFirstFree1c;           // +0x1c
    u16 m_wCount1e;               // +0x1e
};

struct CTextureDictionaryFull3 {
    void* m_pVftable;             // +0x00
    TexDictLL3 m_List;            // +0x08
};

struct SurfaceStackElem3 {
    u64 m_q00;                    // +0x00
    int m_nX08;                   // +0x08
    int m_nY0c;                   // +0x0c
    int m_nClip0_10;              // +0x10
    int m_nClip1_14;              // +0x14
    int m_nClip2_18;              // +0x18
    int m_nClip3_1c;              // +0x1c (sizeof = 0x20)
};

struct CMatSystemSurfaceStack3 {
    u8 m_pad00[0x18];
    int m_nTranslateX18;          // +0x18
    int m_nTranslateY1c;          // +0x1c
    u8 m_pad20[0xd0];
    SurfaceStackElem3* m_pStackF0; // +0xf0
    u8 m_padf8[0x10];
    int m_nStackCount108;         // +0x108
    u8 m_pad10c[0x1001c];
    int m_nBatchCount10128;       // +0x10128
};

struct ICommandLineSurf3 {
    VPAD8(cl0) VPAD1(cl1) VPAD1(cl2) VPAD1(cl3)
    virtual int FindParm58(const char* psz) = 0;                  // +0x058
};

struct FontSlot48_3 {
    u8 m_pad00[0x18];
    int m_nCount18;               // +0x18
    u32 m_pad1c;
    u64 m_q20;                    // +0x20
    int m_nTall28;                // +0x28
    u32 m_pad2c;                  // sizeof = 0x30
};

struct FontMgr3 {
    FontSlot48_3* m_pFonts;       // +0x00
};

struct ITexDictSetRGBA3 {
    // slot 14 = 0x70
    VPAD8(t0) VPAD4(t1) VPAD1(t2_0) VPAD1(t2_1)
    virtual void SetTextureRGBAEx70(int id, const u8* rgba, int w, int h, int fmt, int a6, int a7) = 0; // +0x070 (slot 14)
};

struct CBox4 {
    int xMin;
    int yMin;
    int xMax;
    int yMax;
};

} // namespace matsurf3

extern "C" {
extern int g_nSurfClip0_3;
extern int g_nSurfClip1_3;
extern int g_nSurfClip2_3;
extern int g_nSurfClip3_3;
extern u8 g_SurfCmdLineObj3[];
extern bool g_bSurfCmdLineInit3;
extern matsurf3::FontMgr3 g_FontMgrSurf3;

u16 TexList_AllocElem3(void* list);
void TexList_Unlink3(void* list, u16 idx);
void TexList_RemoveAll3(void* list);
void CMatSystemSurface_FlushBatch3(void* self);
void* Surf_Memmove3(void* dst, const void* src, u64 n);
void* FontMgr_CreateWin32Font3(void* mgr, const char* name, int tall, int weight, int blur, int scanlines, int flags);
bool FontSlot_AddGlyphSet3(void* slot, void* winFont, int minRange, int maxRange);

extern matsurf3::IMaterialSystem3* g_pMatSystem3;
extern matsurf3::TexDictHolder3 g_TexDictHolder3;
extern u32 g_RuiFontCvarFlags3;
extern u8* g_pRuiFontCvarObj3;
extern u16 (*g_pfnRuiGetFont3)(const char* name, const char* name2);
extern void (*g_pfnRuiMeasureText3)(const char* text, u16 font, float size, bool b, float* outW, float* outH);

void* Panel_IsWithinTraverse3(void* self, int x, int y, bool traversePopups);
void FontMgr_WideToUtf83(char* dst, const u16* src, int maxBytes);
void CMatSystemSurface_DrawFilledRect3(void* self, int x0, int y0, int x1, int y1);
void CMatSystemSurface_SetCurrentTex3(void* self, int id);
bool CMatSystemSurface_HandleDeviceEvent3(void* self, void* arg);
int CMatSystemSurface_DrawColoredTextV3(
    void* self, int font, int x, int y, int r, int g, int b, int a, int a9, float flScale, const char* fmt, va_list ap);
int FT_LoadGlyph3(void* font, u32 glyph, int flags);
int FT_GetGlyph3(void* face, void** outGlyph);
void FT_GlyphGetCBox3(void* glyph, int mode, matsurf3::CBox4* outBox);
void FT_DoneGlyph3(void* glyph);
void TexEntry_SetRGBAEx2_3(void* entry, int w, int h, const u8* rgba, int a5, int a6, int a7);
void TexEntry_SetRGBA_3(void* entry, const u8* rgba, int w, int h, int a5, int a6);
void TexEntry_BindMaterial3(void* entry, void* mat);
void CFont_Dtor3(void* self);
void CMatSystemSurface_Dtor3(void* self);
void MatSurf_Free3(void* p, u64 sz);
}

extern "C" {

// @decomp va=0x140536130 symbol=FontCharKey_Less status=matched name=FontCharKey_Less subsys=vgui_and_input
bool FontCharKey_Less(const matsurf3::FontCharKey* a, const matsurf3::FontCharKey* b) {
    u64 ka = ((u64)a->m_nFont << 32) | a->m_wChar;
    u64 kb = ((u64)b->m_nFont << 32) | b->m_wChar;
    return ka < kb;
}

// @decomp va=0x14053cd60 symbol=CMatEmbeddedPanel_IsWithinTraverse status=matched name=CMatEmbeddedPanel::vfunc_7 subsys=vgui_and_input
void* CMatEmbeddedPanel_IsWithinTraverse(
    matsurf3::IPanelEmbedded3* self, int x, int y, bool traversePopups) {
    void* res = Panel_IsWithinTraverse3(self, x, y, traversePopups);
    if (res == self->GetVPanel()) {
        return nullptr;
    }
    return res;
}

// @decomp va=0x140543750 symbol=CMatSystemSurface_GetRuiTextSize status=matched name=CMatSystemSurface::vfunc_95 subsys=vgui_and_input
void CMatSystemSurface_GetRuiTextSize(
    void* self, u16 ruiFont, const u16* text, int fontSize, bool proportional, int* outW, int* outH) {
    if (!ruiFont) {
        const char* ruiFontName;
        if (g_RuiFontCvarFlags3 & 0x1000) {
            ruiFontName = "FCVAR_NEVER_AS_STRING";
        } else {
            const char* s = *(const char**)(g_pRuiFontCvarObj3 + 0x58);
            ruiFontName = s ? s : "";
        }
        ruiFont = g_pfnRuiGetFont3(ruiFontName, ruiFontName);
    }
    char utf8[1024];
    FontMgr_WideToUtf83(utf8, text, sizeof(utf8));
    float fw, fh;
    g_pfnRuiMeasureText3(utf8, ruiFont, (float)fontSize, proportional, &fw, &fh);
    *outW = (int)fw;
    *outH = (int)fh;
}

void CMatSystemSurface_DrawTextV98_3(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8);

// @decomp va=0x140543a70 symbol=CMatSystemSurface_DrawText98 status=matched name=CMatSystemSurface::vfunc_98 subsys=vgui_and_input
void CMatSystemSurface_DrawText98(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, ...) {
    va_list ap;
    va_start(ap, a7);
    CMatSystemSurface_DrawTextV98_3(self, a2, a3, a4, a5, a6, a7, ap);
    va_end(ap);
}

} // extern "C"
