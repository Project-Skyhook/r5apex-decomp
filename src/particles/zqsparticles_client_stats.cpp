#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object
{
    unsigned type, pad;
    union { int integer; float number; u64 raw; };

    FORCEINLINE int AsInt() const
    {
        return type == 0x5000002 ? integer : int(number);
    }
};
struct Shared
{
    byte pad[0x4428];
    void* handler;
    byte pad2[8];
    int error;
};
struct VM
{
    byte pad[0x58];
    Object* args;
    Shared* shared;
};
extern "C" bool CSquirrelVM_PopPendingError(void*, VM*);

struct Client
{
    byte pad[0xc64];
    int score;
    byte reserved[0xc90 - 0xc68];
    int value1, value2;
    u64 samples[50];
    u64 count;

    FORCEINLINE float Average() const
    {
        if (!count)
            return 0.0f;
        u64 sum = 0;
        for (unsigned i = 0; i < count; ++i)
            sum += samples[i];
        return float(sum) / float(count);
    }
};
struct Config
{
    byte reserved[0x6c];
    int enabled;
};
struct Engine
{
    struct Methods
    {
        void* pad[164];
        size_t (*GetCount)(Engine*);
        void* reserved[6];
        void (*Submit)(Engine*, int*, int*, int*, float*, int);
        void* other[42];
        void (*Finish)(Engine*, int, ...);
    }* methods;
};
extern "C" Config* g_Config_14236EA68;
extern "C" bool g_Pending_142364EB8;
extern "C" Client** g_Clients_165C56460;
extern "C" int g_ClientCount_165C56478;
extern "C" Engine* g_Engine_14D4EC388;
}

static FORCEINLINE void SubmitStats(int result)
{
    g_Pending_142364EB8 = false;
    if (g_Config_14236EA68->enabled)
    {
        int scores[128], values1[128], values2[128];
        float averages[128];
        int total = 0;
        for (int i = 0; i < g_ClientCount_165C56478; ++i)
        {
            Client* client = i >= 0 && i < g_ClientCount_165C56478 ? g_Clients_165C56460[i] : nullptr;
            scores[i] = client->score;
            total += scores[i];
            values1[i] = client->value1;
            values2[i] = client->value2;
            averages[i] = client->Average();
        }
        size_t count = g_Engine_14D4EC388->methods->GetCount(g_Engine_14D4EC388);
        if (total || count <= 1)
            g_Engine_14D4EC388->methods->Submit(g_Engine_14D4EC388, scores, values1, values2, averages, g_ClientCount_165C56478);
    }
    Engine* engine = g_Engine_14D4EC388;
    auto* methods = engine->methods;
    // This call leaves the method table in R8. Its use by the callee is unconfirmed.
    const auto address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(methods)));
    reinterpret_cast<Engine::Methods*>(address)->Finish(engine, result, methods);
}

// @decomp va=0x140bc6500 symbol=SubmitClientStats_140BC6500 status=matched name=sub_140bc6500 subsys=particles
extern "C" DECOMP_NOINLINE int SubmitClientStats_140BC6500(VM* vm)
{
    SubmitStats(vm->args[1].AsInt());
    if (!vm->shared->error)
        return 0;
    CSquirrelVM_PopPendingError(vm->shared->handler, vm);
    return -1;
}
