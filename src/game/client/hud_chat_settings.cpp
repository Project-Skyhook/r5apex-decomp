// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "mathlib/vector.h"
#include <intrin.h>
#include <new>
#include "tier1/stricmp.h"

namespace HudChatSettings
{
struct KeyValues
{
    byte prefix[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte beforeType[12];
    signed char type;
};

struct Layout
{
    u16 left, top, right, bottom;
    byte beforeAnchor[6];
    byte anchor;
    byte beforeResize[5];
    byte resize;
};

struct SettingsPanel
{
    struct Table
    {
        void* beforeApplySettings[6];
        void (*ApplySettings)(SettingsPanel*, KeyValues*);
    }* table;
};

struct ChatEntry
{
    byte beforeFocusFlag[1912];
    bool stopMessageModeOnFocusLoss;
};

struct ChatInput
{
    struct Table
    {
        void* (*GetHandle)(ChatInput*);
        void* beforeEnable[37];
        void (*SetEnabled)(ChatInput*, bool);
    }* table;
    byte beforeLayout[236 - 8];
    u16 left, top, right, bottom;
    byte beforeAnchor[6];
    byte anchor;
    byte beforeResize[5];
    byte resize;
    byte beforeEntry[648 - 236 - sizeof(Layout)];
    ChatEntry* entry;
};

struct History
{
    struct Table
    {
        void* beforeFont[243];
        void (*SetFont)(History*, unsigned);
        void* beforeHideScrollbar[16];
        void (*SetUnusedScrollbarInvisible)(History*, bool);
        void* beforeInteractive[5];
        void (*SetInteractive)(History*, bool);
    }* table;
    byte beforeLayout[236 - 8];
    u16 left, top, right, bottom;
    byte beforeAnchor[6];
    byte anchor;
    byte beforeResize[5];
    byte resize;
};

struct HudChat
{
    struct Table
    {
        void* beforeLayout[72];
        void (*PerformLayout)(HudChat*, int, int);
    }* table;
    byte beforePanelPosition[228 - 8];
    int panelPosition;
    byte beforeSettingsPanel[640 - 232];
    SettingsPanel* settingsPanel;
    byte beforeApplied[723 - 648];
    bool settingsApplied;
    bool showInputBox;
    byte beforeFont[3];
    unsigned font;
    byte beforeEntryHeight[4];
    int entryHeight, minimumEntryHeight;
    byte beforeBorder[4];
    int border;
    byte beforeSavedPosition[12];
    int savedPosition;
    byte beforeColors[16];
    Color32 historyBackground, inputBackground, focusedInputBackground;
    int destination;
    ChatInput* input;
    History* history;
};

struct Scheme
{
    struct Table
    {
        void* beforeGetFont[3];
        unsigned (*GetFont)(Scheme*, const char*, bool);
    }* table;
};

struct SchemeManager
{
    struct Table
    {
        void* beforeGetSchemeId[5];
        unsigned (*GetSchemeId)(SchemeManager*, const char*);
        void* beforeGetScheme[3];
        Scheme* (*GetScheme)(SchemeManager*, unsigned);
    }* table;
};

struct Surface
{
    struct Table
    {
        void* beforeScreenSize[54];
        void (*GetScreenSize)(Surface*, int*, int*);
    }* table;
};

struct PanelManager
{
    struct Table
    {
        void* beforeSetSize[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* table;
};

static_assert(offsetof(KeyValues, type) == 0x28, "Setting type");
static_assert(offsetof(History, resize) == 0x100, "History resize flags");
static_assert(offsetof(HudChat, destination) == 796, "HUD chat destination");
static_assert(offsetof(HudChat, history) == 808, "HUD chat history panel");
static_assert(offsetof(ChatInput, entry) == 648, "HUD chat entry panel");
static_assert(offsetof(History::Table, SetInteractive) == 2128, "History interaction slot");
static_assert(offsetof(Layout, resize) == 20, "Panel layout resize flags");

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" Surface* g_pVGuiSurface_14D40B3B0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_ApplySettings_1404CA510(HudChat*, KeyValues*);
extern "C" KeyValues* FindSetting_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" Color32* KV_GetColor_140474EB0(KeyValues*, Color32*, const char*, const Color32&);
extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}
extern "C" void DevWarning_1408DDB70(const char*, ...);
extern "C" void Panel6F4_SetState_1406F4150(HudChat*, int, bool);
extern "C" void MakePopupEx_1404C82D0(HudChat*, bool, bool);
extern "C" void SetFadeAlpha_6F4390(HudChat*, float);
extern "C" void ClientPanel_SetMode(HudChat*, int);

static FORCEINLINE int ReadInteger(const KeyValues* value, int fallback = 0)
{
    if (value)
    {
        switch (value->type)
        {
        case 1:
            return ParseInt_1411ADD80(value->text);
        case 3:
            return _mm_cvttss_si32(_mm_set_ss(value->value.real));
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
        }
    }
    return fallback;
}

// @decomp va=0x1406f3280 symbol=ApplyHudChatSettings_1406F3280 status=cleaned name=CBaseHudChat::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyHudChatSettings_1406F3280(HudChat* chat, KeyValues* settings)
{
    Panel_ApplySettings_1404CA510(chat, settings);
    chat->settingsPanel->table->ApplySettings(chat->settingsPanel, settings);
    chat->savedPosition = chat->panelPosition;

    const int alwaysOn = ReadInteger(FindSetting_1404744E0(settings, "messageModeAlwaysOn", false));
    const int fade = ReadInteger(FindSetting_1404744E0(settings, "menuModeWithFade", false));
    const int hideInput = ReadInteger(FindSetting_1404744E0(settings, "hideInputBox", false));
    if (hideInput)
        chat->showInputBox = false;
    if (alwaysOn)
    {
        if (fade)
            DevWarning_1408DDB70("Cannot set both messageModeAlwaysOn and menuModeWithFade! Please pick either.");
        Panel6F4_SetState_1406F4150(chat, 2, false);
        SetFadeAlpha_6F4390(chat, 1.f);
    }
    else
    {
        if (!fade)
            MakePopupEx_1404C82D0(chat, true, false);
        SetFadeAlpha_6F4390(chat, 0.f);
    }

    auto* hideScrollbar = FindSetting_1404744E0(settings, "setUnusedScrollbarInvisible", false);
    const bool hide = ReadInteger(hideScrollbar) != 0;
    chat->history->table->SetUnusedScrollbarInvisible(chat->history, hide);
    const bool stopOnBlur = ReadInteger(FindSetting_1404744E0(settings, "stopMessageModeOnFocusLoss", false)) != 0;
    chat->input->entry->stopMessageModeOnFocusLoss = stopOnBlur;

    const auto* interactive = FindSetting_1404744E0(settings, "interactive", false);
    if (interactive && !ReadInteger(interactive))
    {
        chat->history->table->SetInteractive(chat->history, false);
        chat->input->table->SetEnabled(chat->input, false);
    }
    if (hideInput)
        chat->input->table->SetEnabled(chat->input, false);

    const auto* border = FindSetting_1404744E0(settings, "chatBorderThickness", false);
    int thickness;
    if (border && ReadInteger(border) <= 0)
        thickness = 0;
    else
        thickness = ReadInteger(FindSetting_1404744E0(settings, "chatBorderThickness", false), 5);
    chat->border = thickness;

    const char* destination = GetString_140474AE0(settings, "destination", "match");
    if (!destination || !Compare_140466D30(destination, "match"))
        chat->destination = 1;
    else if (!Compare_140466D30(destination, "chatroom"))
        chat->destination = 0;
    const bool teamChat = ReadInteger(FindSetting_1404744E0(settings, "teamChat", false)) != 0;
    ClientPanel_SetMode(chat, teamChat);

    // Color lookup and screen measurement use the same output storage in sequence.
    union { Color32 color; int screenHeight; } scratch;
    auto* color = new (&scratch.color) Color32;
    chat->historyBackground = *KV_GetColor_140474EB0(settings, color, "chatHistoryBgColor", chat->historyBackground);
    chat->inputBackground = *KV_GetColor_140474EB0(settings, color, "chatEntryBgColor", chat->inputBackground);
    chat->focusedInputBackground = *KV_GetColor_140474EB0(settings, color, "chatEntryBgColorFocused", chat->focusedInputBackground);

    auto* schemes = g_SchemeManager_14D40B3A8;
    const unsigned schemeId = schemes->table->GetSchemeId(schemes, "basemodui_scheme");
    const int destinationMode = chat->destination;
    schemes = g_SchemeManager_14D40B3A8;
    auto* scheme = schemes->table->GetScheme(schemes, schemeId);
    const unsigned font = scheme->table->GetFont(scheme, destinationMode ? "ChatFont" : "ChatroomFont", false);
    chat->font = font;
    chat->history->table->SetFont(chat->history, font);

    int screenWidth;
    auto* screenHeight = new (&scratch.screenHeight) int;
    const int entryHeight = chat->entryHeight;
    auto* surface = g_pVGuiSurface_14D40B3B0;
    surface->table->GetScreenSize(surface, &screenWidth, screenHeight);
    const int minimumHeight = chat->minimumEntryHeight;
    const int inset = chat->border;
    // Scale from the 1080-line layout before clamping to the minimum input height.
    const __m128 pixels = _mm_set1_ps(float(*screenHeight));
    auto* historyLayout = chat->history;
    historyLayout->left = inset;
    historyLayout->top = inset;
    const __m128 scaleFactor = _mm_set1_ps(float(entryHeight));
    int height = _mm_cvtss_si32(_mm_set_ss(_mm_cvtss_f32(_mm_mul_ss(pixels, scaleFactor)) / 1080.f));
    if (height < minimumHeight)
        height = minimumHeight;
    historyLayout->resize &= 0xf3;
    historyLayout->anchor &= 0xf0;
    historyLayout->resize |= 3;
    historyLayout->right = static_cast<u16>(0u - static_cast<unsigned>(inset));
    historyLayout->bottom = static_cast<u16>(-static_cast<u16>(height) - 2u * static_cast<unsigned>(inset));

    const int inputInset = chat->border;
    auto* inputLayout = chat->input;
    inputLayout->anchor &= 0xf2;
    inputLayout->resize &= 0xf1;
    inputLayout->anchor |= 2;
    inputLayout->resize |= 1;
    inputLayout->left = inputInset;
    inputLayout->top = static_cast<u16>(0u - static_cast<unsigned>(inputInset));
    inputLayout->right = static_cast<u16>(0u - static_cast<unsigned>(inputInset));
    inputLayout->bottom = 0;
    auto* manager = g_PanelManager_14D40B358;
    auto* managerTable = manager->table;
    const auto panel = chat->input->table->GetHandle(chat->input);
    managerTable->SetSize(manager, panel, 0, height);
    chat->table->PerformLayout(chat, 0, 0);
    chat->settingsApplied = true;
}

}
