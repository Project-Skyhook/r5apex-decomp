// @decomp-ltcg
// VGUI core services and utility helpers: image drawing shims, hotkey parsing,
// drag-drop hover handling, bitmap size query, tree/layout helpers, system
// queries (free disk space, default browser), Win32 focus/IME helpers, scheme
// lookup, and recursive child search.

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "tier0/platform.h"

namespace AgS4dVguiCore
{

struct IAllocator
{
    void** vtable;
    void* Alloc(size_t size)
    {
        typedef void* (*Fn)(IAllocator*, size_t);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
    void Free28(void* ptr)
    {
        typedef void (*Fn)(IAllocator*, void*);
        (*(Fn*)((u8*)vtable + 0x28))(this, ptr);
    }
};

struct Surface
{
    void** vtable;
    void DrawSetTextColor(s32 r, s32 g, s32 b, s32 a)
    {
        typedef void (*Fn)(Surface*, s32, s32, s32, s32);
        (*(Fn*)((u8*)vtable + 0xC8))(this, r, g, b, a);
    }
    void DrawTexturedRect(s32 x0, s32 y0, s32 x1, s32 y1)
    {
        typedef void (*Fn)(Surface*, s32, s32, s32, s32);
        (*(Fn*)((u8*)vtable + 0x168))(this, x0, y0, x1, y1);
    }
};

struct VGuiPanel
{
    void** vtable;
    bool IsValid230()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x230))(this);
    }
    void Release(s32 flags)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x08))(this, flags);
    }
    s32 GetSelected828()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x828))(this);
    }
    void SetRange778(s32 val)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x778))(this, val);
    }
    s32 GetRange780()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x780))(this);
    }
    f32 GetVisibleCount9A0()
    {
        typedef f32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x9A0))(this);
    }
};

struct FontOwner : public VGuiPanel
{
    u8         pad_008[0x148];
    VGuiPanel* m_pChildren[2]; // +0x150
    u8         pad_160[0x214];
    u16        m_hStr;         // +0x374
};

struct DragDropTarget
{
    u8    pad_00[0x10];
    void* m_pPanel; // +0x10
};

struct DropGlobalA
{
    void** vtable;
    bool IsActive()
    {
        typedef bool (*Fn)(DropGlobalA*);
        return (*(Fn*)((u8*)vtable + 0x50))(this);
    }
};

struct DropSub
{
    u8         pad_00[0x40];
    VGuiPanel* m_pPanel; // +0x40
};

