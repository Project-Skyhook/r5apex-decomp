#include "tier0/platform.h"
#include <cstring>
#include "tier0/pointer_bits.h"

namespace
{
struct Command { int source, argc; byte pad[0x408]; const char* args[64]; };
struct Client
{
    int id;
    u16 slot;
    char name[128];
    byte reserved[0x3a0 - 134];
    int state;
    byte padding[0x4a4c0 - 0x3a4];
};
static_assert(sizeof(Client) == 0x4a4c0, "Client slot size");

extern "C" int g_State_16073AE08, g_Count_16073B1BC;
extern "C" Client g_Clients_16073B210[];
extern "C" int Parse_1411ADD80(const char*);
}

// @decomp va=0x140308a50 symbol=Network_FindClientCommand status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Network_FindClientCommand(Command* command)
{
    if (g_State_16073AE08 < 2 || command->argc != 2)
        return;
    int id = Parse_1411ADD80(command->args[1]);
    for (int i = 0; i < g_Count_16073B1BC; ++i)
    {
        Client& client = g_Clients_16073B210[i];
        if (client.state >= 2 &&
            (client.id == id || !strcmp(PointerOps::ThroughSimd(&client)->name,
                command->argc <= 1 ? "" : command->args[1])))
            return;
    }
}

namespace
{

struct BufferPool
{
    struct Methods
    {
        void* reserved[29];
        void (*ensureCapacity)(BufferPool*, int);
    }* methods;
};
struct PoolOwner
{
    u8 reserved[0x2c];
    int capacity;
};
extern "C" PoolOwner g_DefaultOwner_141f0a3a0;
extern "C" BufferPool* g_BufferPool_14d40b348;

}

// @decomp va=0x140308a10 size=58 symbol=Net_FlushIfZero status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Net_FlushIfZero(PoolOwner* owner)
{
    auto* selected = !owner ? &g_DefaultOwner_141f0a3a0 : owner;
    const u64 objectAddr = reinterpret_cast<u64>(selected);
    const u64 slotAddr = objectAddr + offsetof(PoolOwner, capacity);
    const int* resolved = reinterpret_cast<const int*>(objectAddr == 0 ? 0x6c : slotAddr);
    if (*resolved == 0)
    {
        auto* pool = g_BufferPool_14d40b348;
        pool->methods->ensureCapacity(pool, 0x4000);
    }
}
