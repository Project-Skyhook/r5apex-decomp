#include "tier0/platform.h"
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int Precache_140CFDCC0(const char*);

// @decomp va=0x140c45fa0 symbol=PrecacheModel_140C45FA0 status=matched name=sub_140c45fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheModel_140C45FA0(const char* name)
{
    if (!name || !name[0])
    {
        Error_1408DDB70("Empty model name.\n");
        return;
    }
    if (!Precache_140CFDCC0(name))
        Error_1408DDB70("Couldn't precache '%s'.\n", name);
}
