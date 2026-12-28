#include "tier0/platform.h"

#include <malloc.h>

// ============================================================================
// Source Engine Network, SplitScreen, Registry, & Engine API Subsystems
// ============================================================================

extern "C" int Q_snprintf(char* pDest, size_t maxLen, const char* pFormat, ...);
extern "C" int Datacenters_Compare(int a, int b);
extern "C" void Host_Error(const char* fmt, ...);
extern "C" int CServer_FindModel(void* server, const char* name);
extern "C" uint64 UiFontHash_Aligned(const char* str);
extern "C" uint64 UiFontHash_Unaligned(const char* str);
extern "C" void CCommandBuffer_AddText(void* buf, const char* text, int delay, int tick);
extern "C" const char* UI_FormatIcon(void* buf, const char* fmt, int a, int b, int c);
extern "C" void Cbuf_AddExecutionMarker(int slot, int marker);
extern "C" void COM_ExplainDisconnection(int bPrint, const char* fmt, ...);
extern "C" void Host_Disconnect(bool bShowMainMenu);
extern "C" int Q_stricmp(const char* s1, const char* s2);
extern "C" void Host_Shutdown();
extern "C" void operator_delete_sized(void* ptr, size_t size);
extern "C" const uint8* GetCPUInformation();
extern "C" void Error(const char* fmt, ...);
extern "C" void BuildGammaTable(float gamma, float texGamma);
extern "C" void RandomSeed(int seed);
extern "C" void CHLClient_OnLevelShutdownCallback();
extern "C" void RegisterClientInitHook(int slot, void* param);

extern "C" __declspec(dllimport) int32 RegSetValueExA(void* hKey, const char* lpValueName, uint32 reserved, uint32 dwType, const void* lpData, uint32 cbData);
extern "C" __declspec(dllimport) int32 RegCreateKeyExA(void* hKey, const char* lpSubKey, uint32 reserved, char* lpClass, uint32 dwOptions, uint32 samDesired, void* lpSecAttr, void** phkResult, uint32* lpdwDisp);
extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) void Sleep(uint32 ms);
extern "C" __declspec(dllimport) void* GetDC(void* hwnd);
extern "C" __declspec(dllimport) int GetDeviceCaps(void* hdc, int index);
extern "C" __declspec(dllimport) int ReleaseDC(void* hwnd, void* hdc);

// ============================================================================
// Interfaces & Structures
// ============================================================================

struct VTableHolder
{
    void* vtable;
};

class IClientSystem
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0;
    virtual bool IsKeyDown(const char* name, bool& isDown) = 0;
};

class IEngineState
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual int GetState() = 0;
};

struct GlobalEngineState
{
    IEngineState* AsInterface() { return reinterpret_cast<IEngineState*>(this); }
    void* vtable;
};

class ICommandLine
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual int FindParm(const char* psz) = 0; // +0x58
};

struct GlobalCommandLine
{
    ICommandLine* AsInterface() { return reinterpret_cast<ICommandLine*>(this); }
    void* vtable;
};

class IHostState
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void OnClientDisconnectA() = 0; // +0x118
    virtual void OnClientDisconnectB() = 0; // +0x120
};

struct GlobalHostState
{
    IHostState* AsInterface() { return reinterpret_cast<IHostState*>(this); }
    void* vtable;
};

// SplitScreen structures
struct SplitScreenSlot
{
    bool  m_bActive;          // +0x00
    uint8 m_pad01[0x67];
    void* m_pNetChan;         // +0x68
    uint8 m_pad70[0x30];
    int32 m_nDisconnectState; // +0xA0
    uint8 m_padA4[0xD0];
    int32 m_nEntityIndex;     // +0x174
    uint8 m_pad178[0x348B0];
};
static_assert(sizeof(SplitScreenSlot) == 0x34A28, "SplitScreenSlot size");

struct CSplitScreen
{
    void*           vtable;         // +0x00
    SplitScreenSlot m_Slots[1];     // +0x08
    int32           m_nNumPlayers;  // +0x34A30
    uint8           m_pad34A34[4];
    bool            m_bInitialized; // +0x34A38
};

