#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: StopMatchmaking, CancelMatchmaking, StartMatchmaking, and 12 more.
// ---------------------------------------------------------------------------

namespace ClientPlaylist
{
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long g_MainThread_1641E443C;
extern "C" int g_Top_14D4EE8B8[2];
extern "C" void* g_Stack_14D4EE8B8[2][512];
extern "C" void* g_MainVM_14D4D9700;
extern "C" void* g_WorkerVM_14D4EA680;
extern "C" void* g_ClientVM_14D4151F0;
extern "C" void* g_Engine_14D415040;
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE void* GetVM()
{
    unsigned index = GetCurrentThreadId() != g_MainThread_1641E443C;
    int top = g_Top_14D4EE8B8[index];
    if (top)
    {
        void* vm = g_Stack_14D4EE8B8[index][top];
        if (vm)
            return vm;
    }
    return index == 0 ? g_MainVM_14D4D9700 : g_WorkerVM_14D4EA680;
}

template<int Offset, class Result, class... Args>
static FORCEINLINE Result EngineCall(Args... args)
{
    using Method = Result (*)(void*, Args...);
    return (*reinterpret_cast<Method**>(g_Engine_14D415040))[Offset / 8](g_Engine_14D415040, args...);
}

static FORCEINLINE bool CheckConnection(const char* message)
{
    if (!EngineCall<0x628, bool>() && GetVM() == g_ClientVM_14D4151F0)
    {
        ScriptError_1408DDB70(message);
        return false;
    }
    return true;
}

extern "C" const char g_EmptyString_141324120[];

extern "C" const char g_StopMatchmakingError_141440058[];

// @decomp va=0x14082d120 symbol=StopMatchmaking_14082D120 status=cleaned name=StopMatchmaking subsys=client_entities
extern "C" DECOMP_NOINLINE void StopMatchmaking_14082D120()
{
    if (!CheckConnection(g_StopMatchmakingError_141440058))
        return;
    return EngineCall<0x370, void>();
}

extern "C" const char g_CancelMatchmakingError_141440088[];

// @decomp va=0x14082d1c0 symbol=CancelMatchmaking_14082D1C0 status=cleaned name=CancelMatchmaking subsys=client_entities
extern "C" DECOMP_NOINLINE void CancelMatchmaking_14082D1C0()
{
    if (!CheckConnection(g_CancelMatchmakingError_141440088))
        return;
    return EngineCall<0x378, void>();
}

extern "C" const char g_StartMatchmakingError_141440150[];

// @decomp va=0x14082cfd0 symbol=StartMatchmaking_14082CFD0 status=cleaned name=StartMatchmaking subsys=client_entities
extern "C" DECOMP_NOINLINE void StartMatchmaking_14082CFD0(const char* playlist)
{
    if (!CheckConnection(g_StartMatchmakingError_141440150))
        return;
    return EngineCall<0x368, void>(playlist);
}

extern "C" const char g_GetCurrentPlaylistGamemodesCountError_14143F7E0[];

// @decomp va=0x14082c6a0 symbol=GetCurrentPlaylistGamemodesCount_14082C6A0 status=cleaned name=GetCurrentPlaylistGamemodesCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentPlaylistGamemodesCount_14082C6A0()
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodesCountError_14143F7E0))
        return 0;
    return EngineCall<0x2e8, u8>();
}

extern "C" const char g_GetCurrentPlaylistMapsCountError_1414400E8[];

// @decomp va=0x14082ce80 symbol=GetCurrentPlaylistMapsCount_14082CE80 status=cleaned name=GetCurrentPlaylistMapsCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentPlaylistMapsCount_14082CE80()
{
    if (!CheckConnection(g_GetCurrentPlaylistMapsCountError_1414400E8))
        return 0;
    return EngineCall<0x338, u8>();
}

extern "C" const char g_GetPlaylistGamemodesCountError_14143F688[];

// @decomp va=0x14082c740 symbol=GetPlaylistGamemodesCount_14082C740 status=cleaned name=GetPlaylistGamemodesCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistGamemodesCount_14082C740(const char* playlist)
{
    if (!CheckConnection(g_GetPlaylistGamemodesCountError_14143F688))
        return 0;
    return EngineCall<0x2f0, u8>(playlist);
}

