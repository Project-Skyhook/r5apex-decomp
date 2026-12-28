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

extern BufferCleanup::Buffer g_buffer_165C56460;

// @decomp va=0x140bca5b0 symbol=Particle_PurgeBuffer_165C56460 status=cleaned name=Particle::PurgeBuffer_165C56460 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PurgeBuffer_165C56460()
{
    BufferCleanup::Purge(g_buffer_165C56460);
}

extern BufferCleanup::Buffer g_buffer_142371A98;

// @decomp va=0x140bcade0 symbol=Particle_PurgeBuffer_142371A98 status=cleaned name=Particle::PurgeBuffer_142371A98 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PurgeBuffer_142371A98()
{
    BufferCleanup::Purge(g_buffer_142371A98);
}

extern BufferCleanup::Buffer g_buffer_142364E80;

// @decomp va=0x140bcae40 symbol=Particle_PurgeBuffer_142364E80 status=cleaned name=Particle::PurgeBuffer_142364E80 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PurgeBuffer_142364E80()
{
    BufferCleanup::Purge(g_buffer_142364E80);
}

extern BufferCleanup::Buffer g_buffer_165DB1580;

// @decomp va=0x140f40620 symbol=Particle_PurgeBuffer_165DB1580 status=cleaned name=Particle::PurgeBuffer_165DB1580 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PurgeBuffer_165DB1580()
{
    BufferCleanup::Purge(g_buffer_165DB1580);
}
