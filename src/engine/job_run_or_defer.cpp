#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct JTJobSlot
{
    void* next;       // 0x00
    void* fn;         // 0x08
    u8 type;          // 0x10
    u8 flags;         // 0x11
    u8 pad12[0xe];    // 0x12
    u64 gen;          // 0x20
    u8 pad28[0x18];   // 0x28
};
static_assert(sizeof(JTJobSlot) == 0x40, "JTJobSlot");

struct JTJobType
{
    void (*fn)(void*, void*, u32); // 0x00
    u8 pad08[0x2c];                // 0x08
    u8 redirectType;               // 0x34
    u8 pad35[0x4b];                // 0x35
};
static_assert(sizeof(JTJobType) == 0x80, "JTJobType");

extern "C" JTJobSlot g_jtJobSlots_167EE3E00[];
extern "C" JTJobType g_jtJobTypes_167EE1E00[];

extern "C" {
    void JT_JobStart_14045B430(u32 type);
    void JT_JobEnd_14045B310(u32 handle, JTJobSlot* slot);
    bool JT_JobShouldDefer_14045A8A0(JTJobSlot* slot, u32 handle);
    void JT_JobPushDeferred_14045B5E0(void* ctx, void* list, u8 type, u32 handle);
}

}

// @decomp va=0x14045b960 symbol=JT_RunOrDeferJob status=cleaned name=JT_RunOrDeferJob subsys=engine_core
extern "C" DECOMP_NOINLINE void JT_RunOrDeferJob(void* ctx, void* list, u32 slotIdx)
{
    JTJobSlot* slot = &g_jtJobSlots_167EE3E00[slotIdx];
    u32 handle = ((u32)(slot->gen >> 32) & 0xfffff000u) | slotIdx | 0x3000u;
    if (!slot->flags)
    {
        auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
        u32 type = slot->type;
        _ReadBarrier();
        u64 off = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0xc));
        u64 block = slots[0];
        u32* tlsHandle = reinterpret_cast<u32*>(off + block);
        u32 prev = *tlsHandle;
        *tlsHandle = handle;
        JT_JobStart_14045B430(type);
        JTJobType* jt = &g_jtJobTypes_167EE1E00[slot->type];
        if (jt->redirectType)
        {
            slot->flags |= 0x80;
            slot->type = jt->redirectType;
        }
        jt->fn(slot->fn, slot->next, 1);
        JT_JobEnd_14045B310(handle, slot);
        *tlsHandle = prev;
    }
    else if (JT_JobShouldDefer_14045A8A0(slot, handle))
    {
        JT_JobPushDeferred_14045B5E0(ctx, list, slot->type, handle);
    }
}
