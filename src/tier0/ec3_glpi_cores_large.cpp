// Source Engine tier0: GlpiImpl::vfunc_3 (Glpi_CountCores) implementation.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace
{
struct GlpiImpl
{
    void** vtable;
    SYSTEM_LOGICAL_PROCESSOR_INFORMATION* records;
    DWORD count;
};
}

// @decomp va=0x140463d80 symbol=Glpi_CountCores status=cleaned name=GlpiImpl::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned Glpi_CountCores(const GlpiImpl* self)
{
    unsigned cores = 0;
    for (DWORD i = 0; i < self->count; ++i)
    {
        if (self->records[i].Relationship == RelationProcessorCore)
            ++cores;
    }
    return cores;
}
