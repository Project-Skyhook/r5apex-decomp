#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetPlaylistVarBool, GetPlaylistVarInt, GetPlaylistVarFloat, and 3 more.
// ---------------------------------------------------------------------------

namespace ClientPlaylistNumeric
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

struct ValidationSetting
{
    byte pad[0x6c];
    int enabled;
};
extern "C" ValidationSetting* g_Validation_142314D78;
extern "C" int ParseInt_1411ADE3C(const char*, char**, int);
extern "C" float ParseFloat_1411B2850(const char*, char**);
extern "C" const char g_BoolError_14143F440[];
extern "C" const char g_IntError_14143F490[];
extern "C" const char g_FloatError_14143F358[];
extern "C" const char g_Name_14143FA58[];
extern "C" const char g_Name_14143FAA0[];
extern "C" const char g_Name_14143FC78[];
extern "C" const char g_Name_14143FB98[];
extern "C" const char g_Name_14143FBF0[];
extern "C" const char g_Name_14143F760[];

extern "C" const char g_GetPlaylistVarBoolError_14143FA28[];

// @decomp va=0x14082bdc0 symbol=GetPlaylistVarBool_14082BDC0 status=cleaned name=GetPlaylistVarBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetPlaylistVarBool_14082BDC0(const char* playlist, const char* key, bool fallback)
{
    if (!CheckConnection(g_GetPlaylistVarBoolError_14143FA28))
        return fallback;
    const char* value = EngineCall<0x220, const char*>(playlist, key);
    if (value)
    {
        if (*value == '1')
            fallback = true;
        else if (*value == '0')
            fallback = false;
        else if (g_Validation_142314D78->enabled)
            ScriptError_1408DDB70(g_BoolError_14143F440, g_Name_14143FA58, playlist, key, fallback ? "true" : "false", value);
    }
    return fallback;
}

extern "C" const char g_GetPlaylistVarIntError_14143FA70[];

// @decomp va=0x14082bf10 symbol=GetPlaylistVarInt_14082BF10 status=cleaned name=GetPlaylistVarInt subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPlaylistVarInt_14082BF10(const char* playlist, const char* key, int fallback)
{
    if (!CheckConnection(g_GetPlaylistVarIntError_14143FA70))
        return fallback;
    const char* value = EngineCall<0x220, const char*>(playlist, key);
    if (value)
    {
        char* end;
        int parsed = ParseInt_1411ADE3C(value, &end, 10);
        if (g_Validation_142314D78->enabled && *end)
            ScriptError_1408DDB70(g_IntError_14143F490, g_Name_14143FAA0, key, fallback, value);
        else
            fallback = parsed;
    }
    return fallback;
}

extern "C" const char g_GetPlaylistVarFloatError_14143FC48[];

// @decomp va=0x14082c040 symbol=GetPlaylistVarFloat_14082C040 status=cleaned name=GetPlaylistVarFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float GetPlaylistVarFloat_14082C040(const char* playlist, const char* key, float fallback)
{
    if (!CheckConnection(g_GetPlaylistVarFloatError_14143FC48))
        return fallback;
    const char* value = EngineCall<0x220, const char*>(playlist, key);
    if (value)
    {
        char* end;
        float parsed = ParseFloat_1411B2850(value, &end);
        if (g_Validation_142314D78->enabled && *end)
            ScriptError_1408DDB70(g_FloatError_14143F358, g_Name_14143FC78, key, fallback, value);
        else
            fallback = parsed;
    }
    return fallback;
}

extern "C" const char g_GetCurrentPlaylistVarBoolError_14143FCC8[];

// @decomp va=0x14082c240 symbol=GetCurrentPlaylistVarBool_14082C240 status=cleaned name=GetCurrentPlaylistVarBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetCurrentPlaylistVarBool_14082C240(const char* key, bool fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarBoolError_14143FCC8))
        return fallback;
    const char* value = EngineCall<0x2b0, const char*>(key);
    const char* playlist = EngineCall<0x2a0, const char*>();
    if (value)
    {
        if (*value == '1')
            fallback = true;
        else if (*value == '0')
            fallback = false;
        else if (g_Validation_142314D78->enabled)
            ScriptError_1408DDB70(g_BoolError_14143F440, g_Name_14143FB98, playlist, key, fallback ? "true" : "false", value);
    }
    return fallback;
}

extern "C" const char g_GetCurrentPlaylistVarIntError_14143FBB8[];

// @decomp va=0x14082c390 symbol=GetCurrentPlaylistVarInt_14082C390 status=cleaned name=GetCurrentPlaylistVarInt subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentPlaylistVarInt_14082C390(const char* key, int fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarIntError_14143FBB8))
        return fallback;
    const char* value = EngineCall<0x2b0, const char*>(key);
    const char* playlist = EngineCall<0x2a0, const char*>();
    if (value)
    {
        char* end;
        int parsed = ParseInt_1411ADE3C(value, &end, 10);
        if (g_Validation_142314D78->enabled && *end)
            ScriptError_1408DDB70(g_IntError_14143F490, g_Name_14143FBF0, key, fallback, value);
        else
            fallback = parsed;
    }
    return fallback;
}

extern "C" const char g_GetCurrentPlaylistVarFloatError_14143FC10[];

// @decomp va=0x14082c4c0 symbol=GetCurrentPlaylistVarFloat_14082C4C0 status=cleaned name=GetCurrentPlaylistVarFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float GetCurrentPlaylistVarFloat_14082C4C0(const char* key, float fallback)
{
    if (!CheckConnection(g_GetCurrentPlaylistVarFloatError_14143FC10))
        return fallback;
    const char* value = EngineCall<0x2b0, const char*>(key);
    const char* playlist = EngineCall<0x2a0, const char*>();
    if (value)
    {
        char* end;
        float parsed = ParseFloat_1411B2850(value, &end);
        if (g_Validation_142314D78->enabled && *end)
            ScriptError_1408DDB70(g_FloatError_14143F358, g_Name_14143F760, key, fallback, value);
        else
            fallback = parsed;
    }
    return fallback;
}
}
