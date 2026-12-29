// Material system: checks material proxy entries.
#include "tier0/platform.h"

namespace
{
struct Material
{
    u8 reserved[0x26];
    u8 state;
    u8 padding[9];
    unsigned count;
    int reservedCount;
    void* parameters;
    u8 reserved40[24];
    void** proxies;
};

extern "C" bool LoadVars_1403AD7E0(Material*, void*, void*, void*);

static FORCEINLINE void Prepare(Material* self)
{
    if (!(self->state & 0x18))
        LoadVars_1403AD7E0(self, nullptr, nullptr, nullptr);
}
}

// @decomp va=0x1403aecc0 symbol=Material_CheckProxies status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_CheckProxies(Material* self)
{
    Prepare(self);
    for (unsigned i = 0; i < self->count; ++i)
    {
        using Query = bool (*)(void*);
        void* proxy = self->proxies[i];
        if ((*static_cast<Query**>(proxy))[4](proxy))
            return true;
    }
    return false;
}
