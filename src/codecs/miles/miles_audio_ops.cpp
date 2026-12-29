// Source Engine codecs/miles: Script context ConVar gating helper.
#include "tier0/platform.h"
#include <string.h>

struct ConVarInt_W3A
{
    u8 pad00[0x6c];
    s32 intVal; // +0x6c
};

extern ConVarInt_W3A* g_CVarClient_1427D77D8;
extern ConVarInt_W3A* g_CVarServer_1427D7918;
extern ConVarInt_W3A* g_CVarDefault_1427D7738;

// Returns whether the named script context ("SERVER", "CLIENT", or other) is enabled by ConVars.
// @decomp va=0x14105b6f0 symbol=SQ_IsContextEnabled_14105B6F0 status=cleaned name=sub_14105b6f0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool SQ_IsContextEnabled_14105B6F0(const char* name)
{
    s32 ctx;
    if (strcmp(name, "SERVER") == 0)
        ctx = 0;
    else if (strcmp(name, "CLIENT") == 0)
        ctx = 1;
    else
        ctx = 2;

    if (g_CVarClient_1427D77D8->intVal != -1 && ctx == 1)
        return g_CVarClient_1427D77D8->intVal != 0;
    if (g_CVarServer_1427D7918->intVal != -1 && ctx == 0)
        return g_CVarServer_1427D7918->intVal != 0;
    return g_CVarDefault_1427D7738->intVal != 0;
}
