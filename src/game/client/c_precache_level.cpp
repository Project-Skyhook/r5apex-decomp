#include "tier0/platform.h"

namespace
{
struct EngineClient;
struct EngineClientVTable
{
    u8 reserved[0x6a0];
    bool (*IsLobby)(EngineClient*);
};
struct EngineClient
{
    EngineClientVTable* vtbl;
};
extern "C" EngineClient* g_pEngineClient_14D415040;
extern "C" const char g_LobbyOnlyWarning_1414223f0[];
extern "C" const char g_ClientPathFormat_141326a70[];
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int Str_Format_14047CBE0(char*, int, const char*, ...);
extern "C" void PakFile_Init_140341700(const char*, const char*, bool);
}

// @decomp va=0x1407a0170 size=102 symbol=ClientPreCacheLevel_1407A0170 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientPreCacheLevel_1407A0170(const char* name)
{
    if (!g_pEngineClient_14D415040->vtbl->IsLobby(g_pEngineClient_14D415040))
        goto warn;
    {
        char path[0x104];
        Str_Format_14047CBE0(path, sizeof(path), g_ClientPathFormat_141326a70, name);
        PakFile_Init_140341700(path, name, false);
    }
    return;
warn:
    Warning_1408DDB70(g_LobbyOnlyWarning_1414223f0);
    return;
}
