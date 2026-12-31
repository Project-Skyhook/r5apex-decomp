// Source Engine: DumpVirtualMemorySpans enumerates virtual memory regions via VirtualQuery and prints protection flags.
#include "tier0/pointer_bits.h"
#include <string.h>

struct MEMORY_BASIC_INFORMATION_MIN
{
    void* BaseAddress;       // +0x00
    void* AllocationBase;    // +0x08
    u32 AllocationProtect;   // +0x10
    u32 pad14;               // +0x14
    u64 RegionSize;          // +0x18
    u32 State;               // +0x20
    u32 Protect;             // +0x24
    u32 Type;                // +0x28
    u32 pad2c;               // +0x2c
};

extern "C" __declspec(dllimport) u64 __stdcall VirtualQuery(const void* lpAddress, MEMORY_BASIC_INFORMATION_MIN* lpBuffer, u64 dwLength);

struct DumpCtx
{
    void* fileHandle; // +0x00
    byte pad08;       // +0x08
    byte echoLog;     // +0x09
};

extern "C" int PrintFile_1411AC6DC(const char* text, void* fileHandle);
extern "C" void Log_1401EAF50(int channel, const char* fmt, ...);
extern "C" void PrintCtx_14045E9A0(DumpCtx* ctx, const char* fmt, ...);

static FORCEINLINE void FormatProtectFlags(char* out, u32 protect)
{
    out[0] = '\0';
    const char* names[20] =
    {
        " NoAccess",
        " RdOnly",
        " RdWr",
        " WrCopy",
        " Exec",
        " ExecR",
        " ExecRW",
        " ExecWrCopy",
        " Guard",
        " NoCache",
        " WrCombine",
        " 0x800",
        " 0x1000",
        " 0x2000",
        " 0x4000",
        " 0x8000",
        " GpuCoherent",
        " GpuExec",
        " GpuRdOnly",
        " 0x80000",
    };

    for (u32 i = 0; i != 20; ++i)
    {
        if (protect & (1u << i))
        {
            strcat(out, names[i]);
        }
    }
    if (protect == 0)
    {
        strcat(out, " 0");
    }
}

// @decomp va=0x140465e50 symbol=DumpVirtualMemorySpans_140465E50 status=cleaned name=DumpVirtualMemorySpans subsys=engine_core
extern "C" DECOMP_NOINLINE void DumpVirtualMemorySpans_140465E50(DumpCtx* ctx)
{
    if (ctx->fileHandle)
        PrintFile_1411AC6DC("All virtual spans:\n\n", ctx->fileHandle);
    if (ctx->echoLog)
        Log_1401EAF50(1, "%s", "All virtual spans:\n\n");

    MEMORY_BASIC_INFORMATION_MIN mbi;
    const byte* addr = nullptr;
    while (VirtualQuery(addr, &mbi, sizeof(mbi)) != 0)
    {
        if (mbi.State != 0x10000) // MEM_FREE
        {
            char allocProt[128];
            char prot[128];
            FormatProtectFlags(allocProt, mbi.AllocationProtect);
            FormatProtectFlags(prot, mbi.Protect);

            if (mbi.State == 0x1000) // MEM_COMMIT
            {
                if (mbi.Protect != mbi.AllocationProtect)
                    PrintCtx_14045E9A0(ctx, "%p: *%p+%08I64x%s (RSV%s )\n", mbi.AllocationBase, mbi.BaseAddress, mbi.RegionSize, prot, allocProt);
                else
                    PrintCtx_14045E9A0(ctx, "%p: *%p+%08I64x%s\n", mbi.AllocationBase, mbi.BaseAddress, mbi.RegionSize, prot, allocProt);
            }
            else
            {
                PrintCtx_14045E9A0(ctx, "%p: %p+%08I64x (RSV%s )\n", mbi.AllocationBase, mbi.BaseAddress, mbi.RegionSize, allocProt);
            }
        }
        addr = static_cast<const byte*>(mbi.BaseAddress) + mbi.RegionSize;
    }
}
