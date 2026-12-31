#include "tier0/platform.h"
#include <intrin.h>
#include <atomic>

namespace TelemetryFlush
{

struct Client
{
    u8 pad00[0x08];
    s32 mode; // +0x08
};

struct Record4
{
    void* a;
    void* b;
    void* c;
    void* d;
};

struct QueueSlot
{
    u8 pad00[0x20];
    u8 field20[0x158];
    u8 field178[0x08];
    u8 field180[0x80];
};
static_assert(sizeof(QueueSlot) == 0x200, "QueueSlot size");

extern "C"
{
    extern Client* g_pClient_14B377700;
    extern s32 g_ClientIdA_14B3776F8;
    extern s32 g_ClientIdB_14B377738;
    extern void (*g_pfnReportA_14B377710)(s32, void*);
    extern void (*g_pfnReport4_14B377708)(Record4*);
    extern void (*g_pfnReportB_14B377718)(s32, void*);
    extern void (*g_pfnReportC_14B377720)(void*);
    extern void (*g_pfnReportD_14B377728)(void*);
    extern void (*g_pfnReportSlot_14B377730)(Record4*);

    extern volatile char g_DirtyA_15FA44B51;
    extern volatile char g_DirtyB_15FA44BB9;
    extern volatile char g_DirtyC_15FA44BB8;
    extern volatile char g_DirtyD_15FA44B53;
    extern volatile char g_DirtyE_15FA44B52;

    extern u8 g_DataA_1662C9A00[];
    extern u8 g_Data4_0_1662C9700[];
    extern u8 g_Data4_1_1662C9720[];
    extern u8 g_Data4_2_1662C9878[];
    extern u8 g_Data4_3_1662C9880[];
    extern u8 g_DataB_1662C9B00[];
    extern u8 g_DataC_1662C9900[];
    extern u8 g_DataD_1662C9C00[];

    extern u8 g_Mutex_15FA44C20[];
    extern QueueSlot g_Queue_15FA44C70[8];
    extern volatile long g_QueueRead_15FA45C74;
    extern std::atomic<long> g_QueueCount_15FA45C78;

    s32 Mtx_lock_141159080(void*);
    s32 Mtx_unlock_1411590E0(void*);
    void ThrowCError_141158BA8(s32);
}

static FORCEINLINE void Lock()
{
    s32 err = Mtx_lock_141159080(g_Mutex_15FA44C20);
    if (err)
        ThrowCError_141158BA8(err);
}

static FORCEINLINE void Unlock()
{
    s32 err = Mtx_unlock_1411590E0(g_Mutex_15FA44C20);
    if (err)
        ThrowCError_141158BA8(err);
}

static FORCEINLINE void FlushA(char dirty)
{
    Lock();
    if (dirty && g_pfnReportA_14B377710)
        g_pfnReportA_14B377710(g_ClientIdA_14B3776F8, g_DataA_1662C9A00);
    Unlock();
}

} // namespace TelemetryFlush

using namespace TelemetryFlush;

// @decomp va=0x1401f0b90 symbol=Telemetry_Flush_1401F0B90 status=cleaned name=sub_1401f0b90 subsys=engine_core
extern "C" DECOMP_NOINLINE void Telemetry_Flush_1401F0B90()
{
    if (!g_pClient_14B377700)
        return;

    char dirtyA = _InterlockedExchange8(&g_DirtyA_15FA44B51, 0);
    s32 mode = g_pClient_14B377700->mode;
    if (mode == 3)
        FlushA(dirtyA);

    if (_InterlockedExchange8(&g_DirtyB_15FA44BB9, 0))
    {
        Lock();
        if (g_pfnReport4_14B377708)
        {
            Record4 rec;
            rec.a = g_Data4_0_1662C9700;
            rec.b = g_Data4_1_1662C9720;
            rec.c = g_Data4_2_1662C9878;
            rec.d = g_Data4_3_1662C9880;
            g_pfnReport4_14B377708(&rec);
        }
        Unlock();
    }

    if (_InterlockedExchange8(&g_DirtyC_15FA44BB8, 0))
    {
        Lock();
        if (g_pfnReportB_14B377718)
            g_pfnReportB_14B377718(g_ClientIdB_14B377738, g_DataB_1662C9B00);
        Unlock();
    }

    if (_InterlockedExchange8(&g_DirtyD_15FA44B53, 0))
    {
        Lock();
        if (g_pfnReportC_14B377720)
            g_pfnReportC_14B377720(g_DataC_1662C9900);
        Unlock();
    }

    if (_InterlockedExchange8(&g_DirtyE_15FA44B52, 0))
    {
        Lock();
        if (g_pfnReportD_14B377728)
            g_pfnReportD_14B377728(g_DataD_1662C9C00);
        Unlock();
    }

    while (g_QueueCount_15FA45C78.load(std::memory_order_acquire))
    {
        u32 idx = static_cast<u32>(_InterlockedExchangeAdd(&g_QueueRead_15FA45C74, 1)) & 7u;
        QueueSlot* slot = &g_Queue_15FA44C70[idx];
        Lock();
        if (g_pfnReportSlot_14B377730)
        {
            Record4 rec;
            rec.a = slot;
            rec.b = slot->field20;
            rec.c = slot->field178;
            rec.d = slot->field180;
            g_pfnReportSlot_14B377730(&rec);
        }
        Unlock();
        g_QueueCount_15FA45C78.fetch_add(-1, std::memory_order_seq_cst);
    }

    if (mode != 3)
        FlushA(dirtyA);
}
