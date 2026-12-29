// Server CTempEntsSystem suppression toggle handler.
#include "tier0/platform.h"

namespace TempRecipients
{
struct Filter;
struct Methods { void* reserved[4]; int (*count)(Filter*); };
struct Filter { Methods* methods; u8 reserved[0x29]; bool ignore; };
struct System { u8 reserved[0x18]; void* excluded; int reserved2; int depth; };
extern "C" void RemoveRecipients_140E01610(Filter*, void*);
}
using namespace TempRecipients;

// @decomp va=0x140e109d0 symbol=TempEnts_Suppress_140E109D0 status=cleaned name=CTempEntsSystem::TempEnts_Suppress subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TempEnts_Suppress_140E109D0(System* system, Filter* filter)
{
    if (system->depth <= 0 && system->excluded)
    {
        if (!filter->ignore)
            RemoveRecipients_140E01610(filter, system->excluded);
        if (filter->methods->count(filter) == 0)
            return true;
    }
    return false;
}
