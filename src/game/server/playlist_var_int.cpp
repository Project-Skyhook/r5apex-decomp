#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ConVarInt
{
    u8  pad_00[0x6c];
    s32 value;
};
extern "C" ConVarInt*        g_PlaylistWarnCvar_14236eb08;
extern "C" void*             g_pPlaylistMgr_14d4ec388;
extern "C" void  Warning_1408ddb70(const char* fmt, ...);
extern "C" s32   ParseInt_1411ade3c(const char* str, const char** endPtr, s32 base);
}

static FORCEINLINE s32 ReadCurrentPlaylistInt(const char* varName, s32 defaultVal)
{
    using GetVarFn = const char* (*)(void*, const char*);
    using GetCurFn = const char* (*)(void*);
    void* mgr = g_pPlaylistMgr_14d4ec388;
    const char* str = reinterpret_cast<GetVarFn>((*reinterpret_cast<void***>(mgr))[0x2e0 / 8])(mgr, varName);
    mgr = g_pPlaylistMgr_14d4ec388;
    reinterpret_cast<GetCurFn>((*reinterpret_cast<void***>(mgr))[0x2d8 / 8])(mgr);
    if (str)
    {
        const char* endPtr;
        s32 result = ParseInt_1411ade3c(str, &endPtr, 10);
        if (!g_PlaylistWarnCvar_14236eb08->value || endPtr[0] == '\0')
            return result;
        Warning_1408ddb70(
            "%s( %s, %d ) - Playlist value is not an integer - Received (%s)",
            "GetCurrentPlaylistVarInt",
            varName,
            defaultVal,
            str);
    }
    return defaultVal;
}

// @decomp va=0x140bb5ee0 symbol=GetCurrentPlaylistVarInt_140BB5EE0 status=cleaned name=GetCurrentPlaylistVarInt subsys=particles
extern "C" DECOMP_NOINLINE s32 GetCurrentPlaylistVarInt_140BB5EE0(const char* varName, s32 defaultVal)
{
    return ReadCurrentPlaylistInt(varName, defaultVal);
}

struct PlaylistBool { u8 value; };

// @decomp va=0x140bb5e10 symbol=GetCurrentPlaylistVarBool_140BB5E10 status=cleaned name=GetCurrentPlaylistVarBool subsys=particles
extern "C" DECOMP_NOINLINE u8 GetCurrentPlaylistVarBool_140BB5E10(const char* varNameInput, PlaylistBool fallback)
{
    u8 bDefault = fallback.value;
    unsigned __int64 varNameBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(varNameInput)));
    const char* varName = reinterpret_cast<const char*>(varNameBits);
    using GetVarFn = const char* (*)(void*, const char*);
    using GetCurFn = const char* (*)(void*);
    void* mgr = g_pPlaylistMgr_14d4ec388;
    const char* pszVal = reinterpret_cast<GetVarFn>((*static_cast<void***>(mgr))[0x2e0 / 8])(mgr, varName);
    mgr = g_pPlaylistMgr_14d4ec388;
    const char* pszCur = reinterpret_cast<GetCurFn>((*static_cast<void***>(mgr))[0x2d8 / 8])(mgr);
    _ReadWriteBarrier();
    if (pszVal)
    {
        const u8 c = static_cast<u8>(*pszVal);
        if (c == '1')
            return 1;
        if (c == '0')
            return 0;
        if (g_PlaylistWarnCvar_14236eb08->value)
        {
            Warning_1408ddb70(
                "%s( %s, %s, %s ) - Playlist value is not a 1 or 0 - Received (%s)",
                "GetCurrentPlaylistVarBool",
                pszCur,
                varName,
                bDefault ? "true" : "false",
                pszVal);
        }
    }
    return bDefault;
}
