// Hud chat entry key handler: handles enter submit, tab completion, history navigation, and escape.
#include "tier0/platform.h"
#include <cstring>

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
