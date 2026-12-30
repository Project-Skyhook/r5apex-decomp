// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Service
{
    struct Methods
    {
        void* pad00[14];
        void (*Set)(Service*, const char*);
    }* methods;
};
struct Community { int id; byte reserved[0x4b4]; };
extern "C" Community* g_Current_141845ED8;
extern "C" Community g_Communities_141845EE0[];
extern "C" volatile int g_Updated_141845E68;
extern "C" volatile int g_Selected_141845ED0;
extern "C" Service* volatile g_Service_141739228;
}

// @decomp va=0x140200a70 symbol=Engine_SelectCommunity status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_SelectCommunity(void*, int id)
{
    if (g_Current_141845ED8 && g_Current_141845ED8->id == id)
        return true;
    for (u32 i = 0; i < 1; ++i)
    {
        auto& item = g_Communities_141845EE0[i];
        if (item.id == id)
        {
            auto* service = g_Service_141739228;
            g_Updated_141845E68 = 0;
            g_Selected_141845ED0 = static_cast<volatile Community&>(item).id;
            service->methods->Set(service, "");
            return true;
        }
    }
    return false;
}
