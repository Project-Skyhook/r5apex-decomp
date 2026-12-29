// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <cstring>

// --- Merged from c99d_register_client.cpp ---
namespace src_m0 {
extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 HashKey(const void* buffer, u32 crc)
{
    size_t length = 1;
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            return crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return crc;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}

namespace
{
extern "C" int g_Stage_1656057D8;
extern "C" u32 g_Crc_1656057E0;
extern "C" size_t g_Registered_1656DD268;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Update_14046DEE0(u32*, const void*, size_t);
extern "C" void Register_14098F880(void*, int, int, bool, bool, void*);
extern "C" byte g_Entries_1656037D0[];
struct Registration
{
    char* names[256];
    char buffer[8192];
    unsigned count, used;
};
extern "C" Registration g_Registration_165600FC8;
}

// @decomp va=0x14098fc20 symbol=RegisterClientFunction_14098FC20 status=matched name=RegisterClientFunction subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RegisterClientFunction_14098FC20(void* context, const char* name)
{
    if (g_Stage_1656057D8 < 1)
    {
        Error_1408DDB70("Can't register '%s' - Haven't called BeginRegisteringFunctions().", name);
        return;
    }
    if (g_Stage_1656057D8 >= 4)
    {
        Error_1408DDB70("Can't register '%s' - Already called BeginRegisteringFunctions().", name);
        return;
    }
    unsigned length = static_cast<unsigned>(strlen(name)) + 1;
    if (length <= 8192 - g_Registration_165600FC8.used && g_Registration_165600FC8.count != 256)
    {
        char* dest = g_Registration_165600FC8.buffer + g_Registration_165600FC8.used;
        ptrdiff_t d = dest - name; const char* s = name; char c; do { c = *s; *const_cast<char*>(s + d) = c; ++s; } while (c);
        g_Registration_165600FC8.used += length;
        g_Registration_165600FC8.names[g_Registration_165600FC8.count++] = dest;
    }
    else
        Error_1408DDB70("Out of room to register client function \"%s\" - Usage: %d/%d entries, %d/%d buffer.",
            name, g_Registration_165600FC8.count, 256, g_Registration_165600FC8.used, 8192);
    Register_14098F880(g_Entries_1656037D0, 0, 0, true, false, nullptr);
    byte& type = *reinterpret_cast<byte*>(&context);
    type = 0;
    g_Crc_1656057E0 = HashKey(&type, g_Crc_1656057E0);
    Update_14046DEE0(&g_Crc_1656057E0, name, strlen(name));
    ++g_Registered_1656DD268;
}
} // namespace src_m0

