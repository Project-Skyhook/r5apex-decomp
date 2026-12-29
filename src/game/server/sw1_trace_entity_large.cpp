// Server trace entity.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};

struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Sweep(void*, Vector*, Vector*, int, void*, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" bool TraceCollision_140C41F70(byte*, Vector*, Vector*, int, void*, Trace*);
extern "C" void CopyTrace_140220BF0(Trace*, const Trace*);
}

// @decomp va=0x140c423a0 symbol=TraceEntity_140C423A0 status=cleaned name=TraceEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void TraceEntity_140C423A0(byte* entity, Vector* start, Vector* end,
    int mask, void* filter, Trace* result)
{
    if (!TraceCollision_140C41F70(entity, start, end, mask, filter, result))
    {
        Trace trace;
        g_EngineTrace_14D4EC380->Sweep(*reinterpret_cast<void**>(entity + 0x10), start, end, mask, filter, &trace);
        CopyTrace_140220BF0(result, &trace);
    }
}
