#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned, unsigned long, const char*, int, wchar_t*, int);

namespace
{
struct History
{
    struct Methods
    {
        void* reserved[250];
        void (*InsertChar)(History*, wchar_t);
        void (*InsertText)(History*, const wchar_t*);
        void* reserved2[16];
        void (*SetTextColor)(History*, u32);
        void* reserved3;
        void (*SetFade)(History*, float, float);
    }* methods;
};

struct Chat
{
    byte reserved[0x2d3];
    bool enabled;
    byte reserved2[0x308 - 0x2d4];
    u32 messageColor;
    u32 authorColor;
    byte reserved3[0x31c - 0x310];
    int channel;
    byte reserved4[0x328 - 0x320];
    History* history;
};

struct FadeSettings
{
    byte reserved[0x68];
    float value;
    int enabled;
};

extern "C" FadeSettings* g_ChatFadeEnabled_1422C7738;
extern "C" FadeSettings* g_ChatFadeTime_1422C8718;
extern "C" FadeSettings* g_ChatVisibleTime_1422D0088;
}

// @decomp va=0x1406f3f70 symbol=AppendHudChatMessage status=cleaned name=AppendHudChatMessage subsys=client_entities
extern "C" DECOMP_NOINLINE bool AppendHudChatMessage(Chat* chat, const char* message, const char* author, int channel)
{
    if (!chat->enabled)
        return false;
    if (channel != chat->channel)
        return true;

    chat->history->methods->InsertChar(chat->history, L'\n');
    float fade = 0.0f;
    wchar_t text[256];

    if (author)
    {
        chat->history->methods->SetTextColor(chat->history, chat->authorColor);
        if (MultiByteToWideChar(65001, 0, author, -1, text, 256) == 0)
        {
            _ReadBarrier();
            text[0] = L'\0';
        }
        chat->history->methods->InsertText(chat->history, text);
        chat->history->methods->InsertText(chat->history, L": ");

        float authorFade, authorVisible;
        if (g_ChatFadeEnabled_1422C7738->enabled == 0)
        {
            authorFade = 0.0f;
            authorVisible = 0.0f;
        }
        else
        {
            authorFade = g_ChatFadeTime_1422C8718->value;
            authorVisible = g_ChatVisibleTime_1422D0088->value;
        }

        chat->history->methods->SetFade(chat->history, authorVisible, authorFade);
    }

    chat->history->methods->SetTextColor(chat->history, chat->messageColor);
    if (MultiByteToWideChar(65001, 0, message, -1, text, 256) == 0)
    {
        _ReadBarrier();
        text[0] = L'\0';
    }
    chat->history->methods->InsertText(chat->history, text);

    float visible;
    if (g_ChatFadeEnabled_1422C7738->enabled == 0)
        visible = 0.0f;
    else
    {
        fade = g_ChatFadeTime_1422C8718->value;
        visible = g_ChatVisibleTime_1422D0088->value;
    }
    chat->history->methods->SetFade(chat->history, visible, fade);
    return true;
}