struct SplitScreenResolvable
{
    uint16 m_nSlot;
    uint16 m_nFlags;
};

extern "C" SplitScreenResolvable* CSplitScreen_GetResolvableSlot(CSplitScreen* self);

// Registry
class CRegistry
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual int ReadInt(const char* key, int defaultValue) = 0;                 // +0x20
    virtual void v5() = 0;
    virtual void WriteInt(const char* key, int value) = 0;                      // +0x30
    virtual void v7() = 0;
    virtual const char* ReadString(const char* key, const char* defVal) = 0;    // +0x40
    virtual void v9() = 0;
    virtual void WriteString(const char* key, const char* value) = 0;           // +0x50
    virtual bool DirectInit(const char* subKey) = 0;                            // +0x58

    bool  m_bValid;   // +0x08
    void* m_hKey;     // +0x10
};

#define VFUNC_PAD_8(p) \
    virtual void p##_0() = 0; virtual void p##_1() = 0; virtual void p##_2() = 0; virtual void p##_3() = 0; \
    virtual void p##_4() = 0; virtual void p##_5() = 0; virtual void p##_6() = 0; virtual void p##_7() = 0;
#define VFUNC_PAD_64(p) \
    VFUNC_PAD_8(p##a) VFUNC_PAD_8(p##b) VFUNC_PAD_8(p##c) VFUNC_PAD_8(p##d) \
    VFUNC_PAD_8(p##e) VFUNC_PAD_8(p##f) VFUNC_PAD_8(p##g) VFUNC_PAD_8(p##h)

class IClientPostInitTarget
{
public:
    VFUNC_PAD_64(p0) // 0..63
    VFUNC_PAD_64(p1) // 64..127
    VFUNC_PAD_64(p2) // 128..191
    VFUNC_PAD_64(p3) // 192..255
    virtual void p256() = 0;
    virtual void p257() = 0;
    virtual void p258() = 0;
    virtual void p259() = 0;
    virtual void p260() = 0;
    virtual void RegisterCallback(void* arg) = 0; // slot 261 (+0x828)
};

struct GlobalClientPostInitTarget
{
    IClientPostInitTarget* AsInterface() { return reinterpret_cast<IClientPostInitTarget*>(this); }
    void* vtable;
};

// ============================================================================
// External Globals
// ============================================================================

extern "C" void* g_pClientClassesHead;
extern "C" void* g_pDisconnectPtr0;
extern "C" void* g_pDisconnectPtr1;
extern "C" void* g_pDisconnectPtr2;
extern "C" IClientSystem* g_pClientSystem;
extern "C" int32 g_nMaxSplitScreenPlayers;
extern "C" GlobalEngineState g_EngineState;
extern "C" uint8 g_CbufCritSec[64];
extern "C" uint8 g_CbufCommandQueue[64];
extern "C" uint8 g_CbufMainQueue[64];
extern "C" uint8 g_ServerModelTable[64];
extern "C" bool g_bSoundMutedA;
extern "C" bool g_bSoundMutedB;
extern "C" bool g_bSoundMutedCombined;
extern "C" uint64 g_nSoundUpdateCounter;
extern "C" int32 g_nDesktopWidth;
extern "C" int32 g_nDesktopHeight;
extern "C" bool g_bRestrictClientCmd;
extern "C" bool g_bDisconnectFlagA;
extern "C" bool g_bDisconnectFlagB;
extern "C" bool g_bDisconnectClearFlag;
extern "C" GlobalHostState g_HostState;
extern "C" GlobalCommandLine g_CommandLine;
extern "C" bool g_bCommandLineInit;
extern "C" void* g_IRegistry_vftable;

// CHLClient::PostInit globals
extern "C" void* g_pPostInitCheck;
extern "C" uint8 g_IfaceSrc0[16];
extern "C" GlobalClientPostInitTarget g_IfaceSrc1;
extern "C" uint8 g_IfaceSrc2[16];
extern "C" uint8 g_IfaceSrc3[16];
extern "C" uint8 g_IfaceSrc4[16];
extern "C" uint8 g_IfaceSrc5[16];
extern "C" uint8 g_IfaceSrc6[16];
extern "C" uint8 g_IfaceSrc7[16];
extern "C" uint8 g_IfaceSrc8[16];
extern "C" uint8 g_IfaceSrc9[16];
extern "C" uint8 g_IfaceSrc10[16];
extern "C" uint8 g_IfaceSrc11[16];
extern "C" uint8 g_IfaceSrc12[16];
extern "C" uint8 g_IfaceSrc13[16];
extern "C" uint8 g_IfaceSrc14[16];
extern "C" uint8 g_PostInitArg[16];

extern "C" void* g_pClientIface0;
extern "C" void* g_pClientIface1;
extern "C" void* g_pClientIface2;
extern "C" void* g_pClientIface3;
extern "C" void* g_pClientIface4;
extern "C" void* g_pClientIface5;
extern "C" void* g_pClientIface6;
extern "C" void* g_pClientIface7;
extern "C" void* g_pClientIface8;
extern "C" void* g_pClientIface9;
extern "C" void* g_pClientIface10;
extern "C" void* g_pClientIface11;
extern "C" void* g_pClientIface12;
extern "C" void* g_pClientIface13;
extern "C" void* g_pClientIface14;

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x1402d0880 symbol=CInput_ExecuteAbilityBinding status=cleaned name=CInput::ExecuteAbilityBinding subsys=network
extern "C" DECOMP_NOINLINE int CInput_ExecuteAbilityBinding()
{
    return 0x20;
}

// @decomp va=0x1402d0bc0 symbol=CInput_GetAbilityBindingMaxLen status=cleaned name=CInput::GetAbilityBindingMaxLen subsys=network
extern "C" DECOMP_NOINLINE int CInput_GetAbilityBindingMaxLen()
{
    return 0x18;
}

// @decomp va=0x1402c32f0 symbol=CSplitScreen_GetNumSplitScreenPlayers status=cleaned name=CSplitScreen::GetNumSplitScreenPlayers subsys=network
extern "C" DECOMP_NOINLINE int CSplitScreen_GetNumSplitScreenPlayers(const CSplitScreen* self)
{
    return self->m_nNumPlayers;
}

// @decomp va=0x1405bac90 symbol=CHLClient_GetAllClasses status=cleaned name=CHLClient__GetAllClasses subsys=network
extern "C" DECOMP_NOINLINE void* CHLClient_GetAllClasses()
{
    return g_pClientClassesHead;
}

// @decomp va=0x1402c32d0 symbol=CSplitScreen_AddBaseUser status=cleaned name=CSplitScreen::AddBaseUser subsys=network
extern "C" DECOMP_NOINLINE bool CSplitScreen_AddBaseUser(CSplitScreen* self, int slot)
{
    self->m_Slots[slot].m_bActive = true;
    return true;
}

// @decomp va=0x140342d80 symbol=CEngineAPI_Disconnect status=cleaned name=CEngineAPI::Disconnect subsys=network
extern "C" DECOMP_NOINLINE void CEngineAPI_Disconnect()
{
    g_pDisconnectPtr0 = NULL;
    g_pDisconnectPtr1 = NULL;
    g_pDisconnectPtr2 = NULL;
}

// @decomp va=0x1403453c0 symbol=CGameUIFuncs_IsKeyDown status=cleaned name=CGameUIFuncs::IsKeyDown subsys=network
extern "C" DECOMP_NOINLINE bool CGameUIFuncs_IsKeyDown(void* self, const char* keyName, bool& isDown)
{
    IClientSystem* sys = g_pClientSystem;
    isDown = false;
    if (!sys)
        return false;
    return sys->IsKeyDown(keyName, isDown);
}

// @decomp va=0x140247c20 symbol=Datacenters_SelectBestDatacenter_QSort status=cleaned name=Datacenters_SelectBestDatacenter_QSort subsys=network
extern "C" DECOMP_NOINLINE int Datacenters_SelectBestDatacenter_QSort(const int* a, const int* b)
{
    int va = *a;
    return Datacenters_Compare(va, *b) != va;
}

// @decomp va=0x140343220 symbol=CEngineAPI_IsRunningSimulation status=cleaned name=CEngineAPI::IsRunningSimulation subsys=network
extern "C" DECOMP_NOINLINE bool CEngineAPI_IsRunningSimulation()
{
    return g_EngineState.AsInterface()->GetState() == 1;
}

// @decomp va=0x1402c33c0 symbol=CSplitScreen_IsDisconnecting status=cleaned name=CSplitScreen::IsDisconnecting subsys=network
extern "C" DECOMP_NOINLINE bool CSplitScreen_IsDisconnecting(const CSplitScreen* self, int slot)
{
    if (slot < 0 || slot >= g_nMaxSplitScreenPlayers)
        return false;
    return self->m_Slots[slot].m_nDisconnectState == 0;
}

// @decomp va=0x1402c3330 symbol=CSplitScreen_GetSplitScreenPlayerNetChan status=cleaned name=CSplitScreen::GetSplitScreenPlayerNetChan subsys=network
extern "C" DECOMP_NOINLINE void* CSplitScreen_GetSplitScreenPlayerNetChan(const CSplitScreen* self, int slot)
{
    if (slot < 0 || slot >= g_nMaxSplitScreenPlayers)
        return NULL;
    if (!self->m_Slots[slot].m_bActive)
        return NULL;
    return self->m_Slots[slot].m_pNetChan;
}

// @decomp va=0x1402c33f0 symbol=CSplitScreen_SetDisconnecting status=cleaned name=CSplitScreen::SetDisconnecting subsys=network
extern "C" DECOMP_NOINLINE void CSplitScreen_SetDisconnecting(CSplitScreen* self, int slot, bool state)
{
    if (slot < 0 || slot >= g_nMaxSplitScreenPlayers)
        return;
    self->m_Slots[slot].m_nDisconnectState = state ? 0 : 8;
}

// @decomp va=0x140336200 symbol=IRegistry_VectorDeletingDtor status=cleaned name=IRegistry::`vector_deleting_destructor' subsys=network
extern "C" DECOMP_NOINLINE void* IRegistry_VectorDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_IRegistry_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x08);
    return self;
}

