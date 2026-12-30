// Source Engine inputsystem & vgui2: CInputWin32, CWin32Surface, CSystem, CScheme, CVGui, VPanel

#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include <stdarg.h>
#include <string.h>

#pragma function(memset)
#pragma intrinsic(strlen)

#define VPAD1(n) virtual void _vp_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD8(n) VPAD4(n##_a) VPAD4(n##_b)
#define VPAD16(n) VPAD8(n##_a) VPAD8(n##_b)
#define VPAD32(n) VPAD16(n##_a) VPAD16(n##_b)

namespace input3 {

struct ColorPod {
    u8 r, g, b, a;
};

struct ColorClass3 {
    u8 r, g, b, a;
    ColorClass3() {}
};

struct ISurfaceClip3 {
    // slot 169 = 0x548
    VPAD32(sc0) VPAD32(sc1) VPAD32(sc2) VPAD32(sc3) VPAD32(sc4) VPAD8(sc5) VPAD1(sc6)
    virtual void MapPoint548(int& x, int& y) = 0;                 // +0x548 (slot 169)
};

struct VPanelClip3 {
    u8 m_pad00[0x7c];
    s16 m_sClipX0;                // +0x7c
    s16 m_sClipY0;                // +0x7e
    s16 m_sClipX1;                // +0x80
    s16 m_sClipY1;                // +0x82
};

struct IWin32SurfColIn3 {
    // slot 25 = 0xc8
    VPAD16(wc0) VPAD8(wc1) VPAD1(wc2)
    virtual void DrawSetTextColorC8(int r, int g, int b, int a) = 0; // +0x0c8 (slot 25)
};

struct ISurfCursorPosIn3 {
    // slot 147 = 0x498
    VPAD32(cp0) VPAD32(cp1) VPAD32(cp2) VPAD32(cp3) VPAD16(cp4) VPAD1(cp5_0) VPAD1(cp5_1) VPAD1(cp5_2)
    virtual void TransformCursor498(int& x, int& y) = 0;          // +0x498 (slot 147)
};

struct IClientPanelIn3 {
    VPAD4(cl0)
    virtual void OnTick20(bool a, bool b, bool c) = 0;            // +0x020 (slot 4)
    VPAD1(cl1) VPAD1(cl2)
    virtual void OnLayout38(int a, int b, bool c) = 0;            // +0x038 (slot 7)
};

struct IVPanelWrapIn3 {
    // slot 86 = 0x2b0
    VPAD32(vw0) VPAD32(vw1) VPAD16(vw2) VPAD4(vw3) VPAD1(vw4_0) VPAD1(vw4_1)
    virtual IClientPanelIn3* Client2B0(void* vp) = 0;             // +0x2b0 (slot 86)
};

struct IVPanelForwardIn3 {
    // slot 27 = 0xd8, slot 28 = 0xe0, slot 30 = 0xf0
    VPAD16(vf0) VPAD8(vf1) VPAD1(vf2_0) VPAD1(vf2_1) VPAD1(vf2_2)
    virtual void FwdD8(void* a, void* b, void* c, void* d) = 0;   // +0x0d8 (slot 27)
    virtual void FwdE0(void* a, void* b, void* c, void* d) = 0;   // +0x0e0 (slot 28)
    VPAD1(vf3)
    virtual void FwdF0(void* a, void* b, void* c, void* d) = 0;   // +0x0f0 (slot 30)
};

struct IInputCtxDispatchIn3 {
    // slot 92 = 0x2e0, slot 100 = 0x320
    VPAD32(id0) VPAD32(id1) VPAD16(id2) VPAD8(id3) VPAD4(id4)
    virtual void ActivateCtx2E0(int h) = 0;                       // +0x2e0 (slot 92)
    VPAD4(id5) VPAD1(id6_0) VPAD1(id6_1) VPAD1(id6_2)
    virtual void ResetCtx320(int h) = 0;                          // +0x320 (slot 100)
};

struct InputCtxDispatchHolder3 {
    void** m_pVftable;
    u8 m_pad[0x38];
};

struct CVGuiCtxIn3 {
    u8 m_pad00[0x88];
    s64* m_pCtxTable88;           // +0x88
    u8 m_pad90[0x2c];
    int m_nDefaultCtxBC;          // +0xbc
};

struct ISurfCursorIn3 {
    // slot 121 = 0x3c8, slot 123 = 0x3d8
    VPAD32(c0) VPAD32(c1) VPAD32(c2) VPAD16(c3) VPAD8(c4) VPAD1(c5)
    virtual bool IsCursorLocked3C8() = 0;                         // +0x3c8 (slot 121)
    VPAD1(c6)
    virtual void SetCursorPos3D8(int x, int y) = 0;               // +0x3d8 (slot 123)
};

struct CIconImageIn3 {
    void** m_pVftable;            // +0x00
    void* m_hIcon08;              // +0x08
};

struct Rect4 {
    int left, top, right, bottom;
};

struct PlatData3 {
    void* m_hWnd;                 // +0x00
    void* m_hDC;                  // +0x08
    void* m_hMemDC;               // +0x10
    void* m_hBitmapDC;            // +0x18
    u64 m_q20;
    void* m_hClipRgn;             // +0x28
};

struct IPlatPanel3 {
    VPAD1(p0) VPAD1(p1)
    virtual PlatData3* Plat() = 0;                                // +0x010
    // slots 3..37 (35 slots)
    VPAD32(p2) VPAD1(p3_0) VPAD1(p3_1) VPAD1(p3_2)
    virtual bool IsVisible() = 0;                                 // +0x130 (slot 38)
};

struct IWin32Surface3 {
    // slots 0..15
    VPAD16(s0)
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // +0x080 (slot 16)
    // slots 17..92 (76 slots)
    VPAD32(s1) VPAD32(s2) VPAD8(s3) VPAD4(s4)
    virtual void GetTextSizeEx(int a, const u16* text, int& w, int& h) = 0; // +0x2e8 (slot 93)
    virtual void GetTextSize(int font, const u16* text, int& w, int& h) = 0; // +0x2f0 (slot 94)
    // slots 95..187 (93 slots)
    VPAD32(s5) VPAD32(s6) VPAD16(s7) VPAD8(s8) VPAD4(s9) VPAD1(s10)
    virtual bool IsCursorVisible() = 0;                           // +0x5e0 (slot 188)
};

struct IBorder3 {
    VPAD1(b0)
    virtual void PaintRect(int x0, int y0, int x1, int y1, int breakSide, int breakStart, int breakStop) = 0; // +0x008
};

struct ISystem3 {
    VPAD4(sy0) VPAD1(sy1) VPAD1(sy2)
    virtual int GetTimeMillis() = 0;                              // +0x030 (slot 6)
    // slots 7..22 (16 slots)
    VPAD16(sy3)
    virtual const char* GetCommandLine() = 0;                     // +0x0b8 (slot 23)
};

struct IScheme3 {
    VPAD8(sc0) VPAD1(sc1) VPAD1(sc2)
    virtual void ReloadFonts(bool reload) = 0;                    // +0x050 (slot 10)
};

struct IKeyValuesSysIn3 {
    VPAD1(kv0)
    virtual void* AllocKeyValuesMemory(int size) = 0;             // +0x008 (slot 1)
    virtual void FreeKeyValuesMemory(void* p) = 0;                // +0x010 (slot 2)
    VPAD4(kv2) VPAD1(kv3_0) VPAD1(kv3_1) VPAD1(kv3_2)
    virtual int GetSymbolForString(int& outSym, const char* name, bool create) = 0; // +0x050 (slot 10)
};

struct KeyValuesSysHolder3 {
    void** m_pVftable;
    u8 m_pad[0x38];
};

struct IInputGlobal3 {
    // slots 0..89 (90 slots)
    VPAD32(i0) VPAD32(i1) VPAD16(i2) VPAD8(i3) VPAD1(i4_0) VPAD1(i4_1)
    virtual int CreateInputContext() = 0;                         // +0x2d0 (slot 90)
};

struct InputGlobalHolder3 {
    void** m_pVftable;
    u8 m_pad[0x38];
};

struct Win32Surface3 : IWin32Surface3 {
    u8 m_pad08[0x50];
    IPlatPanel3* m_pPlatPanel;    // +0x58
    u8 m_pad60[0x100];
    u8 m_b160;                    // +0x160
    u8 m_pad161;
    u8 m_b162;                    // +0x162
    u8 m_pad163[9];
    u32 m_nDrawColor16c;          // +0x16c
    u8 m_pad170[0x44];
    u8 m_b1b4;                    // +0x1b4
    u8 m_pad1b5[0x0b];
    u8 m_b1c0;                    // +0x1c0
};

struct CSystem3 : ISystem3 {
    bool m_bInFrame;              // +0x08
    u8 m_pad09[0x17];
    double m_flLastMoveTime;      // +0x20
    u8 m_pad28[0x10];
    void* m_pUserConfig;          // +0x38
    char m_szConfigFile40[0x104]; // +0x40
    char m_szConfigPath144[0x104]; // +0x144
};

struct KVObjectIn3 {
    u32 m_dwKeyName00;            // +0x00 (low 24 bits = sym, byte 3 = case)
    u32 m_pad04;
    u64 m_q08;                    // +0x08
    u64 m_q10;                    // +0x10
    u64 m_q18;                    // +0x18
    u64 m_q20;                    // +0x20
    u8 m_nDataType28;             // +0x28
    u8 m_bEscape29;               // +0x29
    u16 m_wCase2a;                // +0x2a
    u32 m_pad2c;
    u64 m_q30;                    // +0x30
    u64 m_q38;                    // +0x38
    u64 m_q40;                    // +0x40
    u64 m_pad48;                  // sizeof = 0x50
};

struct InputCtxNode3 {
    u8 m_pad00[0x570];
    u64 m_q570; u64 m_q578; u64 m_q580; u32 m_dw588; u32 m_pad58c;
    u64 m_q590; u64 m_q598; u64 m_q5a0; u64 m_q5a8; u64 m_q5b0; u64 m_q5b8;
    u8 m_pad5c0[0x10];
    u8 m_b5d0;
    u8 m_pad5d1[7];
    int m_nPrev5d8;               // +0x5d8
    int m_nNext5dc;               // +0x5dc (sizeof = 0x5e0)
};

struct InputCtxList3 {
    InputCtxNode3* m_pElems;      // +0x00
    u8 m_pad08[0x10];
    int m_nHead18;                // +0x18
    int m_nTail1c;                // +0x1c
    int m_nFirstFree20;           // +0x20
    int m_nCount24;               // +0x24
};

struct CInputWin32CtxHost3 {
    u8 m_pad00[0x948];
    InputCtxList3 m_Contexts;     // +0x948
};

struct CSchemeManager3 {
    void* m_pVtbl;                // +0x00
    IScheme3** m_pSchemes;        // +0x08
    u8 m_pad10[0x10];
    int m_nSchemeCount;           // +0x20
};

struct InputContext3 {
    u64 m_q00;                    // +0x000
    union {
        u8 m_KeyState[0x4f4];     // +0x008 .. +0x4fc
        struct {
            u8 m_pad08[0x1c];     // +0x008 .. +0x024
            bool m_bKeyDown[0x26c];     // +0x024 .. +0x290
            bool m_bKeyPressed[0x136];  // +0x290 .. +0x3c6
            bool m_bKeyReleased[0x136]; // +0x3c6 .. +0x4fc
        };
    };
    u32 m_pad4fc;                 // +0x4fc
    void* m_pFocus500;            // +0x500
    void* m_p508;                 // +0x508
    void* m_pMouseFocus510;       // +0x510
    void* m_pAppModal518;         // +0x518
    void* m_pMouseCapture520;     // +0x520
    int m_nCaptureCode528;        // +0x528
    u32 m_pad52c;                 // +0x52c
    void* m_pModal530;            // +0x530
    int m_nCurX538;               // +0x538
    int m_nCurY53c;               // +0x53c
    int m_nLastX540;              // +0x540
    int m_nLastY544;              // +0x544
    int m_nCursorX548;            // +0x548
    int m_nCursorY54c;            // +0x54c
    int m_nPendingX550;           // +0x550
    int m_nPendingY554;           // +0x554
    bool m_bCursorDirty558;       // +0x558
    bool m_bModal559;             // +0x559
    bool m_bModal55a;             // +0x55a
    bool m_bModal55b;             // +0x55b
    u32 m_pad55c;                 // +0x55c
    void* m_pModalSubTree560;     // +0x560
    void* m_pModalSubTree568;     // +0x568
    u64 m_q570;                   // +0x570
    u64 m_q578;                   // +0x578
    u64 m_q580;                   // +0x580
    u32 m_n588;                   // +0x588
    u32 m_pad58c;                 // +0x58c
    u64 m_q590;                   // +0x590
    u64 m_q598;                   // +0x598
    u64 m_q5a0;                   // +0x5a0
    u64 m_q5a8;                   // +0x5a8
    u64 m_q5b0;                   // +0x5b0
    u64 m_q5b8;                   // +0x5b8
    u8 m_pad5c0[0x10];            // +0x5c0
    u8 m_b5d0;                    // +0x5d0
    u8 m_pad5d1[7];               // +0x5d1 (sizeof = 0x5d8)
};

struct InputContextNode3 {
    InputContext3 m_Element;      // +0x000 .. +0x5d8
    int m_nPrev5d8;               // +0x5d8
    int m_nNext5dc;               // +0x5dc (sizeof = 0x5e0)
};

struct InputContextList3 {
    InputContextNode3* m_pElems;  // +0x00
    u8 m_pad08[0x10];
    int m_nHead;                  // +0x18
    int m_nTail;                  // +0x1c
    int m_nFirstFree;             // +0x20
    int m_nCount;                 // +0x24
};

struct CInputWin32Layout3 {
    u8 m_pad00[0x368];
    InputContext3 m_DefaultCtx;   // +0x368 .. +0x940
    int m_hContext;               // +0x940
    u32 m_pad944;
    InputContextList3 m_Contexts; // +0x948
};

struct VGuiCtxNode3 {
    int m_hInputCtx;              // +0x00
    u16 m_wPrev;                  // +0x04
    u16 m_wNext;                  // +0x06 (sizeof = 8)
};

struct VGuiCtxList3 {
    VGuiCtxNode3* m_pElems;       // +0x00
    u8 m_pad08[0x10];
    u16 m_wHead;                  // +0x18
    u16 m_wTail;                  // +0x1a
    u16 m_wFirstFree;             // +0x1c
    u16 m_wCount;                 // +0x1e
};

struct VGuiTickNode3 {
    void* m_pVal;                 // +0x00
    u16 m_wPrev;                  // +0x08
    u16 m_wNext;                  // +0x0a
    u32 m_pad0c;                  // +0x0c (sizeof = 0x10)
};

struct VGuiTickList3 {
    VGuiTickNode3* m_pElems;      // +0x00
    u8 m_pad08[0x10];
    u16 m_wHead;                  // +0x18
    u16 m_wTail;                  // +0x1a
    u16 m_wFirstFree;             // +0x1c
    u16 m_wCount;                 // +0x1e
};

struct CVGui3 {
    u8 m_pad00[0x88];
    VGuiCtxList3 m_CtxList;       // +0x88
    u8 m_padA8[0xa0];
    VGuiTickList3 m_TickList;     // +0x148
};

struct VPanelNode3 {
    u8 m_pad00[0xb0];
    VPanelNode3* m_pNext;         // +0xb0
    VPanelNode3* m_pHead1;        // +0xb8
};

struct Bitmap3 {
    u8 m_pad00[0x18];
    int m_nPosX;                  // +0x18
    int m_nPosY;                  // +0x1c
};

struct MenuObj3 {
    u8 m_pad00[0x35c];
    int m_n35c;                   // +0x35c
    u8 m_pad360[0x230];
    u16 m_w590;                   // +0x590
};

struct ImeLangEntry3 {
    u16 m_wLangId;                // +0x00
    u8 m_pad02[0x0e];
    const u16* m_pwsShortCode;    // +0x10
    u64 m_q18;                    // sizeof = 0x20
};

static __forceinline InputContext3* GetActiveCtx(CInputWin32Layout3* self) {
    if (self->m_hContext == -1) {
        return &self->m_DefaultCtx;
    }
    return &self->m_Contexts.m_pElems[self->m_hContext].m_Element;
}

} // namespace input3