struct DropGlobalB
{
    void** vtable;
    DropSub* GetDragInfo()
    {
        typedef DropSub* (*Fn)(DropGlobalB*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
};

struct BitmapObj
{
    u8  pad_00[0x08];
    s32 m_nTexId;  // +0x08
    u8  pad_0C[0x01];
    u8  m_bValid;  // +0x0D
    u8  pad_0E[0x1A];
    s32 m_nWidth;  // +0x28
    s32 m_nHeight; // +0x2C
};

struct ScrollList : public VGuiPanel
{
    u8         pad_008[0x370];
    VGuiPanel* m_pScrollBar; // +0x378
};

struct SizeObj
{
    void** vtable;
    u8  pad_008[0x20];
    s32 m_nWidth;  // +0x28
    s32 m_nHeight; // +0x2C
};

struct SizeOwner
{
    u8       pad_00[0x240];
    SizeObj* m_pSize; // +0x240
};

struct TreeChild
{
    SizeOwner* m_pOwner; // +0x00
    void*      m_pSelf;  // +0x08
    u8         pad_10[0x18];
}; // size 0x28

struct TreeLayout
{
    u8         pad_00[0x08];
    TreeChild* m_pChildren; // +0x08
    u8         pad_10[0x10];
    s32        m_nCount;    // +0x20
    u8         pad_24[0x04];
    s32        m_nW;        // +0x28
    s32        m_nH;        // +0x2C
};

struct TreeVec
{
    void** m_pData;  // +0x00
    u8     pad_08[0x38];
    void** m_pItems; // +0x40
    u8     pad_48[0x10];
    s32    m_nCount; // +0x58
};

struct KeyEntry
{
    u16         m_nKey;  // +0x00
    u8          pad_02[0x06];
    const char* m_pName; // +0x08
    u8          pad_10[0x10];
}; // size 0x20

struct TreeNode
{
    void** vtable;
    u8 pad_08[0x274];
    s32 m_nIdx;           // +0x27C
    u8 pad_280[0x10];
    TreeNode** m_Children;// +0x290
    u8 pad_298[0x10];
    s32 m_nChildCount;    // +0x2A8
    u8 pad_2AC[0x04];
    u8 m_bExpanded;       // +0x2B0
    u8 pad_2B1[0x0F];
    void* m_pSubC0;       // +0x2C0
    void* m_pSubC8;       // +0x2C8
    u8 pad_2D0[0x10];
    void* m_pTree;        // +0x2E0
};

struct InputCtx
{
    u8 pad_00[0x6C];
    s32 m_nActive; // +0x6C
};

extern "C"
{
    extern Surface*    g_pSurface_14d40b3b0;
    extern IAllocator* g_pMemAlloc_14d40b538;
    extern DropGlobalA g_DropA_1641e5740;
    extern DropGlobalB g_DropB_1641e58d0;
    extern VGuiPanel*  g_pSurface_14d410958;
    extern KeyEntry    g_KeyTable_14171dc30[];
    extern void      (*g_pMsgFn_1412968c0)(const char* msg);
    extern s32       (*g_pGetDiskFree_141296330)(const char* dir, u64* freeBytes, u64* totalBytes, u64* totalFree);
    extern char        g_szBrowserPath_16a28dfb0[0x104];
    extern const char  g_szHttpKey_141395530[];
    extern void*       g_pInputCtx_141878d68;
    extern void*       g_pInputMgr_14c199eb0;
    extern s64         g_nMatPrefixLen_1413233c8;
    extern const char* g_pLastScheme_14d410970;

    extern void*       (__stdcall * __imp_GetFocusHwnd_141296b68)();
    extern s32         (__stdcall * __imp_ShellExec_141296a90)(void* hwnd, const char* op, const char* file, const char* params);

    extern void        sub_140497e40(FontOwner* self);
    extern void        TreeVec_Clear_1404812b0(TreeVec* self);
    extern IAllocator* GetMemAlloc_140462930();
    extern int         V_snprintf_140511ac0(char* dst, size_t sz, const char* fmt, ...);
    extern s32         strnicmp_1411bc620(const char* a, const char* b, s64 n);
    extern s32         V_snprintf_14047cbe0(char* dst, s32 cap, const char* fmt, ...);
    extern char*       strstr_14119e548(char* s, const char* sub);
    extern void*       memcpy_1411bd6d0(void* dst, const void* src, s64 n);
    extern void*       FindChild_14048f9e0(void* self, const char* name);
}

// @decomp va=0x1404a8db0 symbol=Image_DrawSetTextColor status=cleaned name=vgui::Image::DrawSetTextColor subsys=vgui_and_input
void Image_DrawSetTextColor(void*, s32 r, s32 g, s32 b, s32 a)
{
    g_pSurface_14d40b3b0->DrawSetTextColor(r, g, b, a);
}

// @decomp va=0x1404a8ee0 symbol=Image_DrawTexturedRect status=cleaned name=vgui::Image::DrawTexturedRect subsys=vgui_and_input
void Image_DrawTexturedRect(void*, s32 x0, s32 y0, s32 x1, s32 y1)
{
    g_pSurface_14d40b3b0->DrawTexturedRect(x0, y0, x1, y1);
}

// @decomp va=0x1404ab520 symbol=sub_1404ab520 status=cleaned name=sub_1404ab520 subsys=vgui_and_input
int sub_1404ab520(void*, const char* str)
{
    const char* p = str;
    while (*p)
    {
        if (*p == '&')
        {
            ++p;
            if (*p != '&')
            {
                if (*p == '\0')
                    break;
                if (isalnum(*p))
                    return tolower(*p);
            }
        }
        ++p;
    }
    return 0;
}

// @decomp va=0x140497f40 symbol=sub_140497f40 status=cleaned name=sub_140497f40 subsys=vgui_and_input
void sub_140497f40(FontOwner* self)
{
    if (self->IsValid230())
    {
        for (int i = 0; i < 2; ++i)
        {
            if (self->m_pChildren[i])
                self->m_pChildren[i]->Release(4);
        }
        sub_140497e40(self);
    }
}

// @decomp va=0x1405131d0 symbol=CSurfaceDragDropTarget_DragOver status=cleaned name=CSurfaceDragDropTarget::DragOver subsys=vgui_and_input
s32 CSurfaceDragDropTarget_DragOver(DragDropTarget* self, s32, s32, s32* outEffect)
{
    *outEffect = 0;
    if (self->m_pPanel && g_DropA_1641e5740.IsActive())
    {
        DropSub* sub = g_DropB_1641e58d0.GetDragInfo();
        if (sub)
        {
            typedef bool (*Fn)(VGuiPanel*, void*);
            if ((*(Fn*)((u8*)sub->m_pPanel->vtable + 0x70))(sub->m_pPanel, self->m_pPanel))
                *outEffect = 1;
        }
    }
    return 0;
}

// @decomp va=0x140529d80 symbol=Bitmap_vfunc_3 status=cleaned name=vgui::Bitmap::vfunc_3 subsys=vgui_and_input
void Bitmap_vfunc_3(BitmapObj* self, s32* outW, s32* outH)
{
    *outW = 0;
    *outH = 0;
    if (self->m_bValid)
    {
        if (self->m_nWidth == 0 && self->m_nHeight == 0)
        {
            typedef void (*Fn)(VGuiPanel*, s32, s32*, s32*);
            (*(Fn*)((u8*)g_pSurface_14d410958->vtable + 0x160))(g_pSurface_14d410958, self->m_nTexId, &self->m_nWidth, &self->m_nHeight);
        }
        *outW = self->m_nWidth;
        *outH = self->m_nHeight;
    }
}

// @decomp va=0x1404b19a0 symbol=sub_1404b19a0 status=cleaned name=sub_1404b19a0 subsys=vgui_and_input
void sub_1404b19a0(ScrollList* self)
{
    s32 sel = self->GetSelected828();
    s32 top = self->m_pScrollBar->GetRange780();
    s32 vis = (s32)self->GetVisibleCount9A0();
    if (sel < top)
        self->m_pScrollBar->SetRange778(sel);
    else if (sel >= top + vis)
        self->m_pScrollBar->SetRange778(sel - vis + 1);
}

// @decomp va=0x1404c8ee0 symbol=sub_1404c8ee0 status=cleaned name=sub_1404c8ee0 subsys=vgui_and_input
void sub_1404c8ee0(TreeLayout* self)
{
    self->m_nW = -1;
    self->m_nH = -1;
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        TreeChild* ch = &self->m_pChildren[i];
        TreeLayout* layout = (TreeLayout*)ch->m_pSelf;
        if (layout)
        {
            sub_1404c8ee0(layout);
        }
        else if (ch->m_pOwner && ch->m_pOwner->m_pSize)
        {
            sub_1404c8ee0((TreeLayout*)ch->m_pOwner->m_pSize);
        }
    }
}

// @decomp va=0x140480600 symbol=sub_140480600 status=cleaned name=sub_140480600 subsys=vgui_and_input
void sub_140480600(TreeVec* self)
{
    TreeVec_Clear_1404812b0(self);
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        if (!g_pMemAlloc_14d40b538)
            g_pMemAlloc_14d40b538 = GetMemAlloc_140462930();
        g_pMemAlloc_14d40b538->Free28(self->m_pItems[i]);
    }
    self->m_nCount = 0;
}