// @decomp va=0x140336530 symbol=CRegistry_ScalarDeletingDtor status=cleaned name=CRegistry::`scalar_deleting_destructor' subsys=network
extern "C" DECOMP_NOINLINE void* CRegistry_ScalarDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_IRegistry_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x18);
    return self;
}

// @decomp va=0x1402c3300 symbol=CSplitScreen_GetSplitScreenPlayerEntity status=cleaned name=CSplitScreen::GetSplitScreenPlayerEntity subsys=network
extern "C" DECOMP_NOINLINE int CSplitScreen_GetSplitScreenPlayerEntity(const CSplitScreen* self, int slot)
{
    if (slot < 0 || slot >= g_nMaxSplitScreenPlayers)
        return -1;
    if (!self->m_Slots[slot].m_bActive)
        return -1;
    return self->m_Slots[slot].m_nEntityIndex + 1;
}

// @decomp va=0x1402f3430 symbol=UiFontNameHash status=cleaned name=UiFontNameHash subsys=network
extern "C" DECOMP_NOINLINE uint16 UiFontNameHash(const char* name)
{
    typedef uint64 (*HashFn)(const char*);
    HashFn fn = (((uintptr_t)name & 3) != 0) ? UiFontHash_Unaligned : UiFontHash_Aligned;
    uint64 h = fn(name);
    return (uint16)((h ^ (h >> 11)) & 0x1F);
}

