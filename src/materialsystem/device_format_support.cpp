#include "tier0/platform.h"

namespace
{
struct Device
{
    struct Methods
    {
        void* slots[29];
        int (*CheckFormatSupport)(Device*, u32, u32*);
        void* pad[7];
        u32 (*GetFeatureLevel)(Device*);
    }* methods;
};

struct Capabilities
{
    void* methods;
    u32 flags;
};

extern "C" Device* g_Device_14D3F7F08;

static FORCEINLINE void Query(u32 format, u32* flags)
{
    g_Device_14D3F7F08->methods->CheckFormatSupport(g_Device_14D3F7F08, format, flags);
}
}

// @decomp va=0x140416980 symbol=Render_QueryFormatSupport_140416980 status=cleaned name=Render_QueryFormatSupport subsys=rendering
extern "C" DECOMP_NOINLINE void Render_QueryFormatSupport_140416980(Capabilities* caps)
{
    if ((caps->flags & 1) || !g_Device_14D3F7F08)
        return;
    caps->flags |= 1;

    u32 level = 2;
    if (g_Device_14D3F7F08->methods->GetFeatureLevel(g_Device_14D3F7F08) < 0xb000)
    {
        level = 1;
        caps->flags &= ~16u;
    }
    else
        caps->flags |= 16;

    u32 support;
    Query(42, &support);
    if (level == 2 && (support & 0x2004000) != 0x2004000)
        level = 1;
    if (level == 1 && !(support & 0x4000))
        level = 0;
    caps->flags = (caps->flags & ~0x60u) | (level << 5);

    if (!(caps->flags & 16))
        caps->flags &= ~4u;
    else
    {
        Query(57, &support);
        if (!(support & 0x2000000))
            caps->flags &= ~4u;
        else
            caps->flags |= 4;
        if (caps->flags & 4)
        {
            Query(41, &support);
            if (!(support & 0x2000000))
                caps->flags &= ~4u;
        }
    }

    Query(16, &support);
    if ((support & 0x2004000) != 0x2004000)
        caps->flags &= ~8u;
    else
        caps->flags |= 8;
}
