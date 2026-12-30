#include "tier0/platform.h"

namespace
{
extern "C" __declspec(dllimport) int __stdcall PeekNamedPipe(void*, void*, u32, u32*, u32*, u32*);
extern "C" __declspec(dllimport) void __stdcall Sleep(u32);
extern "C" __declspec(dllimport) u32 __stdcall timeBeginPeriod(u32);
extern "C" byte g_TimerStarted_1696CC5B9;

struct Process
{
    struct Methods
    {
        void* slots[2];
        bool (*Finished)(Process*);
    }* methods;
};

struct Pipe
{
    void* methods;
    Process* process;
    void* handle;

    FORCEINLINE size_t Available() const
    {
        if (handle == reinterpret_cast<void*>(-1))
            return 0;

        u32 bytes = 0;
        if (!PeekNamedPipe(handle, nullptr, 0, nullptr, &bytes, nullptr))
            return 0;
        return bytes;
    }
};
}

// @decomp va=0x14059ebe0 symbol=Pipe_WaitReadable_14059EBE0 status=cleaned name=Pipe::WaitReadable subsys=physics
extern "C" DECOMP_NOINLINE bool Pipe_WaitReadable_14059EBE0(Pipe* self)
{
    if (self->handle == reinterpret_cast<void*>(-1))
        return false;

    while (!self->Available())
    {
        Process* process = self->process;
        if (process->methods->Finished(process))
            return false;
        if (!g_TimerStarted_1696CC5B9)
        {
            g_TimerStarted_1696CC5B9 = 1;
            timeBeginPeriod(1);
        }
        Sleep(1);
    }
    return true;
}
