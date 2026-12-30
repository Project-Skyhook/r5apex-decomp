// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct TraceFilter
{
    void** vtable;
    u8 pad[0x480 - 8];
    u32 flags;

    bool Check()
    {
        return reinterpret_cast<bool (*)(TraceFilter*)>(vtable[0x198 / 8])(this);
    }
};

struct TraceQuery
{
    u8 pad[0x5C];
    bool checkHit;
};

struct TraceResult
{
    u8 pad[0x30];
    float fraction;
    u8 reserved[4];
    bool allSolid, startSolid;
};
}

// @decomp va=0x1405f92f0 symbol=ClientTrace_CheckFilter status=cleaned name=ClientTrace_CheckFilter subsys=client_entities
extern "C" bool ClientTrace_CheckFilter(TraceFilter* self, const TraceQuery* query, void*, const TraceResult* trace)
{
    if (query->checkHit)
    {
        if (!(self->flags & 1))
            return false;
        if (self->Check() && !(trace->fraction < 1.0f || trace->allSolid || trace->startSolid))
            return false;
    }
    else
    {
        if (!(static_cast<u8>(self->flags >> 1) & 1))
            return false;
        self->Check();
    }
    return true;
}
