// Silver-tier VGUI control methods: TreeView, Slider, and RichTextCommon.

#include <stdint.h>

struct IKeyValuesSystemSC
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystemSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
    int GetSymbolForString(int* pHash, const char* name, bool bCreate)
    {
        typedef int (*Fn)(IKeyValuesSystemSC*, int*, const char*, bool);
        return (*(Fn*)((uint8_t*)vtable + 0x50))(this, pHash, name, bCreate);
    }
};

extern "C" IKeyValuesSystemSC g_KeyValuesSystem;

struct KeyValuesSC
{
    uint32_t m_iKeyName;
    uint32_t pad04;
    void* m_sValue;
    void* m_wsValue;
    void* m_pPeer;
    uint64_t pad20;
    uint8_t m_iDataType;
    uint8_t m_bHasEscapeSequences;
    int16_t m_iKeyNameCaseSensitive2;
    uint32_t pad2c;
    void* m_pSub;
    void* m_pNext;
    void* m_pChain;
    uint64_t pad48;

    __forceinline KeyValuesSC(const char* name)
    {
        m_iKeyName &= 0xff000000u;
        ((uint8_t*)&m_iKeyName)[3] = 0;
        *(uint32_t*)&m_iDataType = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        int hash = -1;
        int sym = g_KeyValuesSystem.GetSymbolForString(&hash, name, true);
        m_iKeyName = (m_iKeyName & 0xff000000u) | (uint32_t)(hash & 0x00ffffff);
        ((uint8_t*)&m_iKeyName)[3] = (uint8_t)sym;
        m_iKeyNameCaseSensitive2 = (int16_t)(sym >> 8);
    }

    __forceinline static void* operator new(size_t sz)
    {
        return g_KeyValuesSystem.AllocKeyValuesMemory((int)sz);
    }
};

struct TreeViewClear
{
    void** vtable;
    uint8_t pad008[0x300];
    int32_t m_nSelectedCount; // +0x308

    void PostActionSignal(KeyValuesSC* msg)
    {
        typedef void (*Fn)(TreeViewClear*, KeyValuesSC*);
        (*(Fn*)((uint8_t*)vtable + 0x1c0))(this, msg);
    }
};

// @decomp va=0x140509680 symbol=TreeView_ClearSelection status=cleaned name=vgui::TreeView::ClearSelection subsys=vgui_and_input
extern "C" void TreeView_ClearSelection(TreeViewClear* self)
{
    self->m_nSelectedCount = 0;
    self->PostActionSignal(new KeyValuesSC("TreeViewItemSelectionCleared"));
}

struct ISurfaceSC
{
    void** vtable;
    void DrawSetColor(int col)
    {
        typedef void (*Fn)(ISurfaceSC*, int);
        (*(Fn*)((uint8_t*)vtable + 0x68))(this, col);
    }
    void DrawFilledRect(int x0, int y0, int x1, int y1)
    {
        typedef void (*Fn)(ISurfaceSC*, int, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x80))(this, x0, y0, x1, y1);
    }
    void GetScreenSize(int* w, int* h)
    {
        typedef void (*Fn)(ISurfaceSC*, int*, int*);
        (*(Fn*)((uint8_t*)vtable + 0x1b0))(this, w, h);
    }
    int GetFontTall(int font)
    {
        typedef int (*Fn)(ISurfaceSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x2c0))(this, font);
    }
};

extern "C" ISurfaceSC* g_pSurfaceSC;

struct IBorderSC
{
    void** vtable;
    void Paint(int x0, int y0, int x1, int y1)
    {
        typedef void (*Fn)(IBorderSC*, int, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x10))(this, x0, y0, x1, y1);
    }
};

struct SliderPaint
{
    void** vtable;
    uint8_t pad008[0xd8];
    int32_t m_BgColor;     // +0x0e0
    uint8_t pad0e4[0x198];
    int32_t m_iTrackX;     // +0x27c
    int32_t m_iTrackWidth; // +0x280
    uint8_t pad284[0x2c];
    IBorderSC* m_pBorder;  // +0x2b0

    void GetPaintSize(int* a, int* b, int* c, int* d)
    {
        typedef void (*Fn)(SliderPaint*, int*, int*, int*, int*);
        (*(Fn*)((uint8_t*)vtable + 0x828))(this, a, b, c, d);
    }
};

struct RichTextRun
{
    int32_t m_iStart;
    int32_t m_iEnd;
    uint8_t pad08[0x14];
};

struct RichTextCommonSC
{
    void** vtable;
    uint8_t pad008[0xd8];
    int32_t m_DefaultColor;      // +0x0e0
    uint8_t pad0e4[0x1ec];
    RichTextRun* m_pRuns;        // +0x2d0
    uint8_t pad2d8[0x34];
    int32_t m_iFirstLineOffset;  // +0x30c
    uint8_t pad310[4];
    int32_t m_hFont;             // +0x314
    uint8_t pad318[8];
    int32_t m_iToolsScale;       // +0x320
    int32_t m_iToolsMin;         // +0x324
    uint8_t pad328[0x28];
    uint8_t m_b350;              // +0x350
    uint8_t pad351[0x27];
    int32_t m_i378;              // +0x378
    uint8_t pad37c[4];
    int32_t m_iInsetX;           // +0x380
    int32_t m_iInsetY;           // +0x384
    uint8_t pad388[0x18];
    uint8_t m_bScrollAtBottom;   // +0x3a0
    uint8_t pad3a1[0x0b];
    int32_t m_iCurColor;         // +0x3ac
    int32_t m_iCurRunEnd;        // +0x3b0
    uint8_t m_b3b4;              // +0x3b4
    uint8_t pad3b5[3];
    int32_t m_iCurRunIdx;        // +0x3b8

    bool IsValidTextPos(int idx)
    {
        typedef bool (*Fn)(RichTextCommonSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x8b0))(this, idx);
    }
    int GetLineHeight(int idx)
    {
        typedef int (*Fn)(RichTextCommonSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x948))(this, idx);
    }
};

extern "C" int RichTextCommon_FindRun(RichTextCommonSC* self, int idx);

struct ICommandLineSC
{
    void** vtable;
    int CheckParm(const char* name)
    {
        typedef int (*Fn)(ICommandLineSC*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x58))(this, name);
    }
};

extern "C" uint8_t g_bCmdLineReady;
extern "C" ICommandLineSC g_CommandLine;
extern "C" uint8_t* g_pToolsMode;

