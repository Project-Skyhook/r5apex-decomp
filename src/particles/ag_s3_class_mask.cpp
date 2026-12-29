// @decomp-flags /fp:precise /Ob2
// Class name to convar mask lookup helper.
#include "tier0/platform.h"
#include <cstring>

struct ConVarInt
{
    u8 pad_00[0x6c];
    s32 m_nValue;
};

extern "C" ConVarInt* g_cvarFireteam_14231E198;
extern "C" ConVarInt* g_cvarTitan_14231A4D8;
extern "C" ConVarInt* g_cvarPilot_142314C38;
extern "C" ConVarInt* g_cvarDrone_142319528;
extern "C" s32 V_stricmp_1411C3A50(const char* a, const char* b);
extern "C" void Warning_1408DDB70(const char* fmt, ...);

// @decomp va=0x140bb5590 symbol=GetClassMask_140BB5590 status=cleaned name=GetClassMask subsys=particles
extern "C" DECOMP_NOINLINE s32 GetClassMask_140BB5590(const char* name)
{
    if (V_stricmp_1411C3A50(name, "fireteam") == 0)
        return g_cvarFireteam_14231E198->m_nValue;
    if (strcmp(name, "titan") == 0)
        return g_cvarTitan_14231A4D8->m_nValue;
    if (strcmp(name, "pilot") == 0)
        return g_cvarPilot_142314C38->m_nValue;
    if (V_stricmp_1411C3A50(name, "dronecontroller") == 0)
        return g_cvarDrone_142319528->m_nValue;
    Warning_1408DDB70("Invalid class name: %s", name);
    return 0;
}