// @decomp va=0x1403365c0 symbol=CRegistry_WriteInt status=cleaned name=CRegistry::WriteInt subsys=network
extern "C" DECOMP_NOINLINE void CRegistry_WriteInt(CRegistry* self, const char* key, int value)
{
    if (!self->m_bValid)
        return;
    RegSetValueExA(self->m_hKey, key, 0, 4, &value, 4);
}

// @decomp va=0x140336740 symbol=CRegistry_Init status=cleaned name=CRegistry::Init subsys=network
extern "C" DECOMP_NOINLINE bool CRegistry_Init(CRegistry* self, const char* platformName)
{
    char subKey[512];
    Q_snprintf(subKey, sizeof(subKey), "%s\\Settings", platformName);
    return self->DirectInit(subKey);
}

// @decomp va=0x1402c3290 symbol=CSplitScreen_Init status=cleaned name=CSplitScreen::Init subsys=network
extern "C" DECOMP_NOINLINE bool CSplitScreen_Init(CSplitScreen* self)
{
    self->m_bInitialized = true;
    SplitScreenResolvable* info = CSplitScreen_GetResolvableSlot(self);
    info->m_nSlot = 0;
    info->m_nFlags &= 0xFFFE;
    info->m_nFlags |= 2;
    self->m_nNumPlayers = 1;
    self->m_Slots[0].m_bActive = true;
    return true;
}

