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

extern BufferCleanup::Buffer g_buffer_165C4D0E0;

// @decomp va=0x140c8dc00 symbol=Server_PurgeBuffer_165C4D0E0 status=cleaned name=Server::PurgeBuffer_165C4D0E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C4D0E0()
{
    BufferCleanup::Purge(g_buffer_165C4D0E0);
}

extern BufferCleanup::Buffer g_buffer_165C4D0C0;

// @decomp va=0x140c8e4a0 symbol=Server_PurgeBuffer_165C4D0C0 status=cleaned name=Server::PurgeBuffer_165C4D0C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C4D0C0()
{
    BufferCleanup::Purge(g_buffer_165C4D0C0);
}

extern BufferCleanup::Buffer g_buffer_142391770;

// @decomp va=0x140c8f590 symbol=Server_PurgeBuffer_142391770 status=cleaned name=Server::PurgeBuffer_142391770 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_142391770()
{
    BufferCleanup::Purge(g_buffer_142391770);
}

extern BufferCleanup::Buffer g_buffer_16A31DA58;

// @decomp va=0x140c8f990 symbol=Server_PurgeBuffer_16A31DA58 status=cleaned name=Server::PurgeBuffer_16A31DA58 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_16A31DA58()
{
    BufferCleanup::Purge(g_buffer_16A31DA58);
}

extern BufferCleanup::Buffer g_buffer_165C19898;

// @decomp va=0x140c8fa70 symbol=Server_PurgeBuffer_165C19898 status=cleaned name=Server::PurgeBuffer_165C19898 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C19898()
{
    BufferCleanup::Purge(g_buffer_165C19898);
}

extern BufferCleanup::Buffer g_buffer_1423A2F20;

// @decomp va=0x140d27f60 symbol=Server_PurgeBuffer_1423A2F20 status=cleaned name=Server::PurgeBuffer_1423A2F20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_1423A2F20()
{
    BufferCleanup::Purge(g_buffer_1423A2F20);
}

extern BufferCleanup::Buffer g_buffer_165C4EBD0;

// @decomp va=0x140d27fc0 symbol=Server_PurgeBuffer_165C4EBD0 status=cleaned name=Server::PurgeBuffer_165C4EBD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C4EBD0()
{
    BufferCleanup::Purge(g_buffer_165C4EBD0);
}

extern BufferCleanup::Buffer g_buffer_165C54E00;

// @decomp va=0x140d28020 symbol=Server_PurgeBuffer_165C54E00 status=cleaned name=Server::PurgeBuffer_165C54E00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C54E00()
{
    BufferCleanup::Purge(g_buffer_165C54E00);
}

extern BufferCleanup::Buffer g_buffer_165C4EC08;

// @decomp va=0x140d28080 symbol=Server_PurgeBuffer_165C4EC08 status=cleaned name=Server::PurgeBuffer_165C4EC08 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C4EC08()
{
    BufferCleanup::Purge(g_buffer_165C4EC08);
}

extern BufferCleanup::Buffer g_buffer_165C561A8;

// @decomp va=0x140d874b0 symbol=Server_PurgeBuffer_165C561A8 status=cleaned name=Server::PurgeBuffer_165C561A8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C561A8()
{
    BufferCleanup::Purge(g_buffer_165C561A8);
}

extern BufferCleanup::Buffer g_buffer_165C55A70;

// @decomp va=0x140d87840 symbol=Server_PurgeBuffer_165C55A70 status=cleaned name=Server::PurgeBuffer_165C55A70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C55A70()
{
    BufferCleanup::Purge(g_buffer_165C55A70);
}

extern BufferCleanup::Buffer g_buffer_165C56290;

// @decomp va=0x140d878a0 symbol=Server_PurgeBuffer_165C56290 status=cleaned name=Server::PurgeBuffer_165C56290 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C56290()
{
    BufferCleanup::Purge(g_buffer_165C56290);
}

extern BufferCleanup::Buffer g_buffer_165C55790;

// @decomp va=0x140d87ac0 symbol=Server_PurgeBuffer_165C55790 status=cleaned name=Server::PurgeBuffer_165C55790 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C55790()
{
    BufferCleanup::Purge(g_buffer_165C55790);
}

extern BufferCleanup::Buffer g_buffer_165D2D4C0;

// @decomp va=0x140e7d130 symbol=Server_PurgeBuffer_165D2D4C0 status=cleaned name=Server::PurgeBuffer_165D2D4C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165D2D4C0()
{
    BufferCleanup::Purge(g_buffer_165D2D4C0);
}

extern BufferCleanup::Buffer g_buffer_165D2D160;

// @decomp va=0x140e7d190 symbol=Server_PurgeBuffer_165D2D160 status=cleaned name=Server::PurgeBuffer_165D2D160 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165D2D160()
{
    BufferCleanup::Purge(g_buffer_165D2D160);
}

extern BufferCleanup::Buffer g_buffer_165DAD710;

// @decomp va=0x140e7da90 symbol=Server_PurgeBuffer_165DAD710 status=cleaned name=Server::PurgeBuffer_165DAD710 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165DAD710()
{
    BufferCleanup::Purge(g_buffer_165DAD710);
}

extern BufferCleanup::Buffer g_buffer_1427BC880;

// @decomp va=0x140e7e730 symbol=Server_PurgeBuffer_1427BC880 status=cleaned name=Server::PurgeBuffer_1427BC880 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_1427BC880()
{
    BufferCleanup::Purge(g_buffer_1427BC880);
}

extern BufferCleanup::Buffer g_buffer_165C56440;

// @decomp va=0x140e7e790 symbol=Server_PurgeBuffer_165C56440 status=cleaned name=Server::PurgeBuffer_165C56440 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C56440()
{
    BufferCleanup::Purge(g_buffer_165C56440);
}

extern BufferCleanup::Buffer g_buffer_165C56970;

// @decomp va=0x140e7e8a0 symbol=Server_PurgeBuffer_165C56970 status=cleaned name=Server::PurgeBuffer_165C56970 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C56970()
{
    BufferCleanup::Purge(g_buffer_165C56970);
}

extern BufferCleanup::Buffer g_buffer_165D2CC10;

// @decomp va=0x140e7e900 symbol=Server_PurgeBuffer_165D2CC10 status=cleaned name=Server::PurgeBuffer_165D2CC10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165D2CC10()
{
    BufferCleanup::Purge(g_buffer_165D2CC10);
}

extern BufferCleanup::Buffer g_buffer_165C56A00;

// @decomp va=0x140e7eb90 symbol=Server_PurgeBuffer_165C56A00 status=cleaned name=Server::PurgeBuffer_165C56A00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_PurgeBuffer_165C56A00()
{
    BufferCleanup::Purge(g_buffer_165C56A00);
}
