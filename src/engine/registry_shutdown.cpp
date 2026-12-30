#include "tier0/platform.h"

extern "C" __declspec(dllimport) long RegCloseKey(void*);

namespace
{
struct Registry { void* methods; bool open; void* key; };
}

// @decomp va=0x140336780 symbol=Registry_Shutdown_140336780 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Registry_Shutdown_140336780(Registry* self)
{
    if (self->open)
    {
        self->open = false;
        RegCloseKey(self->key);
    }
}
