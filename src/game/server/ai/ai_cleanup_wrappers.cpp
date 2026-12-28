// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace BufferCleanup
{
// CUtlMemory uses a negative grow size for externally owned storage.
struct Buffer
{
    void* data;
    u64 allocationCount;
    s64 growSize;
};

struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* data) = 0;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern IMemAlloc* CreateGlobalMemAlloc(); // 0x140462930

static FORCEINLINE void Purge(Buffer& buffer)
{
    if (buffer.growSize < 0)
        return;

    if (buffer.data)
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(buffer.data);
        buffer.data = nullptr;
    }
    buffer.allocationCount = 0;
}
}

extern BufferCleanup::Buffer g_buffer_165DB0250;

// @decomp va=0x140f3fce0 symbol=Ai_PurgeBuffer_165DB0250 status=cleaned name=Ai::PurgeBuffer_165DB0250 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_PurgeBuffer_165DB0250()
{
    BufferCleanup::Purge(g_buffer_165DB0250);
}

extern BufferCleanup::Buffer g_buffer_165DB18D0;

// @decomp va=0x140f3fd40 symbol=Ai_PurgeBuffer_165DB18D0 status=cleaned name=Ai::PurgeBuffer_165DB18D0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_PurgeBuffer_165DB18D0()
{
    BufferCleanup::Purge(g_buffer_165DB18D0);
}

extern BufferCleanup::Buffer g_buffer_165DAD7F0;

// @decomp va=0x140f3fda0 symbol=Ai_PurgeBuffer_165DAD7F0 status=cleaned name=Ai::PurgeBuffer_165DAD7F0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_PurgeBuffer_165DAD7F0()
{
    BufferCleanup::Purge(g_buffer_165DAD7F0);
}

extern BufferCleanup::Buffer g_buffer_165DB16F8;

// @decomp va=0x140f3fe00 symbol=Ai_PurgeBuffer_165DB16F8 status=cleaned name=Ai::PurgeBuffer_165DB16F8 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_PurgeBuffer_165DB16F8()
{
    BufferCleanup::Purge(g_buffer_165DB16F8);
}

extern BufferCleanup::Buffer g_buffer_165DB00D8;

// @decomp va=0x140f3fe60 symbol=Ai_PurgeBuffer_165DB00D8 status=cleaned name=Ai::PurgeBuffer_165DB00D8 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_PurgeBuffer_165DB00D8()
{
    BufferCleanup::Purge(g_buffer_165DB00D8);
}

extern BufferCleanup::Buffer g_buffer_14287A2D0;

// @decomp va=0x140f3ff70 symbol=Ai_PurgeBuffer_14287A2D0 status=cleaned name=Ai::PurgeBuffer_14287A2D0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_PurgeBuffer_14287A2D0()
{
    BufferCleanup::Purge(g_buffer_14287A2D0);
}

extern BufferCleanup::Buffer g_buffer_165DB1718;

// @decomp va=0x140f3ffd0 symbol=Ai_PurgeBuffer_165DB1718 status=cleaned name=Ai::PurgeBuffer_165DB1718 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_PurgeBuffer_165DB1718()
{
    BufferCleanup::Purge(g_buffer_165DB1718);
}
