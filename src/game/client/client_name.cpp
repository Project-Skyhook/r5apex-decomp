#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Info
{
    byte reserved[0x1e8];
    const char* name;
    byte padding[0x10];
    void* owner;
};
struct Client
{
    byte reserved[0x98];
    Info* info;
};
}

// @decomp va=0x140716160 symbol=GetClientName_140716160 status=cleaned name=GetClientName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetClientName_140716160(Client* self)
{
    auto* info = self->info;
    if (!info)
        return "null";
    auto* owner = PointerOps::ThroughSimd(info)->owner;
    if (owner && *PointerOps::ThroughSimd(info)->name)
    {
        return PointerOps::ThroughCarry(owner) ? PointerOps::ThroughSimd(info)->name : "";
    }
    return "null";
}
