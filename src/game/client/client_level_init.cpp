#include "tier0/pointer_bits.h"
// @decomp-ltcg
// Client DLL initialization: registers game systems, ConVar callbacks, client scheme, and user messages.
#include "tier0/platform.h"

#include <intrin.h>
#include <cstddef>
#include <climits>
namespace ClientObservers
{
// Add an observer to a registered client object.

namespace
{

struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t sz) = 0; // +0x08
    virtual void Reserved2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void Reserved4() = 0;
    virtual void Free(void* p) = 0; // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct ObserverList
{
    void** entries;
    s64 capacity;
    s64 growSize;
    int count;
    int pad;

    void AddUnique(void* observer)
    {
        if (count < 0 || count > capacity || (count && !entries))
            return;
        for (int i = 0; i < count; ++i)
            if (entries[i] == observer)
                return;
        if (count == INT_MAX)
            return;
        if (count == capacity)
        {
            if (growSize < 0 || growSize > INT_MAX)
                return;
            s64 next = growSize ? (capacity / growSize + 1) * growSize : (capacity ? 2 * capacity : 4);
            auto* allocator = Memory();
            if (!allocator)
                return;
            size_t bytes = sizeof(void*) * next;
            void* data = entries ? allocator->Realloc(entries, bytes) : allocator->Alloc(bytes);
            if (!data)
                return;
            entries = static_cast<void**>(data);
            capacity = next;
        }
        if (entries && count < capacity)
            entries[count++] = observer;
    }
};

struct Registration
{
    byte reserved[0x10];
    ObserverList observers;
};

struct Node
{
    int left, right;
    byte reserved[8];
    void* key;
    Registration* registration;
};

struct ObserverTree
{
    bool (*less)(void* const*, void* const*);
    Node* nodes;
    s64 capacity;
    s64 growSize;
    int root;
};
static_assert(offsetof(ObserverTree, root) == 0x20, "Observer root index");
static_assert(sizeof(Node) == 0x20, "Observer tree node");
extern "C" ObserverTree g_Observers_142323380;
} // namespace

static DECOMP_NOINLINE void AddClientObserver_1408ACA20(void*, const char* name, void (*callback)())
{
    if (!name)
        return;
    void* key = const_cast<char*>(name);
    auto& tree = g_Observers_142323380;
    for (int index = tree.root; index != -1;)
    {
        Node& node = tree.nodes[index];
        if (tree.less(&key, &node.key))
            index = node.left;
        else if (tree.less(&node.key, &key))
            index = node.right;
        else
        {
            if (node.registration)
                node.registration->observers.AddUnique(reinterpret_cast<void*>(callback));
            return;
        }
    }
}
} // namespace ClientObservers

