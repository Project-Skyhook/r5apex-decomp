#include "tier0/platform.h"
#include <intrin.h>

struct Command;
struct RefNode { byte data[64]; };

extern "C" RefNode g_JobNodes_167EE3E00[];
extern "C" void* g_JobContext_14B37B890;
extern "C" void RefNode_Release(u32, RefNode*);
extern "C" void WaitForJob_14045BF20(u32, u64, u64);
extern "C" void ForwardCommand_14020F060(Command*);
extern "C" void CIVDebugOverlay_IsClientPaused(void*);
extern "C" void Engine_InitPerfFreq();
extern "C" void NetRelay_SendHeartbeat(u8);
extern "C" void* Engine_ReallocZero_w6e(void*, size_t);
extern "C" void* MemAlloc_AllocAligned(size_t, size_t);
extern "C" int CompleteCommand_1401F9170(void*, const char*, void*);
extern "C" byte g_CommandList_142865508[];
extern "C" byte g_CommandList_1428654F0[];
extern "C" void RunCommand_14023C230(Command*, int);
extern "C" int CompleteMapName_14023E1F0(const char*, const char*, void*);
extern "C" void CommandList_1402409B0(void*, bool);
extern "C" void CommandMode_140240EA0(Command*, int, bool);

// @decomp va=0x14020bdf0 size=27 symbol=JT_EndJobGroup status=cleaned
extern "C" DECOMP_NOINLINE void JT_EndJobGroup(u32 id)
{
    RefNode_Release(id, &g_JobNodes_167EE3E00[id & 0xfff]);
}

// @decomp va=0x14020be10 size=22 symbol=JT_WaitWithContext status=cleaned
extern "C" DECOMP_NOINLINE void JT_WaitWithContext(void* context, u32 job)
{
    g_JobContext_14B37B890 = context;
    WaitForJob_14045BF20(job, 0, ~0ULL);
}

// @decomp va=0x14020e900 size=5 symbol=ForwardConsoleCommand status=cleaned
extern "C" DECOMP_NOINLINE void ForwardConsoleCommand(Command* command)
{
    ForwardCommand_14020F060(command);
}

// @decomp va=0x140229284 size=9 symbol=CIVDebugOverlay_PausedThunk status=cleaned
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_PausedThunk(byte* self)
{
    u64 owner;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 8, &owner);
    CIVDebugOverlay_IsClientPaused(reinterpret_cast<void*>(owner));
}

// @decomp va=0x140230180 size=5 symbol=InitializePerformanceTimer status=cleaned
extern "C" DECOMP_NOINLINE void InitializePerformanceTimer()
{
    Engine_InitPerfFreq();
}

// @decomp va=0x1402c2c80 size=7 symbol=RelayHeartbeat1 status=cleaned
extern "C" DECOMP_NOINLINE void RelayHeartbeat1()
{
    NetRelay_SendHeartbeat(1);
}

// @decomp va=0x1402c2c90 size=7 symbol=RelayHeartbeat0 status=cleaned
extern "C" DECOMP_NOINLINE void RelayHeartbeat0()
{
    NetRelay_SendHeartbeat(0);
}

// @decomp va=0x1404614b0 size=9 symbol=Engine_ReallocArray status=cleaned
extern "C" DECOMP_NOINLINE void* Engine_ReallocArray(void* ptr, size_t count, size_t stride)
{
    return Engine_ReallocZero_w6e(ptr, count * stride);
}

// @decomp va=0x1404614c0 size=5 symbol=Engine_AllocAligned status=cleaned
extern "C" DECOMP_NOINLINE void* Engine_AllocAligned(size_t size, size_t alignment)
{
    return MemAlloc_AllocAligned(size, alignment);
}

// @decomp va=0x14020e910 size=18 symbol=CompleteCommandList_142865508 status=cleaned
extern "C" DECOMP_NOINLINE int CompleteCommandList_142865508(const char* text, void* output)
{
    return CompleteCommand_1401F9170(g_CommandList_142865508, text, output);
}

// @decomp va=0x14020e930 size=18 symbol=CompleteCommandList_1428654F0 status=cleaned
extern "C" DECOMP_NOINLINE int CompleteCommandList_1428654F0(const char* text, void* output)
{
    return CompleteCommand_1401F9170(g_CommandList_1428654F0, text, output);
}

// @decomp va=0x14023cb60 size=10 symbol=RunCommandMode8 status=cleaned
extern "C" DECOMP_NOINLINE void RunCommandMode8(Command* command)
{
    RunCommand_14023C230(command, 8);
}

// @decomp va=0x14023cb70 size=10 symbol=RunCommandMode2 status=cleaned
extern "C" DECOMP_NOINLINE void RunCommandMode2(Command* command)
{
    RunCommand_14023C230(command, 2);
}

// @decomp va=0x14023e410 size=18 symbol=CompleteSplitScreenMapCommand status=cleaned
extern "C" DECOMP_NOINLINE int CompleteSplitScreenMapCommand(const char* text, void* output)
{
    return CompleteMapName_14023E1F0("ss_map ", text, output);
}

// @decomp va=0x14023e430 size=18 symbol=CompleteMapCommand status=cleaned
extern "C" DECOMP_NOINLINE int CompleteMapCommand(const char* text, void* output)
{
    return CompleteMapName_14023E1F0("map ", text, output);
}

// @decomp va=0x14023e450 size=18 symbol=CompleteBackgroundMapCommand status=cleaned
extern "C" DECOMP_NOINLINE int CompleteBackgroundMapCommand(const char* text, void* output)
{
    return CompleteMapName_14023E1F0("map_background ", text, output);
}

// @decomp va=0x14023e470 size=18 symbol=CompleteChangeLevelCommand status=cleaned
extern "C" DECOMP_NOINLINE int CompleteChangeLevelCommand(const char* text, void* output)
{
    return CompleteMapName_14023E1F0("changelevel ", text, output);
}

// @decomp va=0x140240cb0 size=7 symbol=CommandList_240cb0 status=cleaned
extern "C" DECOMP_NOINLINE void CommandList_240cb0(void* list)
{
    CommandList_1402409B0(list, false);
}

// @decomp va=0x140240cc0 size=7 symbol=CommandList_240cc0 status=cleaned
extern "C" DECOMP_NOINLINE void CommandList_240cc0(void* list)
{
    CommandList_1402409B0(list, true);
}

// @decomp va=0x140240ff0 size=10 symbol=CommandMode_240ff0 status=cleaned
extern "C" DECOMP_NOINLINE void CommandMode_240ff0(Command* command)
{
    CommandMode_140240EA0(command, 0, false);
}

// @decomp va=0x140241000 size=12 symbol=CommandMode_241000 status=cleaned
extern "C" DECOMP_NOINLINE void CommandMode_241000(Command* command)
{
    CommandMode_140240EA0(command, 1, false);
}

// @decomp va=0x140241010 size=10 symbol=CommandMode_241010 status=cleaned
extern "C" DECOMP_NOINLINE void CommandMode_241010(Command* command)
{
    CommandMode_140240EA0(command, 0, true);
}

// @decomp va=0x140241020 size=13 symbol=CommandMode_241020 status=cleaned
extern "C" DECOMP_NOINLINE void CommandMode_241020(Command* command)
{
    CommandMode_140240EA0(command, 1, true);
}
