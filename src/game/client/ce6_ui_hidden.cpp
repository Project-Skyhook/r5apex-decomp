#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CGameUI::OnGameUIHidden.
// ---------------------------------------------------------------------------

namespace {
struct Shape;
struct GameUI;
struct Registry;
struct PanelSurface;
struct KeyValues;
struct KeyValuesSystem;
struct Registration;
struct ClientState {
    byte pad000[0x10];
    uint8 state;
};
struct GameUIMethods {
    void* pad000[0x130 / 8];
    void (*SetVisible)(GameUI*, bool);
    void* pad138[(0x158 - 0x138) / 8];
    void (*Post)(GameUI*, Shape*, KeyValues*, float);
};
struct GameUI {
    GameUIMethods* methods;
    byte pad008[0x2dc - 8];
    uint16 registration;
    byte pad2de[0x2fc - 0x2de];
    bool activated;
    byte pad2fd[0x320 - 0x2fd];
    int64 handle;
    byte pad328[0x358 - 0x328];
    float lastChanged;
    int activeCount;
    bool showOnResume;
    byte pad361[0x3d8 - 0x361];
    int pendingCount;
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    Shape* (*Resolve)(PanelSurface*, void*, const char*);
};
struct KeyValuesMethods {
    void* pad00;
    KeyValues* (*Allocate)(KeyValuesSystem*, uint32);
    void* pad10[(0x50 - 0x10) / 8];
    int (*FindSymbol)(KeyValuesSystem*, int*, const char*, bool);
};
struct RegistrationMethods {
    void* pad00[0x48 / 8];
    void (*Remove)(Registration*, uint16);
};
struct Registry { RegistryMethods* methods; };
struct PanelSurface { SurfaceMethods* methods; };
struct KeyValuesSystem { KeyValuesMethods* methods; };
struct Registration { RegistrationMethods* methods; };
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

extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" KeyValuesSystem g_KeyValues_141F105C0;
extern "C" Registration* g_Registrations_14D40B2F0;
extern "C" volatile int g_GameUIState_14D4DCF8C;

static FORCEINLINE Shape* FindPanel(int64 handle) {
    if (handle == -1)
        return nullptr;
    void* found = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
    if (!found)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->Resolve(g_PanelSurface_14D40B358, found, g_ClientModule_167F4FAF0);
}

static FORCEINLINE KeyValues* CreateMessage(const char* name, uint64 empty) {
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
        int symbol = -1;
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

// @decomp va=0x140923e70 symbol=GameUI_OnGameUIHidden status=cleaned name=CGameUI::OnGameUIHidden subsys=client_entities
extern "C" void GameUI_OnGameUIHidden(ClientState* client) {
    GameUI* ui = g_pGameUI_14D4DCFE8;
    const uint8 previous = client->state;
    client->state = previous & ~2u;
    ui->methods->SetVisible(ui, false);
    const uint64 empty = 0;
    if (Shape* panel = FindPanel(ui->handle)) {
        KeyValues* message = CreateMessage("GameUIHidden", empty);
        ui->methods->Post(ui, panel, message, 0.0f);
    }
    const uint16 registration = ui->registration;
    if (registration != 0xffff) {
        Registration* table = g_Registrations_14D40B2F0;
        ui->registration = 0xffff;
        table->methods->Remove(table, registration);
    }
    ui->activated = false;
    ui->lastChanged = -1.0f;
    ui->activeCount = 0;
    ui->showOnResume = false;
    ui->pendingCount = 0;
    if (previous & 2) {
        g_GameUIState_14D4DCF8C = 0;
    }
}
