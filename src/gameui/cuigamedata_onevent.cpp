#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "tier1/stricmp.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace BaseModUI_UIGD
{
struct KeyValues
{
    u8 pad00[0x03];
    u8 symLo;
    u8 pad04[0x26];
    u16 symHi;
};

struct IKeyValuesSystemVtbl
{
    void* pad00[4];
    const char* (*GetStringForSymbol)(struct IKeyValuesSystem*, u32 sym); // +0x20
};

struct IKeyValuesSystem
{
    IKeyValuesSystemVtbl* vtbl;
    const char* GetStringForSymbol(u32 sym)
    {
        return vtbl->GetStringForSymbol(this, sym);
    }
};

struct PanelVtbl
{
    u8 pad00[0x98];
    void* (*GetPanel)(void*, s64 handle); // +0x98
};

struct PanelMgr
{
    PanelVtbl* vtbl;
};

struct BaseModFrame
{
    void* vtbl;
    u8 pad08[0x414];
    s32 windowType; // +0x41c
};

struct VGuiVtbl
{
    u8 pad00[0x270];
    BaseModFrame* (*Cast)(void*, void* p, void* tag); // +0x270
};

struct VGuiMgr
{
    VGuiVtbl* vtbl;
};

struct IBaseModPanel
{
    u8 pad00[0x138];
    bool (*IsActive)(void*); // +0x138
};

struct BaseModPanel
{
    IBaseModPanel* vtbl;
    u8 pad08[0x300];
    s64 handles[4];   // +0x308
    u8 pad328[0x10];
    u32 count;        // +0x338
    u8 pad33c[0x08];
    u32 state344;     // +0x344
    u8 pad348[0x33];
    bool suppress;    // +0x37b
};

struct IEngineClient
{
    u8 pad00[0xb8];
    void (*ExecuteClientCmd)(void*, const char* cmd); // +0xb8
    u8 padc0[0x580];
    void (*StopAllSounds)(void*); // +0x640
    u8 pad648[0x270];
    s32 (*GetActiveSplitScreenPlayerSlot)(void*); // +0x8b8
    void (*SetActiveSplitScreenPlayerSlot)(void*, s32 slot); // +0x8c0
};

struct EngineClient
{
    IEngineClient* vtbl;
};

struct MessageBoxData
{
    const char* title;    // +0x00
    const char* text;     // +0x08
    void* cb0;            // +0x10
    bool okBtn;           // +0x18
    u8 pad19[0x07];
    void* cb1;            // +0x20
    void* cb2;            // +0x28
    bool cancelBtn;       // +0x30
    u8 pad31[0x07];
    void* cb3;            // +0x38
    void* cb4;            // +0x40
    bool flag48;          // +0x48
    u8 pad49[0x07];
    __m128i ext50;        // +0x50
};

struct DisconnectPattern
{
    const char* pattern;
    const char* locKey;
    s32 mode; // 0 = exact, 1 = stristr, 2 = strstr
};

struct CUIGameData
{
    void* vtbl;
    u8 pad08[0x48];
    bool xuiOpen;        // +0x50
    u8 pad51;
    char attractState[128]; // +0x52
};

extern "C" {
    const char* GetString_140474AE0(KeyValues* kv, const char* key, const char* def);
    s32 GetInt_1404748F0(KeyValues* kv, const char* key, s32 def);
    const char* StrStr_14047C440(const char* s, const char* sub);
    const char* StrIStr_14047C870(const char* s, const char* sub);
    void* GetWindow_14092AA60(BaseModPanel* panel, s32* type, s32 flags, s32 arg3);
    void* GetMessageBox_140939C20();
    void SetMessageBox_1409406F0(void* box, const MessageBoxData* data);
    void CloseOverlay_14093BD40(BaseModPanel* panel, s32 flag);
    void RefreshPanel_14092B8C0(BaseModPanel* panel);
    void ScriptCall_141055BF0(void* script, const char* fn, s32 a, s32 b, void* c, void* d);
    char* CopyText_1411BD6D0(char* dst, const char* src, size_t n);

    extern IKeyValuesSystem g_KvSys_141F105C0;
    extern EngineClient* g_pEngine_14D415040;
    extern BaseModPanel* g_pPanel_14D4DCFE8;
    extern BaseModPanel* g_pOverlay_14D4DCFD8;
    extern PanelMgr* g_pPanelMgr_14D40B3C0;
    extern VGuiMgr* g_pVGui_14D40B358;
    extern u8 g_FrameTag_167F4FAF0;
    extern void* g_pScript_14D4151F0;
    extern bool g_bSkipScript_14D46CBD9;
    extern const char* g_ScriptFn0_14171FF68;
    extern const char* g_ScriptFn1_14171FF48;
}

static FORCEINLINE void* GetMsgBoxWin(BaseModPanel* p, s32 t, s32 f = 0, s32 a = 0) { s32 type = t; return GetWindow_14092AA60(p, &type, f, a); }
static FORCEINLINE void CloseAllWindows()
{
    g_pEngine_14D415040->vtbl->StopAllSounds(g_pEngine_14D415040);
    BaseModPanel* panel = g_pPanel_14D4DCFE8;
    bool prev = panel->suppress;
    panel->suppress = true;
    if (g_pOverlay_14D4DCFD8 && g_pOverlay_14D4DCFD8->vtbl->IsActive(g_pOverlay_14D4DCFD8))
    {
        BaseModPanel* ov = g_pOverlay_14D4DCFD8;
        g_pOverlay_14D4DCFD8 = nullptr;
        CloseOverlay_14093BD40(ov, 0);
    }
    for (s32 i = 0; i < 4; ++i)
    {
        s64 h = panel->handles[i];
        if (h == -1)
            continue;
        void* p = g_pPanelMgr_14D40B3C0->vtbl->GetPanel(g_pPanelMgr_14D40B3C0, h);
        if (!p)
            continue;
        BaseModFrame* f = g_pVGui_14D40B358->vtbl->Cast(g_pVGui_14D40B358, p, &g_FrameTag_167F4FAF0);
        if (!f)
            continue;
        switch (f->windowType)
        {
        case 1:
        case 4:
            {
                void (*closeFn)(void*) = reinterpret_cast<void (**)(void*)>(f->vtbl)[0x860 / 8];
                closeFn(f);
                panel->handles[i] = -1;
            }
            break;
        case 5:
            panel->state344 = 0;
            break;
        case 0:
        case 2:
        case 3:
        default:
            {
                void (*closeFn)(void*) = reinterpret_cast<void (**)(void*)>(f->vtbl)[0x860 / 8];
                closeFn(f);
                panel->handles[i] = -1;
            }
            break;
        }
    }
    panel->count = 0;
    PointerOps::ThroughCarry(panel)->suppress = prev;
}

} // namespace BaseModUI_UIGD

