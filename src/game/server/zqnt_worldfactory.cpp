#include <intrin.h>
#include "tier0/platform.h"

namespace WorldFactory
{
using Word = unsigned __int64;
struct CopyData { Word id; unsigned size; const void* data; };
extern "C" __declspec(dllimport) void* FindWindowA(const char*, const char*);
extern "C" __declspec(dllimport) __int64 SendMessageA(void*, unsigned, Word, __int64);

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern Allocator* allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = GetAllocator_140462930();
    return allocator_14D40B538;
}

struct Base { void* table; byte pad[0x38]; };
struct Networkable { void* methods; };
struct World : Base, Networkable { byte fields[0xc90 - 0x48]; };
extern void* Clear_14119FFD0(void*, int, size_t);
extern World* Construct_140E560D0(void*);
extern bool Init_140CE4CD0(World*, const char*);
extern void* worldTable_14154FEE0[];
extern int state_165C56478;
struct Server { byte pad[0x8021]; bool active; };
extern Server* server_141724338;
extern void Shutdown_140BCA5B0();
extern World* world_14D4ECEF8;
extern void* networks_14D4ECF00[5];
extern void DestroyNetwork_140F44320(void*);
extern void BaseDtor_140CE49C0(World*);

static FORCEINLINE void Destroy(World* entity)
{
    entity->table = worldTable_14154FEE0;
    void* wnd = FindWindowA("Worldcraft_ShellMessageWnd", "Worldcraft_ShellMessageWnd");
    if (wnd)
    {
        CopyData msg;
        msg.data = "session_end";
        msg.size = sizeof("session_end");
        msg.id = 0;
        SendMessageA(wnd, 0x4a, 0, reinterpret_cast<__int64>(&msg));
    }
    Server* server = server_141724338;
    state_165C56478 = 0;
    Shutdown_140BCA5B0();
    server->active = false;
    void** p = networks_14D4ECF00;
    world_14D4ECEF8 = nullptr;
    for (size_t count = 5; count; --count, ++p)
    {
        auto network = *p;
        if (network)
        {
            DestroyNetwork_140F44320(network);
            Memory()->Free(network);
            *p = nullptr;
        }
    }
    BaseDtor_140CE49C0(entity);
    Memory()->Free(entity);
}
}
using namespace WorldFactory;

// @decomp va=0x140e56c50 symbol=CreateWorld_140E56C50 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateWorld_140E56C50(void*, const char* name)
{
    void* storage = Memory()->Allocate(sizeof(World));
    Clear_14119FFD0(storage, 0, sizeof(World));
    auto entity = storage ? Construct_140E560D0(storage) : nullptr;
    if (!Init_140CE4CD0(entity, name))
    {
        if (!entity)
            goto empty;
        Destroy(entity);
        return nullptr;
    }
    if (!entity)
    {
empty:
        _ReadWriteBarrier();
        return nullptr;
    }
    return static_cast<Networkable*>(entity);
}