// @decomp va=0x140336670 symbol=CRegistry_WriteString status=cleaned name=CRegistry::WriteString subsys=network
extern "C" DECOMP_NOINLINE void CRegistry_WriteString(CRegistry* self, const char* key, const char* value)
{
    if (!self->m_bValid)
        return;
    intptr_t len = -1;
    do
    {
        ++len;
    } while (value[len] != '\0');
    RegSetValueExA(self->m_hKey, key, 0, 1, value, (uint32)len + 1);
}

// @decomp va=0x1403431d0 symbol=CEngineAPI_PostConsoleCommand status=cleaned name=CEngineAPI::PostConsoleCommand subsys=network
extern "C" DECOMP_NOINLINE void CEngineAPI_PostConsoleCommand(void* self, const char* cmd)
{
    EnterCriticalSection(g_CbufCritSec);
    CCommandBuffer_AddText(g_CbufCommandQueue, cmd, 0, -1);
    LeaveCriticalSection(g_CbufCritSec);
}

// @decomp va=0x140313dd0 symbol=CVEngineServer_PrecacheModel status=cleaned name=CVEngineServer::PrecacheModel subsys=network
extern "C" DECOMP_NOINLINE int CVEngineServer_PrecacheModel(void* self, const char* name)
{
    if (name[0] <= ' ')
    {
        Host_Error("Bad string: %s", name);
    }
    int idx = CServer_FindModel(g_ServerModelTable, name);
    if (idx < 0)
    {
        Host_Error("CVEngineServer::PrecacheModel: '%s' overflow, too many models", name);
        return 0;
    }
    return idx;
}

// @decomp va=0x1402fc000 symbol=UI_ImageToIconString status=cleaned name=UI_ImageToIconString subsys=network
extern "C" DECOMP_NOINLINE const char* UI_ImageToIconString(void* buf, int imageIdx)
{
    if (imageIdx == -1)
        return "";
    return UI_FormatIcon(buf, "%c%c%c",
        (imageIdx | 0xB0000) >> 12,
        ((imageIdx & 0xFC0) | 0x2000) >> 6,
        (imageIdx & 0x3F) | 0x80);
}

// @decomp va=0x140343240 symbol=CEngineAPI_SetMap status=cleaned name=CEngineAPI::SetMap subsys=network
extern "C" DECOMP_NOINLINE void CEngineAPI_SetMap(void* self, const char* mapName)
{
    char cmd[260];
    Q_snprintf(cmd, sizeof(cmd), "map %s", mapName);
    EnterCriticalSection(g_CbufCritSec);
    CCommandBuffer_AddText(g_CbufMainQueue, cmd, 0, -1);
    LeaveCriticalSection(g_CbufCritSec);
}

