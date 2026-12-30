// Return the total bytes released by both memory pools.
#include "tier0/platform.h"

struct MemoryPool {
    u8 pad00[0x40];
    u64 threadId;       // +0x40
    u8 pad48[0x310];
    s64 usedBytes;      // +0x358
    u8 pad360[0x08];
    u32 flags;          // +0x368
    u32 pad36c;
    u8 lock[0x28];      // +0x370
};

extern "C" {
    extern u64 g_CurThreadId_167F4F510;
    extern u64 g_PoolGlobalFlag_167F4F518;
    extern MemoryPool* g_pMemPools_14D40B940[2];
    s32 __cdecl Pool_TryCheck_1404696E0();
    void __fastcall Pool_Lock_1401E2FB0(void* lock);
    void __fastcall Pool_Compact_14046A980(MemoryPool* p);
    void __fastcall Pool_Unlock_1401E30A0(void* lock);
    __declspec(noreturn) void __cdecl Fatal_Thread_1411BEAF0();
}

// @decomp va=0x1404615a0 symbol=CompactPools_1404615A0 status=cleaned name=sub_1404615a0 subsys=engine_core
extern "C" DECOMP_NOINLINE s64 __cdecl CompactPools_1404615A0()
{
    s64 before = 0;
    s64 after = 0;
    for (MemoryPool** slot = g_pMemPools_14D40B940;
         reinterpret_cast<intptr_t>(slot) < reinterpret_cast<intptr_t>(g_pMemPools_14D40B940 + 2); ++slot)
    {
        MemoryPool* pool = *slot;
        if (pool->threadId != g_CurThreadId_167F4F510)
            Fatal_Thread_1411BEAF0();
        before += pool->usedBytes;
        void* lock;
        if (g_PoolGlobalFlag_167F4F518 || !Pool_TryCheck_1404696E0())
        {
            if (!(pool->flags & 2))
            {
                lock = pool->lock;
                goto compact;
            }
        }
        lock = pool->lock;
        Pool_Lock_1401E2FB0(lock);
    compact:
        Pool_Compact_14046A980(pool);
        if (pool->flags & 2)
            Pool_Unlock_1401E30A0(lock);
        MemoryPool* pool2 = *slot;
        if (pool2->threadId != g_CurThreadId_167F4F510)
            Fatal_Thread_1411BEAF0();
        after += pool2->usedBytes;
    }
    return before - after;
}
