// Source Engine materialsystem: ReadInputReports implementation.
#include "tier0/platform.h"

namespace
{
struct SRWLock
{
    void* state;
};
struct InputState
{
    SRWLock lock;
    byte reserved[77];
    byte stopped;
};
struct ReportBuffer
{
    SRWLock lock;
    byte reserved[56];
    byte report[16];
    byte complete;
};
struct InputThread
{
    InputState* input;
    ReportBuffer* output;
    void* file;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) int ReadFile(void*, void*, unsigned, unsigned*, void*);
extern "C" __declspec(dllimport) unsigned SleepEx(unsigned, int);
extern "C" void DecodeInputReport_14043A4C0(const byte*, unsigned, byte*);

static FORCEINLINE byte ReadStopped(InputState* const* input)
{
    AcquireSRWLockExclusive(&(*input)->lock);
    InputState* state = *input;
    const byte stopped = state->stopped;
    ReleaseSRWLockExclusive(&state->lock);
    return stopped;
}
}

// @decomp va=0x14043a690 symbol=ReadInputReports_14043A690 status=cleaned name=ReadInputReports subsys=rendering
extern "C" DECOMP_NOINLINE unsigned ReadInputReports_14043A690(InputThread* thread)
{
    unsigned count = 0;
    u8 previous = 0xff;
    byte stopped = ReadStopped(&thread->input);
    while (!stopped)
    {
        unsigned bytesRead = 0;
        byte report[64];
        if (!ReadFile(thread->file, report, sizeof(report), &bytesRead, nullptr))
            break;

        const u8 sequence = report[7] >> 2;
        if (sequence != previous)
        {
            ++count;
            AcquireSRWLockExclusive(&thread->output->lock);
            DecodeInputReport_14043A4C0(report, count, thread->output->report);
            ReleaseSRWLockExclusive(&thread->output->lock);
        }
        previous = sequence;
        SleepEx(0, 0);
        stopped = ReadStopped(&thread->input);
    }
    AcquireSRWLockExclusive(&thread->output->lock);
    thread->output->complete = 1;
    ReleaseSRWLockExclusive(&thread->output->lock);
    return 0;
}
