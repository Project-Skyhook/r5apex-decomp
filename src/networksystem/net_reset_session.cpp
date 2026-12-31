// Source Engine network: Clears session state, sends a delete request for active entries, and resets cookie expiry.

#include "tier0/platform.h"
#include <string.h>
#pragma function(memset)

namespace
{
struct Entry
{
    byte flag;          // 0x00
    byte pad01[0x11f];
    byte name[0xb8];    // 0x120
};

static_assert(sizeof(Entry) == 0x1d8, "Entry size");

struct IClientCallback
{
    struct VTable
    {
        void* pad0[0x70 / 8];
        void (*OnReset)(IClientCallback*, const char*); // 0x70
    }* vtable;
};

extern "C" byte g_Active_1418512E6;
extern "C" char g_Endpoint_1418603A0[];
extern "C" Entry g_Entries_1418512F8[128];
extern "C" const char g_StrDelete_14134CC50[];
extern "C" byte g_FlagE_1418512EB;
extern "C" byte g_SessionObj_141846CC8[];
extern "C" char g_StateA_141846CD0[];
extern "C" char g_StateB_141846D7C[];
extern "C" byte g_HasHandle_141846D74;
extern "C" int g_Handle_141846E1C;
extern "C" int g_ConnState_141846D78;
extern "C" const char g_Empty_141324120[];
extern "C" const char g_EpochDate_141349DF8[];
extern "C" char g_Expires_141846DBC[0x40];
extern "C" byte g_FlagFC_141846DFC;
extern "C" byte g_Buffer_1418510E8[0xf3d0];
extern "C" IClientCallback* g_Callback_141734D78;
extern "C" int g_Count_1418604B0;
extern "C" int g_Phase_14C11DC50;
extern "C" byte g_FlagA40_14C198A40;
extern "C" byte g_ResetDone_1418465C1;
extern "C" byte g_Cleared_1418512ED;

extern "C" void SendDelete_140275880(const char* verb, const char* endpoint, const byte* const* items, int count);
extern "C" void CloseSession_140331970(void* obj);
extern "C" void ReleaseHandle_14032A670(int handle);
extern "C" void SetStatus_14032FAC0(const char* msg);
extern "C" void CopyStr_14047CBE0(char* dst, int dstSize, const char* src);
extern "C" void FlushPhase_14034DB20();
extern "C" void ResetSub_14034C070();
}

// @decomp va=0x140334430 symbol=ResetNetworkSession_140334430 status=cleaned name=sub_140334430 subsys=network
extern "C" DECOMP_NOINLINE void ResetNetworkSession_140334430()
{
    if (g_Active_1418512E6 && g_Endpoint_1418603A0[0])
    {
        const byte* items[128];
        int count = 0;
        for (int i = 0; i < 128; ++i)
        {
            if (!g_Entries_1418512F8[i].flag)
                break;
            items[count++] = g_Entries_1418512F8[i].name;
        }
        SendDelete_140275880(g_StrDelete_14134CC50, g_Endpoint_1418603A0, items, count);
    }

    g_FlagE_1418512EB = 0;
    if (strcmp(g_StateA_141846CD0, g_StateB_141846D7C) == 0)
    {
        CloseSession_140331970(g_SessionObj_141846CC8);
    }

    if (g_HasHandle_141846D74)
    {
        ReleaseHandle_14032A670(g_Handle_141846E1C);
        g_HasHandle_141846D74 = 0;
    }

    if (g_ConnState_141846D78 == 1)
    {
        SetStatus_14032FAC0(g_Empty_141324120);
    }

    CopyStr_14047CBE0(g_Expires_141846DBC, sizeof(g_Expires_141846DBC), g_EpochDate_141349DF8);
    g_FlagFC_141846DFC = 0;
    memset(g_Buffer_1418510E8, 0, sizeof(g_Buffer_1418510E8));
    g_Count_1418604B0 = 0;
    g_Callback_141734D78->vtable->OnReset(g_Callback_141734D78, g_Empty_141324120);
    g_FlagA40_14C198A40 = 0;

    if (g_Phase_14C11DC50 >= 2)
    {
        FlushPhase_14034DB20();
    }
    ResetSub_14034C070();
    g_Phase_14C11DC50 = 0;
    SetStatus_14032FAC0(g_Empty_141324120);
    g_ResetDone_1418465C1 = 1;
    g_Cleared_1418512ED = 1;
}