extern "C" const char g_GetPlaylistMapsCountError_141440120[];

// @decomp va=0x14082cf20 symbol=GetPlaylistMapsCount_14082CF20 status=cleaned name=GetPlaylistMapsCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistMapsCount_14082CF20(const char* playlist)
{
    if (!CheckConnection(g_GetPlaylistMapsCountError_141440120))
        return 0;
    return EngineCall<0x340, u8>(playlist);
}

extern "C" const char g_GetCurrentPlaylistGamemodeByIndexMapsCountError_14143F9E0[];

// @decomp va=0x14082cb50 symbol=GetCurrentPlaylistGamemodeByIndexMapsCount_14082CB50 status=cleaned name=GetCurrentPlaylistGamemodeByIndexMapsCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentPlaylistGamemodeByIndexMapsCount_14082CB50(int index)
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodeByIndexMapsCountError_14143F9E0))
        return 0;
    return EngineCall<0x318, u8>(u8(index));
}

extern "C" const char g_GetPlaylistGamemodeByIndexMapsCountError_14143F820[];

// @decomp va=0x14082cbf0 symbol=GetPlaylistGamemodeByIndexMapsCount_14082CBF0 status=cleaned name=GetPlaylistGamemodeByIndexMapsCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistGamemodeByIndexMapsCount_14082CBF0(const char* playlist, int index)
{
    if (!CheckConnection(g_GetPlaylistGamemodeByIndexMapsCountError_14143F820))
        return 0;
    return EngineCall<0x320, u8>(playlist, u8(index));
}

extern "C" const char g_GetPlaylistCountError_14143F3C0[];

// @decomp va=0x14082b9c0 symbol=GetPlaylistCount_14082B9C0 status=cleaned name=GetPlaylistCount subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistCount_14082B9C0()
{
    if (!CheckConnection(g_GetPlaylistCountError_14143F3C0))
        return 0;
    return EngineCall<0x210, int>();
}

extern "C" const char g_AreWeMatchmakingError_1414400B8[];

// @decomp va=0x14082d260 symbol=AreWeMatchmaking_14082D260 status=cleaned name=AreWeMatchmaking subsys=client_entities
extern "C" DECOMP_NOINLINE bool AreWeMatchmaking_14082D260()
{
    if (!CheckConnection(g_AreWeMatchmakingError_1414400B8))
        return false;
    return EngineCall<0x380, bool>();
}

extern "C" const char g_GetCurrentPlaylistNameError_14143F780[];

// @decomp va=0x14082c600 symbol=GetCurrentPlaylistName_14082C600 status=cleaned name=GetCurrentPlaylistName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistName_14082C600()
{
    if (!CheckConnection(g_GetCurrentPlaylistNameError_14143F780))
        return g_EmptyString_141324120;
    return EngineCall<0x2a0, const char*>();
}

extern "C" const char g_GetGamemodeVarError_14143F396[];

// @decomp va=0x14082b8e0 symbol=GetGamemodeVar_14082B8E0 status=cleaned name=GetGamemodeVar subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetGamemodeVar_14082B8E0(const char* group, const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetGamemodeVarError_14143F396))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x290, const char*>(group, key);
    return value ? value : fallback;
}

extern "C" const char g_GetPlaylistVarOrUseValueOriginalError_14143FAE8[];

// @decomp va=0x14082bb30 symbol=GetPlaylistVarOrUseValueOriginal_14082BB30 status=cleaned name=GetPlaylistVarOrUseValueOriginal subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistVarOrUseValueOriginal_14082BB30(const char* group, const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetPlaylistVarOrUseValueOriginalError_14143FAE8))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x228, const char*>(group, key);
    return value ? value : fallback;
}

extern "C" const char g_GetCurrentPlaylistVarOrUseValueError_14143FB28[];

// @decomp va=0x14082bc10 symbol=GetCurrentPlaylistVarOrUseValue_14082BC10 status=cleaned name=GetCurrentPlaylistVarOrUseValue subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistVarOrUseValue_14082BC10(const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarOrUseValueError_14143FB28))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x2c0, const char*>(key);
    return value ? value : fallback;
}
}