// --- Merged from fc3_basemod_panel_paint_bg.cpp ---
namespace src_m1 {
// BaseModUI main panel: paints backdrop dim/blackout overlay when active.

namespace
{
struct ClientMode
{
    struct VTable
    {
        void* pad0[0x690 / 8];
        const char* (*GetLevelName)(ClientMode*);
        void* pad1[(0x818 - 0x698) / 8];
        bool (*IsInGame)(ClientMode*);
        void* pad2[(0x980 - 0x820) / 8];
        bool (*IsBlackout)(ClientMode*);
    }* vtable;
};

struct VGuiPanel
{
    struct VTable
    {
        void* pad[0x60 / 8];
        void (*GetSize)(VGuiPanel*, uintptr_t vpanel, int& w, int& h);
    }* vtable;
};

struct Color
{
    byte r, g, b, a;
    FORCEINLINE Color(byte r_, byte g_, byte b_, byte a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct VGuiSurface
{
    struct VTable
    {
        void* pad0[0x68 / 8];
        void (*DrawSetColorPacked)(VGuiSurface*, Color color);
        void (*DrawSetColor)(VGuiSurface*, int r, int g, int b, int a);
        void* pad1[(0x80 - 0x78) / 8];
        void (*DrawFilledRect)(VGuiSurface*, int x0, int y0, int x1, int y1);
        void* pad2[(0x158 - 0x88) / 8];
        void (*DrawSetTexture)(VGuiSurface*, int id);
        void* pad3[(0x168 - 0x160) / 8];
        void (*DrawTexturedRect)(VGuiSurface*, int x0, int y0, int x1, int y1);
    }* vtable;
};

struct BaseModPanel
{
    struct VTable
    {
        uintptr_t (*GetVPanel)(BaseModPanel*);
    }* vtable;
    byte pad_08[0x2d4];
    u16 m_nSlot;          // +0x2dc
    byte pad_2de[0x82];
    byte m_bHasBlur;      // +0x360
    byte pad_361[7];
    int m_nBgTexture;     // +0x368
    byte pad_36c[0xc];
    byte m_bSkipPaint;    // +0x378
};

extern "C" ClientMode* g_pClientMode_14D415040;
extern "C" VGuiPanel* g_pVGuiPanel_14D40B358;
extern "C" VGuiSurface* g_pVGuiSurface_14D40B3B0;

extern "C" bool Panel_ShouldShowBg_14092B610(BaseModPanel* self);
extern "C" bool Panel_DrawBgLayer_14092CEA0(BaseModPanel* self, u16 slot);
extern "C" void Panel_RefreshBg_14092CBF0(BaseModPanel* self);
extern "C" bool Hud_IsOverlayActive_140752AB0();
}

// @decomp va=0x14092d220 symbol=CBaseModPanel_PaintBackground_14092D220 status=cleaned name=BaseModUI::CBaseModPanel::vfunc_134 subsys=client_entities
extern "C" DECOMP_NOINLINE void CBaseModPanel_PaintBackground_14092D220(BaseModPanel* self)
{
    if (self->m_bSkipPaint)
        return;

    const char* level = g_pClientMode_14D415040->vtable->GetLevelName(g_pClientMode_14D415040);
    if (level && level[0] && !g_pClientMode_14D415040->vtable->IsInGame(g_pClientMode_14D415040))
        return;

    const char* level2 = g_pClientMode_14D415040->vtable->GetLevelName(g_pClientMode_14D415040);
    if (level2 && level2[0] && g_pClientMode_14D415040->vtable->IsInGame(g_pClientMode_14D415040))
        return;

    int w, h;
    VGuiPanel* vguiPanel = g_pVGuiPanel_14D40B358;
    vguiPanel->vtable->GetSize(vguiPanel, self->vtable->GetVPanel(self), w, h);

    if (g_pClientMode_14D415040->vtable->IsBlackout(g_pClientMode_14D415040))
    {
        g_pVGuiSurface_14D40B3B0->vtable->DrawSetColorPacked(g_pVGuiSurface_14D40B3B0, Color(0, 0, 0, 255));
        g_pVGuiSurface_14D40B3B0->vtable->DrawFilledRect(g_pVGuiSurface_14D40B3B0, 0, 0, w, h);
        return;
    }

    if (self->m_bHasBlur && Panel_ShouldShowBg_14092B610(self))
    {
        if (Panel_DrawBgLayer_14092CEA0(self, self->m_nSlot))
            return;
        Panel_RefreshBg_14092CBF0(self);
    }

    if (Hud_IsOverlayActive_140752AB0())
        return;

    g_pVGuiSurface_14D40B3B0->vtable->DrawSetColor(g_pVGuiSurface_14D40B3B0, 64, 64, 30, 255);
    g_pVGuiSurface_14D40B3B0->vtable->DrawSetTexture(g_pVGuiSurface_14D40B3B0, self->m_nBgTexture);
    g_pVGuiSurface_14D40B3B0->vtable->DrawTexturedRect(g_pVGuiSurface_14D40B3B0, 0, 0, w, h);
}
} // namespace src_m1

// --- Merged from fc3_chat_entry_key.cpp ---
namespace src_m2 {
// Hud chat entry key handler: handles enter submit, tab completion, history navigation, and escape.

namespace
{
struct InputSystem
{
    struct VTable
    {
        void* pad0[0x90 / 8];
        bool (*IsButtonDown)(InputSystem*, int code);
    }* vtable;
};

struct ClientMode
{
    struct VTable
    {
        void* pad0[0x868 / 8];
        void (*Say)(ClientMode*, const char* text, int mode, bool team);
    }* vtable;
};

struct ChatHistory
{
    struct VTable
    {
        void* pad0[0x830 / 8];
        void (*Clear)(ChatHistory*);
        void (*Prev)(ChatHistory*);
        void (*Next)(ChatHistory*);
        void (*Cycle)(ChatHistory*, s64 dir);
    }* vtable;
};

struct ChatTextEntry
{
    struct VTable
    {
        void* pad0[0x780 / 8];
        void (*SetText)(ChatTextEntry*, const char* text);
        void* pad1[(0x790 - 0x788) / 8];
        void (*GetText)(ChatTextEntry*, char* buf, int bufSize);
        void* pad2[(0x980 - 0x798) / 8];
        void (*HandleEnter)(ChatTextEntry*, bool shift);
    }* vtable;
};

struct ChatTextWrapper
{
    byte pad_00[0x288];
    ChatTextEntry* m_pTextEntry; // +0x288
};

struct CBaseHudChat
{
    byte pad_00[0x2f0];
    int m_nState;                 // +0x2f0
    int m_nMode;                  // +0x2f4
    byte pad_2f8[0x24];
    int m_nChannel;               // +0x31c
    ChatTextWrapper* m_pWrapper;  // +0x320
    ChatHistory* m_pHistory;      // +0x328
};

struct CBaseHudChatEntry
{
    byte pad_00[0x770];
    CBaseHudChat* m_pChat;        // +0x770 (0xee * 8)
};

extern "C" InputSystem* g_pInputSystem_14D40B3B8;
extern "C" ClientMode* g_pClientMode_14D415040;
extern "C" void Panel_StopChat_1406F4250(CBaseHudChat* chat);
extern "C" void BaseChatEntry_OnKeyCodePressed_1404F6560(CBaseHudChatEntry* self, int code);
}

// @decomp va=0x1406f26d0 symbol=CBaseHudChatEntry_OnKeyCodePressed_1406F26D0 status=cleaned name=CBaseHudChatEntry::vfunc_129 subsys=client_entities
extern "C" DECOMP_NOINLINE void CBaseHudChatEntry_OnKeyCodePressed_1406F26D0(CBaseHudChatEntry* self, int code)
{
    bool shift = g_pInputSystem_14D40B3B8->vtable->IsButtonDown(g_pInputSystem_14D40B3B8, 0x53)
              || g_pInputSystem_14D40B3B8->vtable->IsButtonDown(g_pInputSystem_14D40B3B8, 0x54);

    switch (code)
    {
    case 0x33:
    case 0x40:
    {
        CBaseHudChat* chat = self->m_pChat;
        ChatTextEntry* entry = chat->m_pWrapper->m_pTextEntry;
        entry->vtable->HandleEnter(entry, shift);

        char buf[0x100];
        chat->m_pWrapper->m_pTextEntry->vtable->GetText(chat->m_pWrapper->m_pTextEntry, buf, sizeof(buf));

        char* p = buf;
        while (*p)
        {
            if (static_cast<byte>(*p - 9) > 4 && *p != ' ')
                break;
            ++p;
        }

        int len = static_cast<int>(std::strlen(p));
        if (len > 0)
        {
            char* end = p + len - 1;
            while (static_cast<byte>(*end - 9) <= 4 || *end == ' ')
            {
                *end = '\0';
                --end;
            }
            g_pClientMode_14D415040->vtable->Say(g_pClientMode_14D415040, p, chat->m_nChannel, chat->m_nMode == 1);
        }

        chat->m_pWrapper->m_pTextEntry->vtable->SetText(chat->m_pWrapper->m_pTextEntry, "");
        chat->m_pHistory->vtable->Clear(chat->m_pHistory);
        if (chat->m_nState != 2)
            chat->m_nState = 0;
    }
    case 0x46:
        Panel_StopChat_1406F4250(self->m_pChat);
        break;
    case 0x43:
        return;
    case 0x58:
        self->m_pChat->m_pHistory->vtable->Cycle(self->m_pChat->m_pHistory, 1);
        return;
    case 0x5a:
        if (!shift)
        {
            self->m_pChat->m_pHistory->vtable->Cycle(self->m_pChat->m_pHistory, -1);
            return;
        }
        break;
    case 0x4c:
        if (!shift)
        {
            self->m_pChat->m_pHistory->vtable->Prev(self->m_pChat->m_pHistory);
            return;
        }
        break;
    case 0x4d:
        if (!shift)
        {
            self->m_pChat->m_pHistory->vtable->Next(self->m_pChat->m_pHistory);
            return;
        }
        break;
    default:
        break;
    }

    BaseChatEntry_OnKeyCodePressed_1404F6560(self, code);
}
} // namespace src_m2
