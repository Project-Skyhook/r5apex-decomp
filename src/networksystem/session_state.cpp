#include "tier0/platform.h"
#include <string.h>

namespace
{
struct ConVarValue
{
    byte pad[0x58];
    const char* text;
};

extern "C" bool g_Ready_1634F3FA4;
extern "C" bool g_Enabled_1634F3F9E;
extern "C" int g_Flags_1418729C8;
extern "C" ConVarValue* g_Variable_1418729D8;
extern "C" const char* g_Target_141301090;
extern "C" volatile u64 g_Users_141851260;
extern "C" int g_Mode_1418510E8;
}

// @decomp va=0x14032fb70 symbol=GetSessionState_14032FB70 status=cleaned name=GetSessionState subsys=network
extern "C" DECOMP_NOINLINE int GetSessionState_14032FB70()
{
    if (!g_Ready_1634F3FA4 || !g_Enabled_1634F3F9E)
        return 3;

    const char* value;
    if (g_Flags_1418729C8 & 0x1000)
        value = "FCVAR_NEVER_AS_STRING";
    else
        value = g_Variable_1418729D8->text ? g_Variable_1418729D8->text : "";

    bool different = strcmp(value, g_Target_141301090) != 0;
    int state = different ? 7 : 6;

    if (!different)
    {
        int users = static_cast<int>(g_Users_141851260);
        if (!users || g_Mode_1418510E8 != 1 || users >= 3)
            return 7;
    }
    return state;
}
