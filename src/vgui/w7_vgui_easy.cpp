#include "tier0/platform.h"

namespace VguiEasyImpl
{

struct StaticReg
{
    u64 f0;
    void* f8;
    void* f10;
    void* f18;
};

extern void RegFn8();
extern void RegFn10();
extern void RegFn18();
extern StaticReg g_StaticReg;

struct OffsetPanel
{
    void* vtbl;
    int offX; // 0x08
    int offY; // 0x0C
};

struct SurfaceVt
{
    void** vtbl;
};

extern SurfaceVt* g_pSurface;

extern void* g_VguiBase;
extern void* g_VguiFallback;
extern int g_VguiInitCount;
extern void* g_VguiDep1;
extern void* g_VguiDep2;
extern void* g_VguiOut1;
extern void* g_VguiOut2;
extern void* g_VguiOut3;
extern u8 g_VguiSym1;
extern u8 g_VguiSym2;
extern u8 g_VguiSym3;

struct StrPoolDesc
{
    u8 pad0[8];
    u16 page;
    u16 offset;
};

struct PanelWithText
{
    void** vtbl;
    u8 pad8[0x318];
    u16 flags;          // 0x320
    u8 pad322[0x32];
    u32 colDefault;     // 0x354
    u32 pad358;
    u32 colDepressed;   // 0x35c
    u32 pad360;
    u32 colArmed;       // 0x364
    u8 pad368[0x0C];
    u16 textSym;        // 0x374
};

extern StrPoolDesc* g_StrDescTable;
extern char** g_StrPages;

struct TreeNode;
struct TreeParent
{
    u8 pad[0xC0];
    TreeNode* firstChild;
};

struct TreeNode
{
    u8 pad0[0x28];
    TreeParent* parent; // 0x28
    u8 pad30[0x78];
    TreeNode* prev;     // 0xA8
    TreeNode* next;     // 0xB0
    u8 padB8[0x15];
    u8 linked;          // 0xCD
};

// @decomp va=0x1404a8cd0 symbol=OffsetPanel_DrawPolyLine status=cleaned name=vgui::Image::DrawPolyLine subsys=vgui_and_input
extern "C" void OffsetPanel_DrawPolyLine(OffsetPanel* self, int* px, int* py, int count)
{
    #pragma loop(no_vector)
    for (int i = 0; i < count; ++i)
    {
        px[i] += self->offX;
        py[i] += self->offY;
    }
    typedef void (*Fn)(SurfaceVt*, int*, int*, int);
    reinterpret_cast<Fn>(g_pSurface->vtbl[0xA8 / 8])(g_pSurface, px, py, count);
}

struct SurfaceSub
{
    void** vtbl;
};

struct Win32Surface
{
    void* vtbl;
    SurfaceSub* sub;
};

struct InputCtx
{
    u8 pad0[0x540];
    int curX; // 0x540
    int curY; // 0x544
    u8 pad548[0x98];
}; // 0x5E0 bytes

struct CInputWin32
{
    u8 pad0[0x368];
    u8 defaultCtx[0x940 - 0x368];
    int activeIdx;          // 0x940
    int pad944;
    InputCtx* contexts;     // 0x948
};

extern SurfaceVt* g_pInputSurface;

struct RichLine
{
    u8 pad[0x27C];
    int endChar;
};

struct RichTextCommon
{
    u8 pad0[0x290];
    u16* textBuf;           // 0x290
    u8 pad298[0x10];
    int textLen;            // 0x2A8
    u8 pad2AC[0xAC];
    RichLine** lines;       // 0x358
    u8 pad360[0x10];
    int lineCount;          // 0x370
};

struct SecItem
{
    u8 pad[0x328];
    int id;
};

struct SectionedListPanel
{
    u8 pad0[0x328];
    SecItem** items;        // 0x328
    u8 pad330[0x10];
    int itemCount;          // 0x340
};

// @decomp va=0x1404eb5a0 symbol=SectionedList_FindItem status=cleaned name=vgui::SectionedListPanel::FindItem subsys=vgui_and_input
extern "C" int SectionedList_FindItem(SectionedListPanel* self, int id)
{
    for (int i = 0; i < self->itemCount; ++i)
    {
        if (self->items[i]->id == id)
            return i;
    }
    return -1;
}

struct ListPanel
{
    u8 pad0[0x330];
    int* ids;               // 0x330
    u8 pad338[0x10];
    int count;              // 0x348
};

} // namespace VguiEasyImpl