extern "C" {
extern input3::IWin32Surface3* g_pSurfaceIn3;
extern input3::InputGlobalHolder3 g_InputHolder3;
extern input3::KeyValuesSysHolder3 g_KVHolder3;
extern char g_szSurfaceLang3[64];
extern int g_VPanelWinW3;
extern int g_VPanelWinH3;
extern int g_VPanelOffX3;
extern int g_VPanelOffY3;
extern u8 g_StaticSysObj3[];
extern u8 g_StaticSurfStr3[];
extern void* g_Vtbl_IBorder3;
extern void* g_Vtbl_CSystem3;
extern u8 g_InputFlags3;
extern int g_nVGuiDPrintfCount3;
extern char g_szSchemeFontBuf3[64];
extern input3::ImeLangEntry3 g_ImeLangTable3[0xa8];
extern double g_flMsPerSec3;

char* strncpy_in3(char* dst, const char* src, u64 n);
u16* wcsncpy_in3(u16* dst, const u16* src, u64 n);
const char* strstr_in3(const char* hay, const char* needle);
int CtxList_AllocNode3(void* list);
void CtxList_UnlinkFree3(void* list, int idx);
void CInputWin32_InitContext3(s64 unusedIdx, input3::InputContext3* ctx);
u16 VGuiCtxList_AllocNode3(void* list);
void VGuiCtxList_UnlinkFree3(void* list, u16 idx);
u16 VGuiTickList_AllocNode3(void* list);
void VGuiTickList_Unlink3(void* list, u16 idx);
const char* CScheme_LookupColorStr3(void* self, const char* name);
int sscanf_in3(const char* str, const char* fmt, ...);
void CInputWin32_SetCursorPosRaw3(void* self, int x, int y);
void CInputWin32_InternalCursorMoved3(void* self, int x, int y);
void ParseCommandLineToken3(const char* src, char* dst, int maxLen);
int V_snprintf_in3(char* dst, u64 sz, const char* fmt, ...);
int V_vsnprintf_in3(char* dst, u64 sz, const char* fmt, va_list ap);
void CInputWin32_ClearMouseCapture3(void* self);
bool CInputWin32_SetMouseCaptureImpl3(void* self, void* panel, bool flag);
void* KV_FindKeyIn3(void* kv, const char* key, bool create);
void KV_DtorIn3(void* kv);
u64* __local_stdio_printf_options_in3();
int __stdio_common_vsprintf_in3(u64 opts, char* buf, u64 sz, const char* fmt, void* loc, va_list ap);
int __stdio_common_vsprintf_s_in3(u64 opts, char* buf, u64 sz, const char* fmt, void* loc, va_list ap);
void Win32Surf_PanelHelper1_3(void* self, void* panel);
void Win32Surf_PanelHelper2_3(void* self, void* panel);
void Win32Surf_PanelHelper3_3(void* self, void* panel);
void* Win32Surf_FindTexIn3(void* self, int id);

__declspec(dllimport) int SetRectRgn(void* hrgn, int l, int t, int r, int b);
__declspec(dllimport) int UnionRect(input3::Rect4* dst, const input3::Rect4* src1, const input3::Rect4* src2);
__declspec(dllimport) void* GetKeyboardLayout(u32 idThread);
}