// @decomp va=0x14051fe30 symbol=sub_14051fe30 status=cleaned name=sub_14051fe30 subsys=vgui_and_input
void sub_14051fe30(u16 key)
{
    KeyEntry* found = nullptr;
    for (u32 i = 0; i < 0xA8; ++i)
    {
        if (g_KeyTable_14171dc30[i].m_nKey == key)
        {
            found = &g_KeyTable_14171dc30[i];
            break;
        }
    }
    if (found)
    {
        char buf[0x400];
        V_snprintf_140511ac0(buf, 0x200, "I", found->m_pName ? found->m_pName : "?");
        g_pMsgFn_1412968c0(buf);
        g_pMsgFn_1412968c0("\n");
    }
}

// @decomp va=0x1405126b0 symbol=CSystem_GetFreeDiskSpace status=cleaned name=CSystem::GetFreeDiskSpace subsys=vgui_and_input
double CSystem_GetFreeDiskSpace(void*, const char* path)
{
    char buf[260];
    strcpy(buf, path);
    char* slash = strstr(buf, "\\");
    if (slash)
        slash[1] = '\0';
    u64 freeBytes, totalBytes, totalFree;
    if (g_pGetDiskFree_141296330(buf, &freeBytes, &totalBytes, &totalFree))
        return (double)freeBytes;
    return 0.0;
}

// @decomp va=0x140512f40 symbol=CSystem_GetDefaultBrowser status=cleaned name=CSystem::GetDefaultBrowser subsys=vgui_and_input
const char* CSystem_GetDefaultBrowser(void* self)
{
    g_szBrowserPath_16a28dfb0[0] = '\0';
    char* p = g_szBrowserPath_16a28dfb0;
    typedef bool (*FnGetReg)(void*, const char*, char*, s32);
    if (((FnGetReg)(*(void***)self)[0x68 / 8])(self, g_szHttpKey_141395530, p, 0x104))
    {
        if (strlen(p) > 6)
            return p;
    }
    if (__imp_ShellExec_141296a90(nullptr, p, nullptr, nullptr))
    {
        if (strlen(p) > 6)
            return p;
    }
    return nullptr;
}

