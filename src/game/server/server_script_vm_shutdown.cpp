#include <intrin.h>
// @decomp-ltcg
#include "tier0/memalloc.h"

namespace
{
struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    ~Storage()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                MemAlloc_Get()->FreeImpl(memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Table;
struct Callbacks;
struct ServerVM;
extern "C" void Miles_PurgeTree_14105AEB0(Table*);
extern "C" void Miles_PurgeTree_14105AFC0(Callbacks*);
extern "C" void Miles_ShutdownBindings_141055290(ServerVM*);

struct Table
{
    u64 count;
    Storage storage;
    byte data[0x18];
    ~Table() { Miles_PurgeTree_14105AEB0(this); }
};
struct Callbacks
{
    u64 count;
    Storage storage;
    ~Callbacks() { Miles_PurgeTree_14105AFC0(this); }
};
struct ServerVM
{
    byte data[0x38];
    int context;
    int reserved;
    Table table;
    Callbacks callbacks;
    byte pad[0x348-0x98];
    ~ServerVM() { Miles_ShutdownBindings_141055290(this); }
};
static_assert(sizeof(ServerVM) == 0x348, "ServerVM size");

extern "C" ServerVM* g_pScriptVM_14D4EA680;
extern "C" int g_ScriptSlots_14D4EA6D0[];
extern "C" void CSquirrelVM_DestroyDebugger(ServerVM*);
}

// @decomp va=0x140e51630 size=275 symbol=VScript_ShutdownVM_140E51630 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void VScript_ShutdownVM_140E51630()
{
    if (!g_pScriptVM_14D4EA680)
        return;
    CSquirrelVM_DestroyDebugger(g_pScriptVM_14D4EA680);
    ServerVM* vm = g_pScriptVM_14D4EA680;
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(vm));
    const auto* state = reinterpret_cast<ServerVM*>(_mm_cvtsi128_si64(address));
    const __m128i context = _mm_cvtsi64_si128(state->context);
    g_ScriptSlots_14D4EA6D0[_mm_cvtsi128_si64(context)] = 0;
    delete vm;
    g_pScriptVM_14D4EA680 = nullptr;
}