extern "C" {

// ---------------------------------------------------------------------------
// Verified exact small helpers
// ---------------------------------------------------------------------------

// @decomp va=0x14052c3a0 symbol=VPanelWrapper_SetScreenSize status=cleaned name=VPanelWrapper::vfunc_8 subsys=vgui_and_input
void VPanelWrapper_SetScreenSize(void* self, int w, int h) {
    g_VPanelWinW3 = w;
    g_VPanelWinH3 = h;
}

// @decomp va=0x14052c3b0 symbol=VPanelWrapper_SetScreenOffset status=cleaned name=VPanelWrapper::vfunc_9 subsys=vgui_and_input
void VPanelWrapper_SetScreenOffset(void* self, int x, int y) {
    g_VPanelOffX3 = x;
    g_VPanelOffY3 = y;
}

// @decomp va=0x140511390 symbol=Menu_SetFlag35c status=cleaned name=vgui::Menu::vfunc_295 subsys=vgui_and_input
void Menu_SetFlag35c(input3::MenuObj3* self) { self->m_n35c = 1; }

// @decomp va=0x1405189a0 symbol=CWin32Surface_Strncpy status=cleaned name=CWin32Surface::vfunc_159 subsys=vgui_and_input
char* CWin32Surface_Strncpy(void* self, const char* src, char* dst, u64 n) {
    return strncpy_in3(dst, src, n);
}

// @decomp va=0x1405189b0 symbol=CWin32Surface_Wcsncpy status=cleaned name=CWin32Surface::vfunc_158 subsys=vgui_and_input
u16* CWin32Surface_Wcsncpy(void* self, const u16* src, u16* dst, u64 n) {
    return wcsncpy_in3(dst, src, n);
}

// @decomp va=0x140515660 symbol=CWin32Surface_GetDrawColor status=cleaned name=CWin32Surface::vfunc_29 subsys=vgui_and_input
void CWin32Surface_GetDrawColor(input3::Win32Surface3* self, u32* outCol) {
    *outCol = self->m_nDrawColor16c;
}

// @decomp va=0x1405116d0 symbol=Menu_SetRuiFont status=cleaned name=vgui::Menu::vfunc_285 subsys=vgui_and_input
void Menu_SetRuiFont(input3::MenuObj3* self, u16 font) { self->m_w590 = font; }

// @decomp va=0x140511b50 symbol=CSystem_GetSingleton status=cleaned name=CSystem_GetSingleton subsys=vgui_and_input
u8* CSystem_GetSingleton() { return g_StaticSysObj3; }

// @decomp va=0x1405145a0 symbol=CWin32Surface_GetName status=cleaned name=CWin32Surface::vfunc_130 subsys=vgui_and_input
u8* CWin32Surface_GetName() { return g_StaticSurfStr3; }

// @decomp va=0x140514e40 symbol=CWin32Surface_ClearPanelFlag2e status=cleaned name=CWin32Surface::vfunc_134 subsys=vgui_and_input
bool CWin32Surface_ClearPanelFlag2e(void* self, void* unused, u8* p) {
    p[0x2e] = 0;
    return false;
}

// @decomp va=0x140515170 symbol=CWin32Surface_GetFlag1b4 status=cleaned name=CWin32Surface::vfunc_173 subsys=vgui_and_input
u8 CWin32Surface_GetFlag1b4(input3::Win32Surface3* self) { return self->m_b1b4; }

// @decomp va=0x140515180 symbol=CWin32Surface_GetFlag1c0 status=cleaned name=CWin32Surface::vfunc_174 subsys=vgui_and_input
u8 CWin32Surface_GetFlag1c0(input3::Win32Surface3* self) { return self->m_b1c0; }

// @decomp va=0x140518110 symbol=CWin32Surface_GetFlag162 status=cleaned name=CWin32Surface::vfunc_73 subsys=vgui_and_input
u8 CWin32Surface_GetFlag162(input3::Win32Surface3* self) { return self->m_b162; }

// @decomp va=0x140518260 symbol=CWin32Surface_GetFlag160 status=cleaned name=CWin32Surface::vfunc_120 subsys=vgui_and_input
u8 CWin32Surface_GetFlag160(input3::Win32Surface3* self) { return self->m_b160; }

// @decomp va=0x1405192f0 symbol=CWin32Surface_GetLanguage status=cleaned name=CWin32Surface::vfunc_29 subsys=vgui_and_input
char* CWin32Surface_GetLanguage() { return g_szSurfaceLang3; }

// @decomp va=0x140529e10 symbol=Bitmap_SetPos status=cleaned name=vgui::Bitmap::vfunc_1 subsys=vgui_and_input
void Bitmap_SetPos(input3::Bitmap3* self, int x, int y) {
    self->m_nPosX = x;
    self->m_nPosY = y;
}

// @decomp va=0x14052c740 symbol=VPanelWrapper_GetFirstChild status=cleaned name=VPanelWrapper::vfunc_36 subsys=vgui_and_input
input3::VPanelNode3* VPanelWrapper_GetFirstChild(void* self, input3::VPanelNode3* vp) {
    return vp->m_pHead1;
}

// @decomp va=0x14052c760 symbol=VPanelWrapper_GetNextSibling status=cleaned name=VPanelWrapper::vfunc_38 subsys=vgui_and_input
input3::VPanelNode3* VPanelWrapper_GetNextSibling(void* self, input3::VPanelNode3* vp) {
    return vp->m_pNext;
}

// @decomp va=0x1405189f0 symbol=Win32Surface_MonitorEnumProc status=cleaned name=Win32Surface_MonitorEnumProc subsys=vgui_and_input
int Win32Surface_MonitorEnumProc(void* hMon, void* hdc, const input3::Rect4* lprc, input3::Rect4* outRect) {
    input3::Rect4 tmp;
    UnionRect(&tmp, outRect, lprc);
    *outRect = tmp;
    return 1;
}

// @decomp va=0x14051a260 symbol=IBorder_ScalarDeletingDtor status=cleaned name=vgui::IBorder::vfunc_0 subsys=vgui_and_input
void* IBorder_ScalarDeletingDtor(void** self, u32 flags) {
    *self = &g_Vtbl_IBorder3;
    if (flags & 1) {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x1405151a0 symbol=CWin32Surface_SetClipRect status=cleaned name=CWin32Surface::vfunc_179 subsys=vgui_and_input
void CWin32Surface_SetClipRect(input3::Win32Surface3* self, int x0, int y0, int x1, int y1) {
    SetRectRgn(self->m_pPlatPanel->Plat()->m_hClipRgn, x0, y0, x1, y1);
}

// ---------------------------------------------------------------------------
// CInputWin32, CWin32Surface, CSystem, CScheme, CVGui core methods
// ---------------------------------------------------------------------------

// @decomp va=0x1405187f0 symbol=CWin32Surface_GetTextWidthThunk status=cleaned name=CWin32Surface::vfunc_0 subsys=vgui_and_input
int CWin32Surface_GetTextWidthThunk(u8* self, const u16* text) {
    int w, h;
    ((input3::IWin32Surface3*)(self - 0x10))->GetTextSizeEx(1, text, w, h);
    return w;
}

extern input3::ISurfCursorIn3* g_pSurfCursorIn3;
extern void* g_Vtbl_CIconImage3[];
extern void* g_Vtbl_IImageBase3[];
__declspec(dllimport) int __stdcall SetCursorPos(int x, int y);
__declspec(dllimport) int __stdcall DestroyIcon(void* hIcon);

// @decomp va=0x14051e010 symbol=CInputWin32_SetCursorPosRaw status=cleaned name=CInputWin32_SetCursorPosRaw subsys=vgui_and_input
void CInputWin32_SetCursorPosRaw(void* self, int x, int y) {
    if (g_pSurfCursorIn3->IsCursorLocked3C8()) {
        g_pSurfCursorIn3->SetCursorPos3D8(x, y);
        return;
    }
    SetCursorPos(x, y);
}

} // extern "C"