// @decomp va=0x140518330 symbol=CWin32Surface_HasFocus status=cleaned name=CWin32Surface::HasFocus subsys=vgui_and_input
bool CWin32Surface_HasFocus(void* self)
{
    void* focus = __imp_GetFocusHwnd_141296b68();
    if (!focus)
        return false;
    typedef s32 (*FnCount)(void*);
    typedef void* (*FnGet)(void*, s32);
    typedef void** (*FnHwnd)(void*);
    for (s32 i = 0; i < ((FnCount)(*(void***)self)[0x340 / 8])(self); ++i)
    {
        void* child = ((FnGet)(*(void***)self)[0x348 / 8])(self, i);
        if (focus == *((FnHwnd)(*(void***)child)[0x10 / 8])(child))
            return true;
    }
    return false;
}

// @decomp va=0x140505470 symbol=TreeNode_SetFont_505470 status=cleaned name=vgui::TreeNode::SetFont subsys=vgui_and_input
void TreeNode_SetFont_505470(TreeNode* self, s32 font)
{
    if (!font)
        return;
    typedef void (*FnFont)(void*, s32);
    typedef void (*FnInv)(void*, bool, bool);
    ((FnFont)(*(void***)self->m_pSubC0)[0x8B8 / 8])(self->m_pSubC0, font);
    ((FnFont)(*(void***)self->m_pSubC8)[0x130 / 8])(self->m_pSubC8, font);
    ((FnInv)self->vtable[0x240 / 8])(self, false, false);
    for (s32 i = 0; i < self->m_nChildCount; ++i)
        TreeNode_SetFont_505470(self->m_Children[i], font);
}

// @decomp va=0x140520220 symbol=CInputWin32_GetIMELanguage status=cleaned name=CInputWin32::GetIMELanguage subsys=vgui_and_input
void CInputWin32_GetIMELanguage(void*, char* outBuf, s32 bufSize)
{
    InputCtx* ctx = (InputCtx*)g_pInputCtx_141878d68;
    if (!ctx->m_nActive)
        return;
    void* mgr = g_pInputMgr_14c199eb0;
    if (!mgr)
        return;
    typedef u16 (*FnGetId)(void*);
    typedef void (*FnGetName)(void*, const char*, char*, s32);
    u16 id = ((FnGetId)(*(void***)mgr)[0x10 / 8])(mgr);
    KeyEntry* table = g_KeyTable_14171dc30;
    for (u32 i = 0; i < 0xA8; ++i)
    {
        if (table[i].m_nKey == id)
        {
            KeyEntry* entry = &table[i];
            if (entry)
            {
                ((FnGetName)(*(void***)mgr)[0x20 / 8])(mgr, entry->m_pName, outBuf, bufSize);
                return;
            }
            break;
        }
    }
    outBuf[0] = '\0';
}

// @decomp va=0x140523940 symbol=CSchemeManager_GetScheme status=cleaned name=CSchemeManager::GetScheme subsys=vgui_and_input
void CSchemeManager_GetScheme(void* self, const char* name)
{
    if (!strnicmp_1411bc620("material/", name, g_nMatPrefixLen_1413233c8) ||
        !strnicmp_1411bc620("material\\", name, g_nMatPrefixLen_1413233c8))
    {
        name += g_nMatPrefixLen_1413233c8;
    }
    char buf[256];
    V_snprintf_14047cbe0(buf, 256, "%s", name);
    char* ext = strstr_14119e548(buf, "_gen.rpak");
    if (ext)
        *ext = '\0';
    g_pLastScheme_14d410970 = buf;
    typedef void* (*FnGetRoot)(void*);
    typedef void (*FnLoad)(void*, const char*);
    void* root = ((FnGetRoot)(*(void***)self)[0x90 / 8])(self);
    ((FnLoad)(*(void***)root)[0xD0 / 8])(root, buf);
}

// @decomp va=0x14048f930 symbol=sub_14048f930 status=cleaned name=sub_14048f930 subsys=vgui_and_input
void sub_14048f930(void* self, char* outBuf, s32, void* panel)
{
    s32 idx = 1;
    typedef const char* (*FnGetName)(void*);
    const char* name = ((FnGetName)(*(void***)panel)[0xC8 / 8])(panel);
    char prefix[25];
    memcpy_1411bd6d0(prefix, name, 25);
    prefix[24] = '\0';
    V_snprintf_14047cbe0(outBuf, 0xFF, "%s%d", prefix, idx);
    while (FindChild_14048f9e0(self, outBuf))
    {
        ++idx;
        V_snprintf_14047cbe0(outBuf, 0xFF, "%s%d", prefix, idx);
    }
}

} // namespace AgS4dVguiCore
