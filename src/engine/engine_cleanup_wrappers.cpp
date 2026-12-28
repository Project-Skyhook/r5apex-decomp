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

extern BufferCleanup::Buffer g_buffer_14172DDC0;

// @decomp va=0x1401e0310 symbol=Engine_PurgeBuffer_14172DDC0 status=cleaned name=Engine::PurgeBuffer_14172DDC0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_14172DDC0()
{
    BufferCleanup::Purge(g_buffer_14172DDC0);
}

extern BufferCleanup::Buffer g_buffer_15FA44B60;

// @decomp va=0x1401e2f30 symbol=Engine_PurgeBuffer_15FA44B60 status=cleaned name=Engine::PurgeBuffer_15FA44B60 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_15FA44B60()
{
    BufferCleanup::Purge(g_buffer_15FA44B60);
}

extern BufferCleanup::Buffer g_buffer_15FA44C00;

// @decomp va=0x1401ee7d0 symbol=Engine_PurgeBuffer_15FA44C00 status=cleaned name=Engine::PurgeBuffer_15FA44C00 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_15FA44C00()
{
    BufferCleanup::Purge(g_buffer_15FA44C00);
}

extern BufferCleanup::Buffer g_buffer_1417314F0;

// @decomp va=0x140223650 symbol=Engine_PurgeBuffer_1417314F0 status=cleaned name=Engine::PurgeBuffer_1417314F0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_1417314F0()
{
    BufferCleanup::Purge(g_buffer_1417314F0);
}

extern BufferCleanup::Buffer g_buffer_16066FAA0;

// @decomp va=0x140223b90 symbol=Engine_PurgeBuffer_16066FAA0 status=cleaned name=Engine::PurgeBuffer_16066FAA0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_16066FAA0()
{
    BufferCleanup::Purge(g_buffer_16066FAA0);
}

extern BufferCleanup::Buffer g_buffer_141730E50;

// @decomp va=0x140224930 symbol=Engine_PurgeBuffer_141730E50 status=cleaned name=Engine::PurgeBuffer_141730E50 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_141730E50()
{
    BufferCleanup::Purge(g_buffer_141730E50);
}

extern BufferCleanup::Buffer g_buffer_141732E70;

// @decomp va=0x140224be0 symbol=Engine_PurgeBuffer_141732E70 status=cleaned name=Engine::PurgeBuffer_141732E70 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_141732E70()
{
    BufferCleanup::Purge(g_buffer_141732E70);
}

extern BufferCleanup::Buffer g_buffer_141732650;

// @decomp va=0x140224f60 symbol=Engine_PurgeBuffer_141732650 status=cleaned name=Engine::PurgeBuffer_141732650 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_141732650()
{
    BufferCleanup::Purge(g_buffer_141732650);
}

extern BufferCleanup::Buffer g_buffer_160676EA0;

// @decomp va=0x14026b900 symbol=Engine_PurgeBuffer_160676EA0 status=cleaned name=Engine::PurgeBuffer_160676EA0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_160676EA0()
{
    BufferCleanup::Purge(g_buffer_160676EA0);
}

extern BufferCleanup::Buffer g_buffer_160697CA8;

// @decomp va=0x14026b960 symbol=Engine_PurgeBuffer_160697CA8 status=cleaned name=Engine::PurgeBuffer_160697CA8 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_160697CA8()
{
    BufferCleanup::Purge(g_buffer_160697CA8);
}

extern BufferCleanup::Buffer g_buffer_160695908;

// @decomp va=0x14026c020 symbol=Engine_PurgeBuffer_160695908 status=cleaned name=Engine::PurgeBuffer_160695908 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_160695908()
{
    BufferCleanup::Purge(g_buffer_160695908);
}

extern BufferCleanup::Buffer g_buffer_160697C88;

// @decomp va=0x14026c080 symbol=Engine_PurgeBuffer_160697C88 status=cleaned name=Engine::PurgeBuffer_160697C88 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_160697C88()
{
    BufferCleanup::Purge(g_buffer_160697C88);
}

extern BufferCleanup::Buffer g_buffer_160697C40;

// @decomp va=0x14026c2f0 symbol=Engine_PurgeBuffer_160697C40 status=cleaned name=Engine::PurgeBuffer_160697C40 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_160697C40()
{
    BufferCleanup::Purge(g_buffer_160697C40);
}

extern BufferCleanup::Buffer g_buffer_160686880;

// @decomp va=0x14026c350 symbol=Engine_PurgeBuffer_160686880 status=cleaned name=Engine::PurgeBuffer_160686880 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_160686880()
{
    BufferCleanup::Purge(g_buffer_160686880);
}

extern BufferCleanup::Buffer g_buffer_160676E70;

// @decomp va=0x14026c5f0 symbol=Engine_PurgeBuffer_160676E70 status=cleaned name=Engine::PurgeBuffer_160676E70 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_160676E70()
{
    BufferCleanup::Purge(g_buffer_160676E70);
}

extern BufferCleanup::Buffer g_buffer_16069BD00;

// @decomp va=0x14029f560 symbol=Engine_PurgeBuffer_16069BD00 status=cleaned name=Engine::PurgeBuffer_16069BD00 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_16069BD00()
{
    BufferCleanup::Purge(g_buffer_16069BD00);
}

extern BufferCleanup::Buffer g_buffer_16069FB10;

// @decomp va=0x14029f5c0 symbol=Engine_PurgeBuffer_16069FB10 status=cleaned name=Engine::PurgeBuffer_16069FB10 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_16069FB10()
{
    BufferCleanup::Purge(g_buffer_16069FB10);
}

extern BufferCleanup::Buffer g_buffer_16069BD20;

// @decomp va=0x1402a0f00 symbol=Engine_PurgeBuffer_16069BD20 status=cleaned name=Engine::PurgeBuffer_16069BD20 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_PurgeBuffer_16069BD20()
{
    BufferCleanup::Purge(g_buffer_16069BD20);
}
