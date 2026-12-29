#include "tier0/platform.h"

namespace
{

struct CommandLine
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual const char* CheckParm(const char*, const char**);
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual int FindParm(const char*);
};
struct Setting { byte pad[108]; int enabled; };
using OptionCallback = int (*)(void*, const char**, void*, int);
using ReadCallback = int (*)(void*, void*, size_t, size_t, int);
extern "C" {
extern int g_ErrorLevel_1634F16A8;
extern bool g_Ready_1634F1695, g_Enabled_1634F1696, g_Request_1634F1693, g_Available_1634F1692;
extern byte g_Option0_1634F1697, g_Option1_1634F1698, g_Option2_1634F1699, g_Option3_1634F169A;
extern bool g_HasCommandLine_167208B0D;
extern CommandLine g_CommandLine_141F07600;
extern Setting* g_Metrics_141871D58;
extern u64 g_Owner_1634F16B0;
void QueryReady_1410A2B60(byte*);
int OnConfig_14032EDE0(void*, const char**, void*, int);
void QueryOption_1410A2EE0(int, OptionCallback, void*);
void QuerySetting_1410A2DA0(int, OptionCallback, void*);
void Prepare_14032C870();
int ReadProgress_1403308D0(void*, void*, size_t, size_t, int);
int RefreshRecords_14032C920(void*, void*, size_t, size_t, int);
int RefreshRecordTable_14032CA20(void*, void*, size_t, size_t, int);
int QueryOffers_1410A3550(u64, const char**, size_t, const char**, size_t, ReadCallback, void*, int, void**);
void SubmitMetric_140234980(const char*, ...);
void QueryRecords_1410A3240(u64, ReadCallback, void*, int, void**);
void QueryTable_1410A34A0(u64, ReadCallback, void*, int, void**);
void Refresh_14034D450();
}
}

// @decomp va=0x140330000 symbol=RefreshOffers_140330000 status=matched name=RefreshOffers subsys=network
extern "C" DECOMP_NOINLINE bool RefreshOffers_140330000()
{
    if (g_ErrorLevel_1634F16A8)
        return false;
    if (!g_Ready_1634F1695)
        return false;
    if (!g_Enabled_1634F1696)
        return false;
    if (g_Request_1634F1693)
    {
        {
            byte available = 0;
            QueryReady_1410A2B60(&available);
            g_Request_1634F1693 = false;
            g_Available_1634F1692 = available != 0;
        }
        if (g_Available_1634F1692)
        {
            QueryOption_1410A2EE0(2, OnConfig_14032EDE0, &g_Option2_1634F1699);
            QueryOption_1410A2EE0(3, OnConfig_14032EDE0, &g_Option3_1634F169A);
            QuerySetting_1410A2DA0(0, OnConfig_14032EDE0, &g_Option0_1634F1697);
            QuerySetting_1410A2DA0(2, OnConfig_14032EDE0, &g_Option1_1634F1698);
            Prepare_14032C870();
            union { const char* offer; void* handle; };
            offer = "Origin.CTY.50.0000081";
            int error = QueryOffers_1410A3550(g_Owner_1634F16B0, &offer, 1, nullptr, 0,
                ReadProgress_1403308D0, nullptr, 10000, nullptr);
            if (error)
            {
                CommandLine* cmd = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
                cmd->FindParm("-noorigin");
                Setting* __restrict metrics = g_Metrics_141871D58;
                g_ErrorLevel_1634F16A8 = error;
                if (metrics->enabled)
                    SubmitMetric_140234980("s_origin.errorLevel.%s.%d:1|c\n", "OriginQueryOffers", error);
            }
            QueryRecords_1410A3240(g_Owner_1634F16B0, RefreshRecords_14032C920, nullptr, 10000, &handle);
            QueryTable_1410A34A0(g_Owner_1634F16B0, RefreshRecordTable_14032CA20, nullptr, 10000, &handle);
            Refresh_14034D450();
        }
    }
    return g_Available_1634F1692;
}
