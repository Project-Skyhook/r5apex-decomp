// Engine client: returns the active server name and address strings.
#include "tier0/platform.h"

extern "C" bool g_Dedicated_162C61208;
extern "C" int g_SignonState_14180A128;
extern "C" char g_ServerName_14180A200[];
extern "C" char g_ServerAddress_14180A240[];

// @decomp va=0x1402046e0 symbol=EngineServerName_1402046E0 status=cleaned name=CEngineClient::GetServerName subsys=engine_core
extern "C" NOINLINE const char *EngineServerName_1402046E0(void *)
{
    if (g_Dedicated_162C61208)
        return "Dedicated Server";
    if (g_SignonState_14180A128 < 2)
        return "";
    return g_ServerName_14180A200;
}

// @decomp va=0x140204710 symbol=EngineServerAddress_140204710 status=cleaned name=CEngineClient::GetServerAddress subsys=engine_core
extern "C" NOINLINE const char *EngineServerAddress_140204710(void *)
{
    if (g_Dedicated_162C61208)
        return "dedicated";
    if (g_SignonState_14180A128 < 2)
        return "";
    return g_ServerAddress_14180A240;
}
