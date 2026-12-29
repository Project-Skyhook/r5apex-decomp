// Source Engine engine: CVRenderView::GetActiveClientStatus implementation.
#include "tier0/platform.h"

namespace
{
struct ClientSlot
{
    struct Methods
    {
        void* reserved[5];
        int (*GetActiveSlot)(ClientSlot*);
    }* methods;
    byte reserved[0x169];
    bool enabled;
    byte state;
    int status;
    int clientId;
    byte tail[0x34a28 - 0x17c];
};
extern "C" ClientSlot g_ClientSlots_14180A080[];
}

// @decomp va=0x140286750 symbol=GetActiveClientStatus_140286750 status=cleaned name=CVRenderView::GetActiveClientStatus subsys=engine_core
extern "C" DECOMP_NOINLINE bool GetActiveClientStatus_140286750(void*, int* status)
{
    const s64 index = g_ClientSlots_14180A080->methods->GetActiveSlot(g_ClientSlots_14180A080);
    if (!g_ClientSlots_14180A080[index].enabled)
        return false;
    if (status)
        *status = g_ClientSlots_14180A080[index].status;
    return true;
}
