#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
extern "C" void operator_delete_sized(void*, size_t);

struct Storage
{
    void* data;
    ptrdiff_t capacity, grow;
    int size;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            IMemAlloc* allocator = g_pMemAlloc_14D40B538;
            void* allocation = data;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                allocation = data;
                g_pMemAlloc_14D40B538 = allocator;
            }
            allocator->FreeImpl(allocation);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct NetConsoleList2da
{
    void* callbacks;
    Storage connections;
};

struct NetConsoleMgr
{
    void* methods;
    NetConsoleList2da manager;
    size_t socket;
    byte pad[0x138];
};

static_assert(sizeof(NetConsoleMgr) == 0x170, "Network console manager size");

extern "C" void* g_NetConsoleMethods_14132C008[];
extern "C" __declspec(dllimport) int __stdcall closesocket(size_t);
extern "C" void NetConsole_ClearItems(NetConsoleList2da*);
}

// @decomp va=0x14022f0d0 symbol=DestroyNetConsoleMgr_14022F0D0 status=cleaned name=CNetConsoleMgr_DeletingDestructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* DestroyNetConsoleMgr_14022F0D0(NetConsoleMgr* __restrict self, unsigned flags)
{
    auto* selfRef = PointerOps::ThroughCarry(self);
    self->methods = g_NetConsoleMethods_14132C008;
    if (self->socket != size_t(-1))
    {
        closesocket(self->socket);
        self->socket = size_t(-1);
    }
    NetConsole_ClearItems(&self->manager);
    self->manager.connections.size = 0;
    selfRef->manager.connections.Purge();
    selfRef->manager.connections.Purge();
    if (flags & 1)
        operator_delete_sized(selfRef, sizeof(NetConsoleMgr));
    return self;
}
