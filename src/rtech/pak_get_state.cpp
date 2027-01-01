// @decomp-flags /GA /d2SSAOptimizer-
// @decomp-remove-flags /GT
#include "rtech/pak_request.h"
#include "tier0/index_bits.h"
#include "tier0/job_tls.h"

using namespace PakRequests;

extern "C" void UnloadPak_140441ED0(unsigned);
extern "C" void WaitForRequest_1404418A0(unsigned);

// @decomp va=0x140441a50 symbol=Pak_GetState_140441A50 status=cleaned name=Pak_GetState subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int Pak_GetState_140441A50(unsigned handle)
{
    const Request& request = g_Requests_167D40B70[handle & 511];
    if (request.handle != handle)
        return 14;

    const int state = request.status;
    if (IndexOps::ThroughSimd(state) == 13)
    {
        UnloadPak_140441ED0(handle);
        WaitForRequest_1404418A0(handle);
        return state;
    }

    if (state != 9 && (g_Pending_167ED7BC0 || g_Read_167ED7C6C != g_Write_167ED7C6E))
    {
        if (!g_LockHeld_167208B0C)
        {
            TryLock_14045C0A0(&g_RenderLock_167ED7BE0);
            g_LockHeld_167208B0C = true;
        }

        const unsigned thread = IndexOps::ThroughCarry(g_JobThreadIndex);
        if ((g_RenderLock_167ED7BE0 & 0x3F) != thread)
            return state;

        Update_140441220();
        g_LockHeld_167208B0C = false;
        ReleaseLock();
    }
    return state;
}
