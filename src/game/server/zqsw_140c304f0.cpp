// Server: activates an entity using the server globals context.
#include "tier0/platform.h"
#include <intrin.h>
namespace {
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* globals_14D4EC368;
extern "C" void Activate_140CFAA40(void*);
extern "C" void Finish_140D649B0(void*);
}

// @decomp va=0x140c304f0 symbol=Activate_140C304F0 status=cleaned name=Activate subsys=server_and_world
extern "C" DECOMP_NOINLINE void Activate_140C304F0(byte* entity)
{
    Activate_140CFAA40(entity);
    _InterlockedAnd16(globals_14D4EC368->flags + 32 + *reinterpret_cast<short*>(entity + 0x58), -33);
    Finish_140D649B0(entity);
}
