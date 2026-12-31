#include "tier0/platform.h"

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