namespace CHLClientInit
{
struct Callback
{
    void* fn;
    void* data;
};

struct CallbackList
{
    Callback* m_pMemory;
    ptrdiff_t m_nAllocationCount;
    ptrdiff_t m_nGrowSize;
    int m_Size;
    int m_Pad;
};

struct ConVar
{
    u8 pad00[0x6C];
    int m_nValue;
    u8 pad70[0x10];
    CallbackList m_Callbacks;
};

struct GameSystemVTable;
struct GameSystem
{
    GameSystemVTable* vtable;
    GameSystem* m_pNext;
};

struct GameSystemVTable
{
    void* slot0;
    bool (*Init)(GameSystem*);
};

struct GameSystemList
{
    GameSystem** m_pMemory;
    ptrdiff_t m_nAllocationCount;
    ptrdiff_t m_nGrowSize;
    int m_Size;
    int m_Pad;
};

struct VGuiSchemeVTable
{
    u8 pad00[0x70];
    void (*LoadSchemeFromFileEx)(void*, void*, const char*, const char*);
};

struct VGuiScheme
{
    VGuiSchemeVTable* vtable;
};

struct PanelVTable
{
    void* (*GetVPanel)(void*);
};

struct Panel
{
    PanelVTable* vtable;
};

struct InputSystemVTable
{
    void* slot0;
    void (*Slot1)(void*);
    void (*Slot2)(void*);
    void* slot3;
    void* slot4;
    void (*Slot5)(void*);
    void (*Slot6)(void*, void*);
};

struct InputSystem
{
    InputSystemVTable* vtable;
};

struct EngineListNodeVTable;
struct EngineListNode
{
    EngineListNodeVTable* vtable;
    u8 pad08[0x10];
    EngineListNode* m_pNext;
};

struct EngineListNodeVTable
{
    u8 pad00[0x60];
    void (*Init)(EngineListNode*);
};

struct HudVTable
{
    void (*Init)(void*);
    void (*Init2)(void*);
};

struct Hud
{
    HudVTable* vtable;
};

struct EngineModeVTable
{
    void* slot0;
    void* (*GetItem)(void*, int);
};

struct EngineMode
{
    EngineModeVTable* vtable;
};

struct HandleProviderVTable
{
    void* (*Get)(void*);
};

struct HandleProvider
{
    HandleProviderVTable* vtable;
};

struct BindingTargetVTable
{
    void (*Set)(void*, void*);
};

struct BindingBoolTargetVTable
{
    void (*Set)(void*, u8);
};

struct BindingTarget
{
    BindingTargetVTable* vtable;
};
struct BindingBoolTarget
{
    BindingBoolTargetVTable* vtable;
};

extern "C"
{
    extern void InitClientInterfaces_14074C850();
    extern bool VGui_InitInterfacesList_14049DB10(const char*);
    extern void AddGameSystem_14083B150(GameSystem*);
    extern void ClientActivities_RegisterAll_1407BA2E0();
    extern void ClientAnimationEvents_RegisterAll_140803D20();
    extern void Phys_SyncCvarFlag_P5_1405B9520();
    extern int AppendCallback_1403455A0(CallbackList*, const Callback*);
    extern void InitHudElements_1406F0F00(void*);
    extern void InitLinkTables_14084C270();
    extern void AddPendingObservers_1406DE580();
    extern void InitVoiceObservers_14090C1D0();
    extern void LoadSurfaceManifest_140BD6430();
    extern void InitializeReplayController_1406E5520();
    extern void LoadHintDisplay_14099E100();

    extern void Callback_140A5C8B0();
    extern void Callback_140A5D9F0();
    extern void Callback_140A4A410();
    extern void Callback_1406F4730();
    extern void BroadcastBuf6F4_1406F4A20();
    extern void SkipByteAndReadString_1405B9540();
    extern void Client_ForwardPredictedEvent_1405B9640();
    extern void Callback_14096EF90();

    extern u8 g_SysA_1635A6540[];
    extern u8 g_SysB_1641EE770[];
    extern u8 g_SysC_141F03730[];
    extern void* g_PtrA_14D410948;
    extern void* g_PtrB_14D410940;
    extern void* g_PtrC_14D410950;

    extern GameSystem g_GameSys0_1647CCF40;
    extern GameSystem g_GameSys1_1418704D8;
    extern GameSystem g_GameSys2_16434FF20;
    extern GameSystem g_GameSys3_141809888;
    extern GameSystem g_GameSys4_164323250;
    extern GameSystem g_GameSys5_141F11FD0;
    extern GameSystem g_GameSys6_1422C1330;
    extern GameSystem g_GameSys7_1422D00E0;

    extern int g_Flag_14D4D9650;
    extern int g_Flag_14D4D966C;
    extern ConVar* g_Cvar_141F335F8;
    extern InputSystem g_InputSys_141F29880;
    extern InputSystem* g_pInputSys_167F508D8;
    extern u8 g_CvarBool_14171BC8C;
    extern Panel* g_Panel_1693BCEB0;
    extern VGuiScheme* g_Scheme_14D40B3A8;
    extern u8 g_SubObj_1422CAE10[];

    extern GameSystem* g_HeadA_14D4D9658;
    extern GameSystem* g_HeadB_14D475640;
    extern GameSystemList g_GameSystems_142319240;
    extern u8 g_GameSysReady_14D475394;

    extern Hud g_Hud_16453B180;
    extern Hud* g_pHud_14D4138F0;
    extern BindingBoolTarget g_TargetA_1422E3280;
    extern BindingTarget g_TargetB_1422DAFE0;
    extern EngineListNode* g_NodeList_14D413908;
    extern Hud g_Hud2_1422D0710;
    extern EngineMode* g_EngineMode_14D4EC358;
    extern HandleProvider* g_Provider_1693BCEA8;
    extern BindingTarget g_TargetC_1422E39C0;
    extern BindingTarget g_TargetD_1422DCDF0;
    extern BindingTarget g_TargetE_1422D9F70;
    extern BindingTarget g_TargetF_1422DA0E0;
    extern BindingTarget g_TargetG_1422D8940;

    extern u8 g_PtrSrc_141F0E6D0[];
    extern void* g_PtrDst_14D4D96E8;
    extern u8 g_PtrSrc2_1641FEB20[];
    extern void* g_PtrDst2_14171F278;
    extern u8 g_PtrSrc3_141738C08[];
    extern void* g_PtrDst3_14171F270;

    extern int g_MsgFlagA_142346BF4;
    extern u8 g_MsgFlagB_142346C3C;
    extern u8 g_MsgFlagC_142346AC0;
    extern int g_MsgFlagD_14D4E6D1C;
    extern int g_MsgFlagE_14D4E6D28;
    extern int g_InitDoneA_14D4DCFFC;
    extern int g_InitDoneB_14D4DD008;
}

using ClientObservers::AddClientObserver_1408ACA20;
static FORCEINLINE int FindCallback(const CallbackList& callbacks, void* notify, int count)
{
    int index = 0;
    if (count > 0)
    {
        const ptrdiff_t bound = count;
        Callback* current = callbacks.m_pMemory;
        ptrdiff_t offset = 0;
        do
        {
            if (current->fn == notify && current->data == nullptr)
            {
                return static_cast<int>(index);
            }
            ++index;
            ++offset;
            ++current;
        } while (offset < bound);
    }
    return -1;
}

static FORCEINLINE void RegisterGameSystemList(GameSystem* node)
{
    for (; node; node = node->m_pNext)
    {
        int found = -1;
        for (int i = 0; i < g_GameSystems_142319240.m_Size; ++i)
        {
            if (g_GameSystems_142319240.m_pMemory[i] == node)
            {
                found = i;
                break;
            }
        }
        if (found == -1)
            AddGameSystem_14083B150(node);
    }
}

static FORCEINLINE void InstallCallback()
{
    static_assert(offsetof(ConVar, m_Callbacks) == 0x80, "Callback vector offset");
    Callback cb;
    cb.fn = reinterpret_cast<void*>(&Phys_SyncCvarFlag_P5_1405B9520);
    ConVar* cv = g_Cvar_141F335F8;
    auto* callbacks = &cv->m_Callbacks;
    int count = callbacks->m_Size;
    cb.data = nullptr;
    if (FindCallback(*callbacks, cb.fn, count) == -1)
    {
        AppendCallback_1403455A0(callbacks, &cb);
        g_CvarBool_14171BC8C = (g_Cvar_141F335F8->m_nValue != 0);
    }
}
// @decomp va=0x1405b9650 symbol=CHLClientInit_1405B9650 status=cleaned name=CHLClient::Init
// subsys=client_entities
extern "C" __declspec(dllexport) DECOMP_NOINLINE bool CHLClientInit_1405B9650()
{
    InitClientInterfaces_14074C850();
    if (VGui_InitInterfacesList_14049DB10("ClientDLL"))
    {
        g_PtrA_14D410948 = g_SysA_1635A6540;
        g_PtrB_14D410940 = g_SysB_1641EE770;
        g_PtrC_14D410950 = g_SysC_141F03730;
    }

    AddGameSystem_14083B150(&g_GameSys0_1647CCF40);
    AddGameSystem_14083B150(&g_GameSys1_1418704D8);
    AddGameSystem_14083B150(&g_GameSys2_16434FF20);
    AddGameSystem_14083B150(&g_GameSys3_141809888);
    AddGameSystem_14083B150(&g_GameSys4_164323250);
    AddGameSystem_14083B150(&g_GameSys5_141F11FD0);
    AddGameSystem_14083B150(&g_GameSys6_1422C1330);
    AddGameSystem_14083B150(&g_GameSys7_1422D00E0);

    g_Flag_14D4D9650 = 0;
    ClientActivities_RegisterAll_1407BA2E0();
    g_Flag_14D4D966C = 0;
    ClientAnimationEvents_RegisterAll_140803D20();

    g_pInputSys_167F508D8 = &g_InputSys_141F29880;
    InstallCallback();
    Panel* panel = g_Panel_1693BCEB0;
    VGuiScheme* scheme = g_Scheme_14D40B3A8;
    void* rootPanel = !panel ? nullptr : panel->vtable->GetVPanel(panel);
    scheme->vtable->LoadSchemeFromFileEx(scheme, rootPanel, "resource/ClientScheme.res", "ClientScheme");

    for (int i = 0; i < 1; ++i)
    {
        g_pInputSys_167F508D8->vtable->Slot1(g_pInputSys_167F508D8);
        if (i == 0)
            g_InputSys_141F29880.vtable->Slot1(&g_InputSys_141F29880);
    }

    InitHudElements_1406F0F00(g_SubObj_1422CAE10);

    for (int i = 0; i < 1; ++i)
    {
        g_pInputSys_167F508D8->vtable->Slot2(g_pInputSys_167F508D8);
        if (i == 0)
            g_InputSys_141F29880.vtable->Slot2(&g_InputSys_141F29880);
    }

    InitLinkTables_14084C270();

    RegisterGameSystemList(g_HeadA_14D4D9658);
    g_HeadA_14D4D9658 = nullptr;
    RegisterGameSystemList(g_HeadB_14D475640);
    g_HeadA_14D4D9658 = nullptr;
    g_GameSysReady_14D475394 = 1;

    for (int i = 0; i < g_GameSystems_142319240.m_Size; ++i)
    {
        GameSystem* sys = PointerOps::ThroughSimd(g_GameSystems_142319240.m_pMemory)[i];
        if (!sys->vtable->Init(sys))
            return false;
    }

    for (int i = 0; i < 1; ++i)
    {
        g_pInputSys_167F508D8->vtable->Slot5(g_pInputSys_167F508D8);
        if (i == 0)
        {
            void* vp = !g_Panel_1693BCEB0 ? nullptr : g_Panel_1693BCEB0->vtable->GetVPanel(g_Panel_1693BCEB0);
            g_InputSys_141F29880.vtable->Slot6(&g_InputSys_141F29880, vp);
        }
    }

    g_pHud_14D4138F0 = &g_Hud_16453B180;
    g_Hud_16453B180.vtable->Init(&g_Hud_16453B180);

    g_TargetA_1422E3280.vtable->Set(&g_TargetA_1422E3280, 1);
    g_TargetB_1422DAFE0.vtable->Set(&g_TargetB_1422DAFE0, nullptr);

    for (EngineListNode* n = g_NodeList_14D413908; n; n = n->m_pNext)
        n->vtable->Init(n);

    g_Hud2_1422D0710.vtable->Init2(&g_Hud2_1422D0710);

    void* item6 = g_EngineMode_14D4EC358->vtable->GetItem(g_EngineMode_14D4EC358, 6);
    void* item3 = g_EngineMode_14D4EC358->vtable->GetItem(g_EngineMode_14D4EC358, 3);
    void* prov = g_Provider_1693BCEA8->vtable->Get(g_Provider_1693BCEA8);
    g_TargetC_1422E39C0.vtable->Set(&g_TargetC_1422E39C0, prov);
    g_TargetD_1422DCDF0.vtable->Set(&g_TargetD_1422DCDF0, item6);
    g_TargetE_1422D9F70.vtable->Set(&g_TargetE_1422D9F70, item6);
    g_TargetF_1422DA0E0.vtable->Set(&g_TargetF_1422DA0E0, item3);
    g_TargetG_1422D8940.vtable->Set(&g_TargetG_1422D8940, item6);

    AddPendingObservers_1406DE580();
    InitVoiceObservers_14090C1D0();
    g_PtrDst_14D4D96E8 = g_PtrSrc_141F0E6D0;
    g_PtrDst2_14171F278 = g_PtrSrc2_1641FEB20;
    g_PtrDst3_14171F270 = g_PtrSrc3_141738C08;
    LoadSurfaceManifest_140BD6430();
    InitializeReplayController_1406E5520();

    g_MsgFlagA_142346BF4 = 0;
    g_MsgFlagB_142346C3C = 0;
    g_MsgFlagC_142346AC0 = 1;
    AddClientObserver_1408ACA20(nullptr, "RemoteBulletFired", &Callback_140A5C8B0);
    AddClientObserver_1408ACA20(nullptr, "RemoteWeaponReload", &Callback_140A5D9F0);
    AddClientObserver_1408ACA20(nullptr, "WeapProjFireCB", &Callback_140A4A410);
    g_MsgFlagD_14D4E6D1C = 0;
    g_MsgFlagE_14D4E6D28 = 0;
    LoadHintDisplay_14099E100();
    AddClientObserver_1408ACA20(nullptr, "SayText", &Callback_1406F4730);
    AddClientObserver_1408ACA20(nullptr, "AnnounceText", &BroadcastBuf6F4_1406F4A20);
    AddClientObserver_1408ACA20(nullptr, "TextMsg", &SkipByteAndReadString_1405B9540);
    AddClientObserver_1408ACA20(nullptr, "PredSVEvent", &Client_ForwardPredictedEvent_1405B9640);
    AddClientObserver_1408ACA20(nullptr, "PlayerNotifyDidDamage", &Callback_14096EF90);

    g_InitDoneA_14D4DCFFC = 0x13d;
    g_InitDoneB_14D4DD008 = 0x13d;
    return true;
}

} // namespace CHLClientInit