// @decomp va=0x1405c27b0 symbol=CHLClient_SetSoundState status=cleaned name=CHLClient__SetSoundState subsys=network
extern "C" DECOMP_NOINLINE void CHLClient_SetSoundState(void* self, bool muted)
{
    bool prev = g_bSoundMutedCombined;
    g_bSoundMutedA = muted;
    bool now = muted || g_bSoundMutedB;
    g_bSoundMutedCombined = now;
    if (now != prev)
    {
        uint64 target = g_nSoundUpdateCounter + 4;
        while (g_nSoundUpdateCounter < target)
        {
            Sleep(1);
        }
    }
}

// @decomp va=0x1403366b0 symbol=CRegistry_DirectInit status=cleaned name=CRegistry::DirectInit subsys=network
extern "C" DECOMP_NOINLINE bool CRegistry_DirectInit(CRegistry* self, const char* subKey)
{
    char fullKey[1024];
    uint32 disposition;
    Q_snprintf(fullKey, sizeof(fullKey), "Software\\Valve\\%s", subKey);
    int32 err = RegCreateKeyExA((void*)(intptr_t)0xFFFFFFFF80000001LL, fullKey, 0, NULL, 0, 0xF003F, NULL, &self->m_hKey, &disposition);
    if (err != 0)
    {
        self->m_bValid = false;
        return false;
    }
    self->m_bValid = true;
    return true;
}

// @decomp va=0x140345450 symbol=CGameUIFuncs_GetDesktopResolution status=cleaned name=CGameUIFuncs::GetDesktopResolution subsys=network
extern "C" DECOMP_NOINLINE void CGameUIFuncs_GetDesktopResolution(void* self, int& wide, int& tall)
{
    if (!g_nDesktopWidth)
    {
        void* hdc = GetDC(NULL);
        wide = GetDeviceCaps(hdc, 8);
        tall = GetDeviceCaps(hdc, 10);
        GetDeviceCaps(hdc, 116);
        ReleaseDC(NULL, hdc);
    }
    else
    {
        wide = g_nDesktopWidth;
        tall = g_nDesktopHeight;
    }
}

// @decomp va=0x140201f40 symbol=CEngineClient_ClientCmd status=cleaned name=CEngineClient__ClientCmd subsys=network
extern "C" DECOMP_NOINLINE void CEngineClient_ClientCmd(void* self, const char* cmd)
{
    if (g_bRestrictClientCmd)
        Cbuf_AddExecutionMarker(0, 'c');

    EnterCriticalSection(g_CbufCritSec);
    CCommandBuffer_AddText(g_CbufMainQueue, cmd, 0, -1);
    LeaveCriticalSection(g_CbufCritSec);

    EnterCriticalSection(g_CbufCritSec);
    CCommandBuffer_AddText(g_CbufMainQueue, "\n", 0, -1);
    LeaveCriticalSection(g_CbufCritSec);

    if (g_bRestrictClientCmd)
        Cbuf_AddExecutionMarker(0, 'd');
}

// @decomp va=0x140336230 symbol=CRegistry_ReadIntSubKey status=cleaned name=CRegistry::ReadInt subsys=network
extern "C" DECOMP_NOINLINE int CRegistry_ReadIntSubKey(CRegistry* self, const char* subKey, const char* key, int defaultValue)
{
    size_t len1 = (size_t)-1;
    do { ++len1; } while (subKey[len1] != '\0');
    size_t len2 = (size_t)-1;
    do { ++len2; } while (key[len2] != '\0');
    size_t total = len1 + len2 + 2;
    char* fullKey = (char*)_alloca(total);
    Q_snprintf(fullKey, total, "%s\\%s", subKey, key);
    return self->ReadInt(fullKey, defaultValue);
}

// @decomp va=0x1403362f0 symbol=CRegistry_WriteIntSubKey status=cleaned name=CRegistry::WriteInt subsys=network
extern "C" DECOMP_NOINLINE void CRegistry_WriteIntSubKey(CRegistry* self, const char* subKey, const char* key, int value)
{
    size_t len1 = (size_t)-1;
    do { ++len1; } while (subKey[len1] != '\0');
    size_t len2 = (size_t)-1;
    do { ++len2; } while (key[len2] != '\0');
    size_t total = len1 + len2 + 2;
    char* fullKey = (char*)_alloca(total);
    Q_snprintf(fullKey, total, "%s\\%s", subKey, key);
    self->WriteInt(fullKey, value);
}

