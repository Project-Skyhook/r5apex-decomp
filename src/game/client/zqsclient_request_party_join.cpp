// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ConVar
{
    struct Vtable
    {
        void* reserved[16];
        void (*setInt)(ConVar*, int);
    } *vtable;
    byte reserved[0x50];
    const char* text;
};

struct JoinState
{
    bool pending;
    bool failed;
    bool ready;
};

// The shared request reserves its fourth argument slot.
struct Unused {};
extern "C"
{
    extern int g_PartyEnabled_141851260, g_PartyState_1418510E8;
    extern JoinState g_Join_141845E62;
    extern ConVar *g_Clear_141872B18, *g_Reset_14173E758;
    extern ConVar *g_First_141742488, *g_Second_1418404F8;
    extern int g_FirstFlags_141742478, g_SecondFlags_1418404E8;
    extern byte g_Search_14B37C530[452];
    extern const char g_JoinID_16710A748[];

    void ScriptError_1408DDB70(const char*, ...);
    u64 ParseUserId_14047C4B0(const char*);
    bool IsPartyMember_140333450(const char*, u64);
    void* ClearMemory_14119FFD0(void*, int, size_t);
    void UpdatePartySearchStatus_140332360(const void*);
    void RequestJoin(const char*, const char*, const char*, const char*, u64, bool);
    static DECOMP_NOINLINE void RequestJoin_140333AB0(const char* label, const char* first, const char* second,
        Unused, const char* hardware, u64 id, bool mode)
    {
        RequestJoin(label, first, second, hardware, id, mode);
    }
}

// Keep the shared request callable with a label supplied by its caller.
extern "C" __declspec(dllexport) void InvokePartyJoin(const char* label, const char* first, const char* second,
    const char* hardware, u64 id, bool mode)
{
    RequestJoin_140333AB0(label, first, second, {}, hardware, id, mode);
        _ReadWriteBarrier();
}

static FORCEINLINE const char* Text(int flags, ConVar** value, const char* missing)
{
    if (flags & 0x1000)
        return missing;
    const char* text = (*value)->text;
    return text ? text : "";
}
}

// @decomp va=0x14078dea0 symbol=RequestPartyJoin_14078DEA0 status=matched name=RequestPartyJoin subsys=client_entities
extern "C" DECOMP_NOINLINE bool RequestPartyJoin_14078DEA0(const char* hardware, const char* userId, bool requestedMode)
{
    if (!hardware || !*hardware)
    {
        ScriptError_1408DDB70("Invalid hardware value passed in");
        return false;
    }
    if (!userId || !*userId)
    {
        ScriptError_1408DDB70("Invalid userId value passed in");
        return false;
    }

    const auto id = ParseUserId_14047C4B0(userId);
    if (!id)
    {
        ScriptError_1408DDB70("Invalid userId value passed in - 0 is not a valid userId");
        return false;
    }

    const bool existing = IsPartyMember_140333450(hardware, id);
    if (!existing)
    {
        g_Join_141845E62.pending = true;
        g_Join_141845E62.failed = false;
        g_Join_141845E62.ready = existing;
        const int* party = g_PartyEnabled_141851260 && g_PartyState_1418510E8 == 1 ? &g_PartyState_1418510E8 : nullptr;
        const bool mode = party ? requestedMode : false;

        g_Clear_141872B18->vtable->setInt(g_Clear_141872B18, 0);
        g_Reset_14173E758->vtable->setInt(g_Reset_14173E758, 0);
        ClearMemory_14119FFD0(g_Search_14B37C530, 0, sizeof(g_Search_14B37C530));
        UpdatePartySearchStatus_140332360(g_Search_14B37C530);

        const char* missing = "FCVAR_NEVER_AS_STRING";
        const char* first = Text(g_FirstFlags_141742478, &g_First_141742488, missing);
        const char* second = Text(g_SecondFlags_1418404E8, &g_Second_1418404F8, missing);
        RequestJoin_140333AB0(g_JoinID_16710A748, first, second, {}, hardware, id, mode);
        _ReadWriteBarrier();
        g_Join_141845E62.pending = true;
        g_Join_141845E62.failed = false;
        g_Join_141845E62.ready = false;
    }
    return true;
}
