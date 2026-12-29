// @decomp-ltcg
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
struct Member
{
    bool active;
    byte reserved[0x11f];
    char name[0xb8];
};
struct Join { bool pending, failed, ready; };
// The shared join request reserves the fifth argument slot.
struct Unused {};
extern "C" {
extern ConVar *g_Clear_141872B18, *g_Reset_14173E758, *g_Config_1418707A8, *g_First_141742488, *g_Second_1418404F8;
extern int g_ConfigFlags_141870798, g_FirstFlags_141742478, g_SecondFlags_1418404E8;
extern byte g_Search_14B37C530[452];
extern bool g_Active_1418512E7;
extern int g_Party_1418510E8;
extern Join g_Join_141845E62;
extern u64 g_Changes_14185FEF8;
extern char g_Error_1418463C1[512], g_ID_16710A748[];
extern Member g_Members_1418512F8[128];
void UpdatePartySearchStatus_140332360(const void*);
void LeaveParty_140333E20(int*, bool);
void Disconnect_140334430();
char* CopyText_1411BD6D0(char*, const char*, size_t);
void Notify_140275880(const char*, const char*, const char**, int);
void JoinMember(const char*, const char*, const char*, const char*, byte, const char*, const char*);
static DECOMP_NOINLINE void JoinMember_1403334C0(const char* id, const char* first, const char* second,
    const char* name, Unused, byte mode, const char* arg1, const char* arg2)
{
    JoinMember(id, first, second, name, mode, arg1, arg2);
}
}
extern "C" __declspec(dllexport) void Party_SubmitJoin(const char* id, const char* first, const char* second,
    const char* name, byte mode, const char* arg1, const char* arg2)
{
    JoinMember_1403334C0(id, first, second, name, {}, mode, arg1, arg2);
}

static FORCEINLINE const char* ConfigText()
{
    const char* text = g_Config_1418707A8->text;
    u64 address = reinterpret_cast<u64>(text ? text : "");
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
}

static FORCEINLINE const char* Text(ConVar* var, int flags)
{
    if (flags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    return var->text ? var->text : "";
}
}

// @decomp va=0x1403338c0 symbol=RequestMember_1403338C0 status=matched name=RequestMember subsys=network
extern "C" DECOMP_NOINLINE void RequestMember_1403338C0(const char* name, byte mode, const char* a, const char* b)
{
    g_Clear_141872B18->methods->SetInt(g_Clear_141872B18, 0);
    g_Reset_14173E758->methods->SetInt(g_Reset_14173E758, 0);
    memset(g_Search_14B37C530, 0, sizeof(g_Search_14B37C530));
    UpdatePartySearchStatus_140332360(g_Search_14B37C530);
    if (g_Active_1418512E7)
        LeaveParty_140333E20(&g_Party_1418510E8, true);
    Disconnect_140334430();
    g_Join_141845E62.pending = true;
    g_Join_141845E62.failed = false;
    g_Changes_14185FEF8 = 0;
    g_Join_141845E62.ready = false;
    if (!(g_ConfigFlags_141870798 & 0x1000) && !*ConfigText())
    {
        CopyText_1411BD6D0(g_Error_1418463C1, "#PARTY_JOIN_FAILED", 512);
        g_Error_1418463C1[511] = 0;
        g_Join_141845E62.failed = true;
        return;
    }
    const char* first = Text(g_First_141742488, g_FirstFlags_141742478);
    const char* second = Text(g_Second_1418404F8, g_SecondFlags_1418404E8);
    JoinMember_1403334C0(g_ID_16710A748, first, second, name, {}, mode, a, b);
    const char* members[128];
    int count = 0;
    int i = 0;
    const char** dest = members;
    for (; i < 128 && g_Members_1418512F8[i].active; ++i)
    {
        _addcarry_u32(0, count, 1, reinterpret_cast<unsigned*>(&count));
        *dest++ = g_Members_1418512F8[i].name;
    }
    Notify_140275880("request_member", name, members, count);
}
