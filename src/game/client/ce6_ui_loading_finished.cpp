#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CGameUI::OnLevelLoadingFinished.
// ---------------------------------------------------------------------------

namespace {
struct Registry;
struct Engine;
struct PanelSurface;
struct ClientPanel;
struct KeyValues;
struct KeyValuesSystem;
struct RegistryMethods {
    void* pad00[0xb8 / 8];
    void (*Post)(Registry*, ClientPanel*, KeyValues*, void*, float);
};
struct PanelSurfaceMethods {
    void* pad00[0xf0 / 8];
    void (*SetPanelVisible)(PanelSurface*, ClientPanel*, bool);
    void* padf8[(0x148 - 0xf8) / 8];
    void (*Refresh)(PanelSurface*, ClientPanel*);
};
struct EngineMethods {
    void* pad00[0x618 / 8];
    bool (*IsInGame)(Engine*);
};
struct Registry { RegistryMethods* methods; };
struct PanelSurface { PanelSurfaceMethods* methods; };
struct Engine { EngineMethods* methods; };
struct KeyValuesMethods {
    void* pad00;
    KeyValues* (*Allocate)(KeyValuesSystem*, uint32);
    void* pad10[(0x50 - 0x10) / 8];
    int (*FindSymbol)(KeyValuesSystem*, int*, const char*, bool);
};
struct KeyValuesSystem { KeyValuesMethods* methods; };
struct KeyValues {
    uint32 nameAndFlags;
    uint64 text;
    uint64 wideText;
    uint64 data;
    uint64 pad20;
    uint16 type;
    uint16 attributes;
    uint64 peer;
    uint64 child;
    uint64 chain;
    uint64 pad48;
};

extern "C" Registry* g_VGui_14D40B3C0;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" Engine* g_Engine_14D415040;
extern "C" ClientPanel* g_LoadingPanel_14D4DCFB0;
extern "C" KeyValuesSystem g_KeyValues_141F105C0;

static FORCEINLINE KeyValues* CreateMessage(const char* name, uint64 empty, int& symbol) {
    KeyValues* message = g_KeyValues_141F105C0.methods->Allocate(&g_KeyValues_141F105C0, sizeof(KeyValues));
    if (message) {
        message->nameAndFlags &= 0xff000000u;
        reinterpret_cast<byte*>(&message->nameAndFlags)[3] = static_cast<byte>(empty);
        message->type = static_cast<uint16>(empty);
        message->attributes = static_cast<uint16>(empty);
        message->child = empty;
        message->peer = empty;
        message->chain = empty;
        message->text = empty;
        message->wideText = empty;
        message->data = empty;
        symbol = -1;
        const int attributes = g_KeyValues_141F105C0.methods->FindSymbol(&g_KeyValues_141F105C0, &symbol, name, true);
        message->nameAndFlags &= 0xff000000u;
        message->nameAndFlags |= static_cast<uint32>(symbol) & 0xffffffu;
        reinterpret_cast<byte*>(&message->nameAndFlags)[3] = static_cast<byte>(attributes);
        message->attributes = static_cast<uint16>(attributes >> 8);
        return message;
    }
    return nullptr;
}
}

struct SymbolScratch { int symbol; int reserved; };

// @decomp va=0x140924d30 symbol=GameUI_OnLevelLoadingFinished status=cleaned name=CGameUI::OnLevelLoadingFinished subsys=client_entities
extern "C" void GameUI_OnLevelLoadingFinished(SymbolScratch scratch) {
    if (g_LoadingPanel_14D4DCFB0) {
        if (g_Engine_14D415040->methods->IsInGame(g_Engine_14D415040)) {
            KeyValues* message = CreateMessage("LoadedIntoGame", 0, scratch.symbol);
            g_VGui_14D40B3C0->methods->Post(g_VGui_14D40B3C0, g_LoadingPanel_14D4DCFB0, message, nullptr, 0.0f);
        } else {
            g_PanelSurface_14D40B358->methods->SetPanelVisible(g_PanelSurface_14D40B358, g_LoadingPanel_14D4DCFB0, false);
            g_PanelSurface_14D40B358->methods->Refresh(g_PanelSurface_14D40B358, g_LoadingPanel_14D4DCFB0);
        }
        KeyValues* message = CreateMessage("HideAsLoadingPanel", 0, scratch.symbol);
        g_VGui_14D40B3C0->methods->Post(g_VGui_14D40B3C0, g_LoadingPanel_14D4DCFB0, message, nullptr, 0.0f);
    }
}