using namespace BaseModUI_UIGD;
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right) { return V_stricmp_Unrolled(left, right); }

// @decomp va=0x140939d10 symbol=CUIGameData_OnEvent_140939D10 status=cleaned name=CUIGameData::OnEvent subsys=client_entities
extern "C" DECOMP_NOINLINE void CUIGameData_OnEvent_140939D10(CUIGameData* self, KeyValues* ev)
{
    const char* name = ev
        ? g_KvSys_141F105C0.GetStringForSymbol((static_cast<u32>(ev->symHi) << 8) | ev->symLo)
        : "";

    if (!Compare_140466D30("OnSysXUIEvent", name))
    {
        const char* action = GetString_140474AE0(ev, "action", "");
        self->xuiOpen = Compare_140466D30("opening", action) == 0;
        return;
    }
    if (!Compare_140466D30("OnProfileUnavailable", name))
    {
        if (!g_pPanel_14D4DCFE8->vtbl->IsActive(g_pPanel_14D4DCFE8))
            g_pEngine_14D415040->vtbl->ExecuteClientCmd(g_pEngine_14D415040, "gameui_activate");
        BaseModPanel* panel = g_pPanel_14D4DCFE8;
        s32 type = 1;
        void* box = GetWindow_14092AA60(panel, &type, reinterpret_cast<s64>(GetMessageBox_140939C20()), 0);
        MessageBoxData data;
        data.cb0 = nullptr;
        data.okBtn = true;
        data.title = "#L4D360UI_MsgBx_AchievementNotWrittenTitle";
        data.cb1 = nullptr;
        data.text = "#L4D360UI_MsgBx_AchievementNotWritten";
        data.cb2 = nullptr;
        data.cancelBtn = false;
        data.cb3 = nullptr;
        data.cb4 = nullptr;
        data.flag48 = false;
        data.ext50 = _mm_setzero_si128();
        SetMessageBox_1409406F0(box, &data);
        return;
    }
    if (!Compare_140466D30("OnSysStorageDevicesChanged", name))
    {
        if (!g_pPanel_14D4DCFE8->vtbl->IsActive(g_pPanel_14D4DCFE8))
            g_pEngine_14D415040->vtbl->ExecuteClientCmd(g_pEngine_14D415040, "gameui_activate");
        BaseModPanel* panel = g_pPanel_14D4DCFE8;
        s32 type = 1;
        void* box = GetWindow_14092AA60(panel, &type, reinterpret_cast<s64>(GetMessageBox_140939C20()), 0);
        MessageBoxData data;
        data.okBtn = true;
        data.cb0 = nullptr;
        data.title = "#GameUI_Console_StorageRemovedTitle";
        data.text = "#L4D360UI_MsgBx_StorageDeviceRemoved";
        data.cb2 = nullptr;
        data.cancelBtn = false;
        data.cb3 = nullptr;
        data.cb4 = nullptr;
        data.flag48 = false;
        data.ext50 = _mm_setzero_si128();
        data.cb1 = nullptr;
        SetMessageBox_1409406F0(box, &data);
        return;
    }
    if (!Compare_140466D30("OnSysInputDevicesChanged", name))
    {
        s32 active = 0;
        s32 prevSlot = g_pEngine_14D415040->vtbl->GetActiveSplitScreenPlayerSlot(g_pEngine_14D415040);
        s32 mask = GetInt_1404748F0(ev, "mask", 0);
        g_pEngine_14D415040->vtbl->SetActiveSplitScreenPlayerSlot(g_pEngine_14D415040, 0);
        if (mask & 1)
        {
            g_pEngine_14D415040->vtbl->ExecuteClientCmd(g_pEngine_14D415040, "go_away_from_keyboard");
            active = 1;
        }
        g_pEngine_14D415040->vtbl->SetActiveSplitScreenPlayerSlot(g_pEngine_14D415040, prevSlot);
        if (g_pPanel_14D4DCFE8->vtbl->IsActive(g_pPanel_14D4DCFE8) || active == 1)
        {
            if (!g_pPanel_14D4DCFE8->vtbl->IsActive(g_pPanel_14D4DCFE8))
                g_pEngine_14D415040->vtbl->ExecuteClientCmd(g_pEngine_14D415040, "gameui_activate");
            BaseModPanel* panel = g_pPanel_14D4DCFE8;
            s32 type = 1;
            void* box = GetWindow_14092AA60(panel, &type, reinterpret_cast<s64>(GetMessageBox_140939C20()), 0);
            alignas(16) MessageBoxData data;
            data.cb0 = nullptr;
            data.title = "#L4D360UI_MsgBx_ControllerUnpluggedTitle";
            data.cb1 = nullptr;
            data.text = "#L4D360UI_MsgBx_ControllerUnplugged";
            data.cb2 = nullptr;
            data.cancelBtn = false;
            data.cb3 = nullptr;
            data.cb4 = nullptr;
            data.flag48 = false;
            data.ext50 = _mm_setzero_si128();
            data.okBtn = true;
            SetMessageBox_1409406F0(box, &data);
        }
    }
    else if (!Compare_140466D30("OnMatchPlayerMgrReset", name))
    {
        const char* reason = GetString_140474AE0(ev, "reason", "");
        bool showMsg = true;
        if (!Compare_140466D30(reason, "GuestSignedIn"))
        {
            const char* state = GetString_140474AE0(ev, "settings/game/state", "lobby");
            if (!Compare_140466D30("lobby", state))
                showMsg = false;
        }
        CloseAllWindows();
        if (showMsg)
        {
            void* box = GetMsgBoxWin(g_pPanel_14D4DCFE8, 1);
            if (box)
            {
                alignas(16) MessageBoxData data;
                data.cb0 = nullptr;
                data.ext50 = _mm_setzero_si128();
                data.title = "#L4D360UI_MsgBx_SignInChangeC";
                data.cb1 = nullptr;
                data.text = "#L4D360UI_MsgBx_SignInChange";
                data.cb2 = nullptr;
                data.cancelBtn = false;
                data.cb3 = nullptr;
                data.cb4 = nullptr;
                data.flag48 = false;
                data.okBtn = true;
                if (!Compare_140466D30(reason, "GuestSignedIn"))
                {
                    data.title = "#L4D360UI_MsgBx_DisconnectedFromSession";
                    data.text = "#L4D360UI_MsgBx_SignInChange";
                }
                SetMessageBox_1409406F0(box, &data);
            }
        }
    }
    else if (!Compare_140466D30("OnEngineDisconnectReason", name))
    {
        const char* reason = GetString_140474AE0(ev, "reason", "");
        if (!GetString_140474AE0(ev, "disconnecthdlr", nullptr))
        {
            alignas(16) DisconnectPattern patterns[] = {
                { "", "#DisconnectReason_Unknown", 0 },
                { "Lost connection to LIVE", "#DisconnectReason_LostConnectionToLIVE", 0 },
                { "Player removed from host session", "#DisconnectReason_PlayerRemovedFromSession", 1 },
                { "Connection to server timed out", "#L4D360UI_MsgBx_DisconnectedFromServer", 1 },
                { "Added to banned list", "#SessionError_Kicked", 1 },
                { "Kicked and banned", "#SessionError_Kicked", 1 },
                { "You have been voted off", "#SessionError_Kicked", 1 },
                { "All players idle", "#L4D_ServerShutdownIdle", 1 },
                { "Partner disconnected", "#SessionError_NoPartner", 1 },
                { "Connection failed after ", "#SessionError_ConnectionFailedAfter", 1 },
                { "Server shutting down", "#SessionError_ServerShuttingDown", 1 },
                { "", "#DisconnectReason_Unknown", 2 },
                { nullptr, nullptr, 0 },
            };
            for (const DisconnectPattern* p = patterns; p != nullptr; ++p)
            {
                const char* pat = p->pattern;
                if (!pat)
                    break;
                bool matched = false;
                switch (p->mode)
                {
                case 0:
                    matched = Compare_140466D30(reason, pat) == 0;
                    break;
                case 1:
                    matched = StrIStr_14047C870(reason, pat) != nullptr;
                    break;
                case 2:
                    matched = StrStr_14047C440(reason, pat) != nullptr;
                    break;
                }
                if (matched)
                {
                    reason = p->locKey;
                    break;
                }
            }
            CloseAllWindows();
            void* box = GetMsgBoxWin(g_pPanel_14D4DCFE8, 1);
            BaseModPanel* panel = g_pPanel_14D4DCFE8;
            if (!g_bSkipScript_14D46CBD9 && g_ScriptFn0_14171FF68)
                ScriptCall_141055BF0(g_pScript_14D4151F0, g_ScriptFn0_14171FF68, 0, 0, nullptr, nullptr);
            if (!g_bSkipScript_14D46CBD9 && g_ScriptFn1_14171FF48)
                ScriptCall_141055BF0(g_pScript_14D4151F0, g_ScriptFn1_14171FF48, 0, 0, nullptr, nullptr);
            RefreshPanel_14092B8C0(panel);
            alignas(16) MessageBoxData data;
            data.cb0 = nullptr;
            data.ext50 = _mm_setzero_si128();
            data.title = "#L4D360UI_MsgBx_DisconnectedFromSession";
            data.cb1 = nullptr;
            data.cb2 = PointerOps::ThroughCarry<void>(nullptr);
            data.cancelBtn = false;
            data.cb3 = nullptr;
            data.cb4 = nullptr;
            data.flag48 = false;
            data.text = reason;
            data.okBtn = true;
            SetMessageBox_1409406F0(box, &data);
        }
    }
    else if (!Compare_140466D30("OnEngineEndGame", name))
    {
        g_pEngine_14D415040->vtbl->ExecuteClientCmd(g_pEngine_14D415040, "disconnect");
    }
    else if (!Compare_140466D30("OnAttractModeWaitNotification", name))
    {
        const char* state = GetString_140474AE0(ev, "state", "");
        CopyText_1411BD6D0(self->attractState, state, static_cast<size_t>(reinterpret_cast<u64>(PointerOps::ThroughCarry<u8>(reinterpret_cast<u8*>(128)))));
        self->attractState[127] = '\0';
    }
    else if (!Compare_140466D30("OnProfileDataLoaded", name))
    {
        if (!Compare_140466D30(self->attractState, "splitscreen"))
            self->attractState[0] = '\0';
    }
}
