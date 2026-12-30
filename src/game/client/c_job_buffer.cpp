// @decomp-ltcg
#include "tier0/platform.h"

extern "C" u32 g_JobHandle_14D423B28;
extern "C" u8 g_Jobs_167EE3E00[];

struct JobBuffer
{
    u64 entries[8192];
    u32 count;
};
extern "C" JobBuffer* g_Source_1417205A0;
extern "C" JobBuffer* g_Destination_14171FCF8;
extern "C" void Memmove_14119E100(void* dst, const void* src, size_t size);
extern "C" void Submit_14045B310(u32 id, void* buf);
extern "C" void Wait_14045BF20(u32 id, s32 zero, s64 negOne);

// @decomp va=0x1407303a0 symbol=FlushJobBuffer_1407303A0 status=cleaned name=FlushJobBuffer subsys=client_entities
extern "C" DECOMP_NOINLINE void FlushJobBuffer_1407303A0(u8* self)
{
    if (!self[0x6D])
        return;
    Submit_14045B310(g_JobHandle_14D423B28, g_Jobs_167EE3E00 + static_cast<size_t>(g_JobHandle_14D423B28 & 0xFFF) * 0x40);
    Wait_14045BF20(g_JobHandle_14D423B28, 0, -1);
    self[0x6D] = 0;
    g_JobHandle_14D423B28 = 0;
    JobBuffer* src = g_Source_1417205A0;
    JobBuffer* dst = g_Destination_14171FCF8;
    u32 count = src->count;
    Memmove_14119E100(dst->entries, src->entries, static_cast<size_t>(count) * 8);
    dst->count = src->count;
    src->count = 0;
}
