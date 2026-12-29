// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Color
{
    u32 rgba;

    Color& operator=(const Color& src)
    {
        rgba = src.rgba;
        return *this;
    }
};

struct Scheme
{
    virtual void Reserved() = 0;
    virtual const char* GetResourceString(const char*) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual Color GetColor(const char*, Color) = 0;
};
struct FontManager
{
    struct Methods
    {
        void* pad00[0x500 / 8];
        uint16_t (*GetFont)(FontManager*, const char*);
    }* methods;
};
struct ChatInput
{
    struct Methods
    {
        void* pad00[0x7a8 / 8];
        void (*SetFont)(ChatInput*, uint16_t);
        void (*SetAsianFont)(ChatInput*, uint16_t);
        void (*SetFontHeight)(ChatInput*, int);
        void (*SetAsianFontHeight)(ChatInput*, int);
    }* methods;
};
struct HudChat
{
    struct Methods
    {
        void* pad00[0x470 / 8];
        void (*SetKeyboardInput)(HudChat*, bool);
        void (*SetMouseInput)(HudChat*, bool);
    }* methods;
    byte pad08[0x2dc - 8];
    uint16_t font;
    uint16_t asianFont;
    int fontHeight;
    int asianFontHeight;
    int asianBoxHeight;
    int pad2ec;
    int inputMode;
    byte pad2f4[0xc];
    Color friendly;
    Color enemy;
    Color neutral;
    Color room;
    byte pad310[0x18];
    ChatInput* input;
};
extern "C" FontManager* g_FontManager_14D40B3B0;
extern "C" void ApplyBasePanelScheme_1404C98C0(HudChat*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x1406f3900 symbol=ApplyHudChatScheme_1406F3900 status=cleaned name=CBaseHudChat::ApplySchemeSettings subsys=client_entities
extern "C" void ApplyHudChatScheme_1406F3900(HudChat* chat, Scheme* scheme)
{
    ApplyBasePanelScheme_1404C98C0(chat, scheme);

    chat->friendly = scheme->GetColor("Chat.FriendlyFontColor", chat->friendly);
    chat->enemy = scheme->GetColor("Chat.EnemyFontColor", chat->enemy);
    chat->neutral = scheme->GetColor("Chat.NeutralFontColor", chat->neutral);
    chat->room = scheme->GetColor("Chat.ChatroomNameColor", chat->room);

    auto* manager = g_FontManager_14D40B3B0;
    auto* methods = manager->methods;
    chat->font = methods->GetFont(manager, scheme->GetResourceString("Chat.RuiFont"));
    manager = g_FontManager_14D40B3B0;
    methods = manager->methods;
    chat->asianFont = methods->GetFont(manager, scheme->GetResourceString("Chat.RuiAsianFont"));
    chat->fontHeight = ParseInt_1411ADD80(scheme->GetResourceString("Chat.RuiFontHeight"));
    chat->asianBoxHeight = ParseInt_1411ADD80(scheme->GetResourceString("Chat.AsianBoxHeight"));

    auto* input = chat->input;
    input->methods->SetFont(input, chat->font);
    input = chat->input;
    input->methods->SetAsianFont(input, chat->asianFont);
    input = chat->input;
    input->methods->SetFontHeight(input, chat->fontHeight);
    input = chat->input;
    input->methods->SetAsianFontHeight(input, chat->asianFontHeight);
    chat->methods->SetMouseInput(chat, chat->inputMode != 0);
    chat->methods->SetKeyboardInput(chat, chat->inputMode != 0);
}
