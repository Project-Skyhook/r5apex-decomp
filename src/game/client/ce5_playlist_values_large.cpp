#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SetMatchmakingPlaylist, GetPlaylistName, GetPlaylistVarString, and 7 more.
// ---------------------------------------------------------------------------

namespace ClientPlaylistValues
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
extern "C" const char g_NoPlaylist_141440030[];
extern "C" void SetPlaylist_1402475D0(const char*);
extern "C" const char g_NotFound_14143F700[];
extern "C" const char g_NotFound_14143F700[];
extern "C" const char g_NotFound_14143F960[];
extern "C" const char g_NotFound_14143F8A8[];
extern "C" const char g_NotFound_14143F8A8[];

extern "C" const char g_SetMatchmakingPlaylistError_141440180[];

// @decomp va=0x14082d070 symbol=SetMatchmakingPlaylist_14082D070 status=cleaned name=SetMatchmakingPlaylist subsys=client_entities
extern "C" DECOMP_NOINLINE void SetMatchmakingPlaylist_14082D070(const char* playlist)
{
    if (!CheckConnection(g_SetMatchmakingPlaylistError_141440180))
        return;
    if (!*playlist)
        ScriptError_1408DDB70(g_NoPlaylist_141440030);
    else
        SetPlaylist_1402475D0(playlist);
}

extern "C" const char g_GetPlaylistNameError_14143FAB8[];

// @decomp va=0x14082ba60 symbol=GetPlaylistName_14082BA60 status=cleaned name=GetPlaylistName subsys=client_entities
extern "C" DECOMP_NOINLINE const char** GetPlaylistName_14082BA60(const char** output, int index)
{
    if (!CheckConnection(g_GetPlaylistNameError_14143FAB8))
    {
        *output = g_EmptyString_141324120;
        return output;
    }
    *output = EngineCall<0x218, const char*>(index);
    return output;
}

extern "C" const char g_GetPlaylistVarStringError_14143FB68[];

// @decomp va=0x14082bce0 symbol=GetPlaylistVarString_14082BCE0 status=cleaned name=GetPlaylistVarString subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistVarString_14082BCE0(const char* playlist, const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetPlaylistVarStringError_14143FB68))
        return fallback;
    const char* value = EngineCall<0x220, const char*>(playlist, key);
    return value ? value : fallback;
}

extern "C" const char g_GetCurrentPlaylistVarStringError_14143FC90[];

// @decomp va=0x14082c180 symbol=GetCurrentPlaylistVarString_14082C180 status=cleaned name=GetCurrentPlaylistVarString subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistVarString_14082C180(const char* key, const char* fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarStringError_14143FC90))
        return fallback;
    const char* value = EngineCall<0x2b0, const char*>(key);
    return value ? value : fallback;
}

extern "C" const char g_GetCurrentPlaylistGamemodeByIndexError_14143F6C0[];

// @decomp va=0x14082c7f0 symbol=GetCurrentPlaylistGamemodeByIndex_14082C7F0 status=cleaned name=GetCurrentPlaylistGamemodeByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistGamemodeByIndex_14082C7F0(int index)
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodeByIndexError_14143F6C0))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x2f8, const char*>(u8(index));
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F700, EngineCall<0x2a0, const char*>(), index);
    return g_EmptyString_141324120;
}

extern "C" const char g_GetPlaylistGamemodeByIndexError_14143F728[];

// @decomp va=0x14082c8c0 symbol=GetPlaylistGamemodeByIndex_14082C8C0 status=cleaned name=GetPlaylistGamemodeByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistGamemodeByIndex_14082C8C0(const char* playlist, int index)
{
    if (!CheckConnection(g_GetPlaylistGamemodeByIndexError_14143F728))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x300, const char*>(playlist, u8(index));
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F700, playlist, index);
    return g_EmptyString_141324120;
}

extern "C" const char g_GetPlaylistGamemodeByIndexVarError_14143F920[];

// @decomp va=0x14082c9a0 symbol=GetPlaylistGamemodeByIndexVar_14082C9A0 status=cleaned name=GetPlaylistGamemodeByIndexVar subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistGamemodeByIndexVar_14082C9A0(const char* playlist, int index, const char* key)
{
    if (!CheckConnection(g_GetPlaylistGamemodeByIndexVarError_14143F920))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x308, const char*>(playlist, u8(index), key);
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F960, playlist, index, key);
    return g_EmptyString_141324120;
}

extern "C" const char g_GetCurrentPlaylistGamemodeByIndexVarError_14143F9A0[];

// @decomp va=0x14082ca80 symbol=GetCurrentPlaylistGamemodeByIndexVar_14082CA80 status=cleaned name=GetCurrentPlaylistGamemodeByIndexVar subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistGamemodeByIndexVar_14082CA80(int index, const char* key, bool required)
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodeByIndexVarError_14143F9A0))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x310, const char*>(u8(index), key, required);
    if (value)
        return value;
    return g_EmptyString_141324120;
}

extern "C" const char g_GetCurrentPlaylistGamemodeByIndexMapByIndexError_14143F860[];

// @decomp va=0x14082ccb0 symbol=GetCurrentPlaylistGamemodeByIndexMapByIndex_14082CCB0 status=cleaned name=GetCurrentPlaylistGamemodeByIndexMapByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetCurrentPlaylistGamemodeByIndexMapByIndex_14082CCB0(int index, int map)
{
    if (!CheckConnection(g_GetCurrentPlaylistGamemodeByIndexMapByIndexError_14143F860))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x328, const char*>(u8(index), u8(map));
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F8A8, EngineCall<0x2a0, const char*>(), index, map);
    return g_EmptyString_141324120;
}

extern "C" const char g_GetPlaylistGamemodeByIndexMapByIndexError_14143F8E0[];

// @decomp va=0x14082cda0 symbol=GetPlaylistGamemodeByIndexMapByIndex_14082CDA0 status=cleaned name=GetPlaylistGamemodeByIndexMapByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlaylistGamemodeByIndexMapByIndex_14082CDA0(const char* playlist, int index, int map)
{
    if (!CheckConnection(g_GetPlaylistGamemodeByIndexMapByIndexError_14143F8E0))
        return g_EmptyString_141324120;
    const char* value = EngineCall<0x330, const char*>(playlist, u8(index), u8(map));
    if (value)
        return value;
    ScriptError_1408DDB70(g_NotFound_14143F8A8, playlist, index, map);
    return g_EmptyString_141324120;
}
}