// @decomp va=0x1403363b0 symbol=CRegistry_ReadStringSubKey status=cleaned name=CRegistry::ReadString subsys=network
extern "C" DECOMP_NOINLINE const char* CRegistry_ReadStringSubKey(CRegistry* self, const char* subKey, const char* key, const char* defaultValue)
{
    size_t len1 = (size_t)-1;
    do { ++len1; } while (subKey[len1] != '\0');
    size_t len2 = (size_t)-1;
    do { ++len2; } while (key[len2] != '\0');
    size_t total = len1 + len2 + 2;
    char* fullKey = (char*)_alloca(total);
    Q_snprintf(fullKey, total, "%s\\%s", subKey, key);
    return self->ReadString(fullKey, defaultValue);
}

// @decomp va=0x140336470 symbol=CRegistry_WriteStringSubKey status=cleaned name=CRegistry::WriteString subsys=network
extern "C" DECOMP_NOINLINE void CRegistry_WriteStringSubKey(CRegistry* self, const char* subKey, const char* key, const char* value)
{
    size_t len1 = (size_t)-1;
    do { ++len1; } while (subKey[len1] != '\0');
    size_t len2 = (size_t)-1;
    do { ++len2; } while (key[len2] != '\0');
    size_t total = len1 + len2 + 2;
    char* fullKey = (char*)_alloca(total);
    Q_snprintf(fullKey, total, "%s\\%s", subKey, key);
    self->WriteString(fullKey, value);
}

// @decomp va=0x1402d65e0 symbol=CClientState_ConnectionClosing status=cleaned name=CClientState__ConnectionClosing subsys=network
extern "C" DECOMP_NOINLINE void CClientState_ConnectionClosing(uint8* self, const char* reason)
{
    if (*(int32*)(self + 0x98) <= 0)
        return;

    const char* fmt = (reason[0] != '#') ? "#DISCONNECT_REASON_%s" : "%s";
    COM_ExplainDisconnection(1, fmt, reason);

    if (g_bDisconnectFlagA)
    {
        g_bDisconnectClearFlag = false;
        g_HostState.AsInterface()->OnClientDisconnectB();
    }
    else if (g_bDisconnectFlagB)
    {
        g_HostState.AsInterface()->OnClientDisconnectA();
    }

    Host_Disconnect(true);

    if (Q_stricmp(reason, "Server shutting down") == 0)
    {
        ICommandLine* cmdLine = g_bCommandLineInit ? g_CommandLine.AsInterface() : NULL;
        if (cmdLine->FindParm("-quitonservershutdown"))
        {
            Host_Shutdown();
        }
    }
}

// @decomp va=0x1405b9e30 symbol=CHLClient_PostInit status=cleaned name=CHLClient__PostInit subsys=network
extern "C" DECOMP_NOINLINE int CHLClient_PostInit()
{
    g_pClientIface0 = g_IfaceSrc0;
    g_pClientIface1 = &g_IfaceSrc1;
    g_pClientIface2 = g_IfaceSrc2;
    g_pClientIface3 = g_IfaceSrc3;
    g_pClientIface4 = g_IfaceSrc4;
    g_pClientIface5 = g_IfaceSrc5;
    g_pClientIface6 = g_IfaceSrc6;
    g_pClientIface7 = g_IfaceSrc7;
    g_pClientIface8 = g_IfaceSrc8;
    g_pClientIface9 = g_IfaceSrc9;
    g_pClientIface10 = g_IfaceSrc10;
    g_pClientIface11 = g_IfaceSrc11;
    g_pClientIface12 = g_IfaceSrc12;
    g_pClientIface13 = g_IfaceSrc13;

    if (!g_pPostInitCheck)
        return 0;

    g_pClientIface14 = g_IfaceSrc14;
    g_IfaceSrc1.AsInterface()->RegisterCallback(g_PostInitArg);
    return 1;
}
