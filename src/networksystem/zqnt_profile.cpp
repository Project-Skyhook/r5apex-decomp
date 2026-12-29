#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct ConVar
{
    struct Methods
    {
        void* pad[14];
        void (*SetText)(ConVar*, const char*);
        void* reserved;
        void (*SetInt)(ConVar*, int);
    }* methods;
    byte pad[80];
    const char* text;
    byte tail[12];
    int enabled;
};
struct Profile
{
    u64 owner, persona;
    const char* name;
    const char* path;
    const char* country;
    bool restricted, flag;
};

extern "C" {
extern int g_ErrorLevel_1634F16A8;
extern bool g_Loading_1634F1694, g_Request_1634F1693, g_Loaded_1634F1695;
extern bool g_Flag_1634F16A2, g_Restricted_1634F16A1, g_Cached_16705B8B0;
extern u64 g_Owner_1634F16B0, g_Persona_1634F16B8;
extern char g_PersonaText_14171A4B8[32], g_ProfileName_1634F35D8[64], g_Path_1634F3658[260], g_Country_1634F3618[64];
extern ConVar *g_User_141840598, *g_Player_141742E68, *g_Name_1418404F8, *g_Region_141809CA8;
extern ConVar *g_Limited_141745138, *g_RegionFlag_141809248;
char* Format_1403280D0(char*, const char*, ...);
char* CopyText_1411BD6D0(char*, const char*, size_t);
void Refresh_1402D9E80();
void Reset_140274200(int);
void Clear_1402706C0();
void Update_1402730D0(int, int, int, const char*);
void Label_140275F30(const char*);
}

static FORCEINLINE void Set(ConVar* var, const char* value)
{
    var->methods->SetText(var, value);
}
}

// @decomp va=0x14032e9c0 symbol=ApplyProfile_14032E9C0 status=matched name=ApplyProfile subsys=network
extern "C" DECOMP_NOINLINE int ApplyProfile_14032E9C0(void*, const Profile* profile)
{
    g_Loading_1634F1694 = false;
    if (!g_ErrorLevel_1634F16A8 && profile)
    {
        char text[32];
        g_Owner_1634F16B0 = profile->owner;
        const char* owner = Format_1403280D0(text, "%I64u", g_Owner_1634F16B0);
        Set(g_User_141840598, owner);
        Refresh_1402D9E80();
        owner = Format_1403280D0(text, "%I64u", g_Owner_1634F16B0);
        Set(g_Player_141742E68, owner);
        g_Persona_1634F16B8 = profile->persona;
        const char* persona = Format_1403280D0(text, "%I64u", g_Persona_1634F16B8);
        bool changed = strcmp(persona, g_PersonaText_14171A4B8) != 0;
        CopyText_1411BD6D0(g_PersonaText_14171A4B8, persona, 32);
        g_PersonaText_14171A4B8[31] = 0;
        Refresh_1402D9E80();
        if (changed)
        {
            Reset_140274200(0);
            g_Cached_16705B8B0 = false;
            Clear_1402706C0();
            Update_1402730D0(0, 2, 0, "");
            Label_140275F30("unknown");
        }
        g_Request_1634F1693 = true;
        g_Loaded_1634F1695 = true;
        CopyText_1411BD6D0(g_ProfileName_1634F35D8, profile->name, 64);
        g_ProfileName_1634F35D8[63] = 0;
        Set(g_Name_1418404F8, profile->name);
        CopyText_1411BD6D0(g_Path_1634F3658, profile->path, 260);
        g_Path_1634F3658[259] = 0;
        CopyText_1411BD6D0(g_Country_1634F3618, profile->country, 64);
        g_Country_1634F3618[63] = 0;
        Set(g_Region_141809CA8, g_Country_1634F3618);
        g_Flag_1634F16A2 = profile->flag;
        g_Restricted_1634F16A1 = profile->restricted;
        if (g_Restricted_1634F16A1 != byte(g_Limited_141745138->enabled != 0))
        {
            g_Limited_141745138->methods->SetInt(g_Limited_141745138, g_Restricted_1634F16A1);
            Refresh_1402D9E80();
        }
        if (!strcmp(g_Country_1634F3618, "JP"))
            Set(g_RegionFlag_141809248, "1");
    }
    return 0;
}
