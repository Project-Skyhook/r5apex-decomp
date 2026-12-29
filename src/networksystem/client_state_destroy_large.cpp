// Source Engine networksystem: CClientState::~CClientState implementation.
#include "tier0/platform.h"

namespace ClientStateShutdown
{
struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    size_t capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = GetAllocator_140462930();
            g_Allocator_14D40B538->vtable[5](g_Allocator_14D40B538, data);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct ClientState
{
    void* vtables[4];
    byte pad[0x18758 - 32];
    byte stream[0x18d38 - 0x18758];
    Storage storage;
    int count;
    byte pad2[0x24588 - 0x18d54];
    byte pending[8];
};

extern "C" void* g_StateTable_141344390[];
extern "C" void* g_ChannelTable_141345100[];
extern "C" void* g_HandlerTable_141344AB8[];
extern "C" void* g_SnapshotTable_141344230[];
extern "C" void* g_BaseHandlerTable_141344880[];
extern "C" void* g_BaseChannelTable_141344D50[];
extern "C" void* g_BaseStateTable_141344920[];

extern "C" void Clear_1402C2F20(void*);
extern "C" void Destroy_1402DA030(void*);
extern "C" void ReleaseStream_140263B00(void*);
extern "C" void ReleaseSnapshots_1402D1400(void*);
}
using namespace ClientStateShutdown;

// @decomp va=0x1402d1a50 symbol=ClientState_Destroy_1402D1A50 status=cleaned name=CClientState::~CClientState subsys=network
extern "C" DECOMP_NOINLINE void ClientState_Destroy_1402D1A50(ClientState* __restrict state)
{
    state->vtables[0] = g_StateTable_141344390;
    state->vtables[1] = g_ChannelTable_141345100;
    state->vtables[2] = g_HandlerTable_141344AB8;
    state->vtables[3] = g_SnapshotTable_141344230;
    Clear_1402C2F20(state->pending);
    Destroy_1402DA030(state->pending);

    state->count = 0;
    state->storage.Purge();
    state->storage.Purge();
    ReleaseStream_140263B00(state->stream);
    ReleaseSnapshots_1402D1400(&state->vtables[3]);
    state->vtables[2] = g_BaseHandlerTable_141344880;
    state->vtables[1] = g_BaseChannelTable_141344D50;
    state->vtables[0] = g_BaseStateTable_141344920;
}
