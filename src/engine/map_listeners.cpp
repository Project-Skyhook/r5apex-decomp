#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

namespace
{
struct Listener
{
    struct Methods
    {
        void* reserved[22];
        void (*Reset)(Listener*);
    }* methods;
};

struct ListenerContainer
{
    byte reserved0[0x18];
    Listener** listeners;
    byte reserved1[0x10];
    int count;
};

extern "C" Listener** g_HostListeners_14173EAE8;
extern "C" int g_HostListenerCount_14173EB00;
extern "C" ListenerContainer* g_ClientListeners_14180A3D0;
}

// @decomp va=0x14023d610 symbol=ResetMapListeners_14023D610 status=cleaned name=ResetMapListeners subsys=engine_core
extern "C" DECOMP_NOINLINE void ResetMapListeners_14023D610()
{
    int i = 0;
    if (g_HostListenerCount_14173EB00 > IndexOps::ThroughSimd(i))
    {
        do
        {
            Listener* listener = PointerOps::ThroughSimd(g_HostListeners_14173EAE8[i]);
            listener->methods->Reset(listener);
        } while (++i < g_HostListenerCount_14173EB00);
    }
    ListenerContainer* container = PointerOps::ThroughCarry(g_ClientListeners_14180A3D0);
    if (container)
    {
        for (int i = 0; i < container->count; ++i)
        {
            Listener* listener = container->listeners[i];
            listener->methods->Reset(listener);
        }
    }
}
