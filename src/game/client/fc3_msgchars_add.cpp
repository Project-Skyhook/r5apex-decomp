// Message chars panel: formats and inserts a timed text entry into the free list.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include <cstdarg>
#include <cstring>

namespace
{
struct MessageNode
{
    MessageNode* m_pNext; // +0x00
    int m_nX;             // +0x08
    int m_nY;             // +0x0c
    byte m_clr[4];        // +0x10
    byte pad_14[4];
    char* m_pszText;      // +0x18
    u32 m_hFont;          // +0x20
    float m_flDieTime;    // +0x24
    int m_nId;            // +0x28
};

struct VGuiSurface
{
    struct VTable
    {
        void* pad[0x638 / 8];
        int (*GetTextWidth)(VGuiSurface*, u32 font, const char* text);
    }* vtable;
};

struct GlobalVars
{
    byte pad[0x10];
    float curtime;
};

struct CMessageCharsPanel
{
    struct VTable
    {
        void* pad[0x130 / 8];
        void (*SetVisible)(CMessageCharsPanel*, bool visible);
    }* vtable;
    byte pad_08[0x270];
    u32 m_hDefaultFont;     // +0x278
    byte pad_27c[0xc004];
    MessageNode* m_pActive; // +0xc280
    MessageNode* m_pFree;   // +0xc288
};

extern "C" u64* FormatOptions_1401B5A00();
extern "C" int V_vsnprintf_1411ABF48(u64 opts, char* buf, size_t maxLen, const char* fmt, void* locale, va_list args);
extern "C" void V_strncpy_1411BD6D0(char* dst, const char* src, size_t maxLen);
extern "C" GlobalVars* g_pGlobals_14171F448;
extern "C" VGuiSurface* g_pVGuiSurface_14D40B360;
}

// @decomp-flags /fp:precise
// @decomp va=0x14074e430 symbol=CMessageCharsPanel_AddMessage_14074E430 status=cleaned name=CMessageCharsPanel::vfunc_239 subsys=client_entities
extern "C" DECOMP_NOINLINE int CMessageCharsPanel_AddMessage_14074E430(
    CMessageCharsPanel* self,
    float duration,
    u32 font,
    int x,
    int y,
    byte r,
    byte g,
    byte b,
    byte a,
    int id,
    const char* fmt,
    ...)
{
    char text[1024];
    va_list args;
    va_start(args, fmt);
    V_vsnprintf_1411ABF48(*FormatOptions_1401B5A00() | 1, text, sizeof(text), fmt, nullptr, args);
    va_end(args);
    text[1023] = '\0';

    MessageNode* node = self->m_pFree;
    if (node)
    {
        self->m_pFree = node->m_pNext;
        node->m_pNext = self->m_pActive;
        self->m_pActive = node;

        *reinterpret_cast<u64*>(&node->m_nX) = 0;
        node->m_nY = y;
        node->m_pszText = nullptr;
        node->m_hFont = 0;
        node->m_nX = x;
        node->m_clr[0] = r;
        node->m_clr[1] = g;
        node->m_clr[2] = b;
        node->m_clr[3] = a;
        node->m_nId = id;

        size_t len = strlen(text);
        char* dst = static_cast<char*>(MemAlloc_Get()->AllocImpl(len + 1));
        node->m_pszText = dst;
        V_strncpy_1411BD6D0(dst, text, sizeof(node->m_pszText));
        dst[sizeof(node->m_pszText) - 1] = '\0';

        if (duration != 0.0f)
            node->m_flDieTime = duration + g_pGlobals_14171F448->curtime;
        else
            node->m_flDieTime = 0.0f;

        self->vtable->SetVisible(self, true);

        if (!font)
            font = self->m_hDefaultFont;

        node->m_hFont = font;
        return x + g_pVGuiSurface_14D40B360->vtable->GetTextWidth(g_pVGuiSurface_14D40B360, font, text);
    }
    return x;
}
