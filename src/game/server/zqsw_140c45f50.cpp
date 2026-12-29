// Server: precaches a named weapon with empty/failure warnings.
#include "tier0/platform.h"
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" bool Precache_140E390F0(const char*);

// @decomp va=0x140c45f50 symbol=PrecacheWeapon_140C45F50 status=cleaned name=PrecacheWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheWeapon_140C45F50(const char* name)
{
    if (!name || !name[0])
    {
        Error_1408DDB70("Null weapon name\n");
        return;
    }
    if (!Precache_140E390F0(name))
        Error_1408DDB70("Couldn't precache '%s'.\n", name);
}
