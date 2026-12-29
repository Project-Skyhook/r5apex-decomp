// Source Engine game/shared: StartCustomActivityByName implementation.
#include "tier0/platform.h"

extern "C" void Error_1408DDB70(const char*, ...);
namespace
{
struct Activity
{
    int id;
    int flags;
};
}

extern "C" byte g_ActivityTable_1657895E0[];
extern "C" Activity* g_Activities_1657892E8;
extern "C" int LookupActivity_140C95E10(void*, const char*);
extern "C" bool StartActivity_141000480(void*, int, byte);

// @decomp va=0x141000a10 symbol=StartCustomActivityByName_141000A10 status=cleaned name=StartCustomActivityByName subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool StartCustomActivityByName_141000A10(void* self, const char* name, int flags)
{
    int index = LookupActivity_140C95E10(g_ActivityTable_1657895E0, name);
    Activity* activity = index < 0 ? nullptr : &g_Activities_1657892E8[index];
    if (!activity || activity->id == -1)
    {
        Error_1408DDB70("Invalid activity: %s\n", name);
        return false;
    }
    if ((flags & 0x3f) != flags)
    {
        Error_1408DDB70("Invalid weapon custom activity flags %d. Only accepts WCAF_% values.", flags);
        return false;
    }
    return StartActivity_141000480(self, activity->id, byte(flags));
}
