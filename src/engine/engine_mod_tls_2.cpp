#include <intrin.h>
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}


namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
extern "C" Object* g_Materials_14D40B320;
extern "C" bool g_First_1427D7A45, g_HasCommandLine_167208B0D;
extern "C" Object g_CommandLine_141F07600, g_Queue_14173E530;
extern "C" Object *g_Allocator_14D40B538, *g_Manager_14B37D970;
extern "C" double g_Start_1666ED4A0, g_ReadStart_1666ED4D0;
extern "C" double g_Elapsed_1666ED4E0, g_ReadElapsed_1666ED510;
extern "C" Object* Allocator_140462930();
extern "C" Object* Construct_14025A760(void*);
extern "C" double Time_140466C00();
extern "C" void Read_14020D5C0();
extern "C" void Update_1402C1A70(float);
}

// @decomp va=0x140230fb0 symbol=UpdateFrame_140230FB0 status=cleaned name=UpdateFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateFrame_140230FB0(float dt)
{
    static ConVarRef latency("showfps_mouse_latency");
    if (!latency.variable->value)
    {
        Object* context = Call<0x3f0, Object*>(g_Materials_14D40B320);
        auto* methods = context->methods;
        context = reinterpret_cast<Object*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(context))));
        reinterpret_cast<void (*)(Object*, double)>(methods[0x450 / 8])(context, Time_140466C00());
        Call<8, void>(context);
    }
    if (g_First_1427D7A45)
    {
        g_First_1427D7A45 = false;
        if (!g_Manager_14B37D970)
        {
            Object* allocator = g_Allocator_14D40B538;
            if (!allocator)
                g_Allocator_14D40B538 = allocator = Allocator_140462930();
            void* storage = Call<8, void*>(allocator, u64(0x170));
            g_Manager_14B37D970 = storage ? Construct_14025A760(storage) : nullptr;
        }
        Object* cmd = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
        if (!Call<0x58, int>(cmd, "-NoQueuedPacketThread"))
            Call<8, void>(&g_Queue_14173E530, 0, 0);
    }
    g_Start_1666ED4A0 = Time_140466C00();
    g_ReadStart_1666ED4D0 = Time_140466C00();
    Read_14020D5C0();
    g_ReadElapsed_1666ED510 += Time_140466C00() - g_ReadStart_1666ED4D0;
    Update_1402C1A70(dt);
    g_Elapsed_1666ED4E0 += Time_140466C00() - g_Start_1666ED4A0;
}
