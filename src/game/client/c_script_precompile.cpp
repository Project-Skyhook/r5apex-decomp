#include "tier0/job_slot.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

namespace
{
using EngineJobs::Job;
using EngineJobs::g_Jobs_167EE3E00;
using EngineJobs::JT_AllocateJob;

struct AsyncSetting
{
    byte pad[0x6c];
    int value;
};

extern "C" void* g_ClientVM_14D4D9700;
extern "C" byte g_ScriptData_168591CE0[];
extern "C" AsyncSetting* g_AsyncPrecompile_1422E4608;
extern "C" byte g_PrecompileQueue_14D40B3FD;
extern "C" u32 g_PrecompileHandle_14D46BBC4;
extern "C" bool g_PrecompileResult_14D474E08;

extern "C" bool InitClientScriptVM();
extern "C" void Hud_Init_14099B780();
extern "C" void RegisterScriptTable_1407834B0(void*, byte*);
extern "C" bool CSquirrelVM_CallVoidFunction(void*, const char*);
extern "C" bool LoadScripts_1408B1740(void*);
extern "C" void T1_781A30();
extern "C" void QueueJob_14045A9D0(byte, u32);
extern "C" void SignalQueue_14045A700(byte, int);
}

// @decomp va=0x1405bb510 symbol=Client_PrecompileScripts_1405BB510 status=cleaned name=CHLClient::PrecompileScripts subsys=client_entities
extern "C" DECOMP_NOINLINE u32 Client_PrecompileScripts_1405BB510()
{
    InitClientScriptVM();
    Hud_Init_14099B780();
    RegisterScriptTable_1407834B0(g_ClientVM_14D4D9700, g_ScriptData_168591CE0);
    CSquirrelVM_CallVoidFunction(g_ClientVM_14D4D9700, "CodeCallback_Precompile");

    if (g_AsyncPrecompile_1422E4608->value)
    {
        byte queue = g_PrecompileQueue_14D40B3FD;
        u32 index = JT_AllocateJob();
        auto callback = PointerOps::ThroughCarry(&T1_781A30);
        Job& job = g_Jobs_167EE3E00[index];
        job.context = nullptr;
        const u32 generation = static_cast<u32>(job.state >> 32);
        job.callback = callback;
        job.queue = queue;
        job.flags = 0;
        job.reserved = 0;
        job.count = 1;
        job.parent = 0;
        job.end = 0;
        job.next = nullptr;
        _ReadWriteBarrier();
        QueueJob_14045A9D0(queue, index);
        SignalQueue_14045A700(queue, 1);
        u32 handle = (generation & 0xfffff000u) | index | 0x3000u;
        g_PrecompileHandle_14D46BBC4 = handle;
        return handle;
    }
    g_PrecompileResult_14D474E08 = LoadScripts_1408B1740(g_ClientVM_14D4D9700);
    return 0;

}
