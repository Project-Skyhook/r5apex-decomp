#include <intrin.h>
#include "tier0/platform.h"

namespace
{
extern "C" __declspec(dllimport) unsigned WaitForSingleObject(void*, unsigned);
extern "C" __declspec(dllimport) int PeekNamedPipe(void*, void*, unsigned, unsigned*, unsigned*, unsigned*);
extern "C" __declspec(dllimport) int ReadFile(void*, void*, unsigned, unsigned*, void*);

struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    ptrdiff_t maxPut, offset;
    void* getOverflow;
    bool (*putOverflow)(Buffer*, ptrdiff_t);
    u64 reserved;
};

struct Pipe
{
    void* methods;
    void* process;
    void* handle;
    Buffer buffer;
};

struct Process
{
    struct Methods
    {
        void* reserved[7];
        void (*Finish)(Process*);
    }* methods;
    byte pad[16];
    void* input;
    byte reserved[24];
    void* handle;
    byte extra[40];
    Pipe output, error;
};

extern "C" void Detach_140269550(Buffer*, int);
extern "C" void Ensure_1401C78E0(Buffer*, ptrdiff_t);
extern "C" void Terminate_14047F070(Buffer*, ptrdiff_t);
extern "C" void ReadPipe_14059EC90(Pipe*);

static FORCEINLINE void Drain(Pipe& pipe)
{
    if (pipe.handle == reinterpret_cast<void*>(-1))
        return;
    unsigned bytes = 0;
    if (!PeekNamedPipe(pipe.handle, nullptr, 0, nullptr, &bytes, nullptr))
        return;
    ptrdiff_t available = bytes;
    if (!available)
        return;

    ptrdiff_t pos = pipe.buffer.put;
    Buffer* dest = &pipe.buffer;
    ptrdiff_t needed = pos + available + 1;
    if (dest->grow < 0)
    {
        if ((dest->flags & 2) && dest->capacity < needed)
            Detach_140269550(dest, 0);
        else
            --needed;
    }
    Ensure_1401C78E0(dest, needed);
    ptrdiff_t count;
    if (pipe.handle == reinterpret_cast<void*>(-1))
        count = 0;
    else
    {
        bytes = 0;
        ReadFile(pipe.handle, dest->data + (dest->put - dest->offset), available, &bytes, nullptr);
        count = int(bytes);
    }
    u64 endBits;
    _addcarry_u64(0, count + pos, 0, &endBits);
    ptrdiff_t end = static_cast<ptrdiff_t>(endBits);
    dest->putOverflow(dest, ~end);
    dest->put = end;
    Terminate_14047F070(dest, end);
}
}

// @decomp va=0x14059f040 symbol=WaitUntilComplete_14059F040 status=cleaned name=CProcess::WaitUntilComplete subsys=tier0
extern "C" DECOMP_NOINLINE void WaitUntilComplete_14059F040(Process* self)
{
    if (self->input == reinterpret_cast<void*>(-1))
        WaitForSingleObject(self->handle, ~0u);
    else
    {
        while (WaitForSingleObject(self->handle, 50) == 258)
        {
            Drain(self->output);
            if (self->error.handle != reinterpret_cast<void*>(-1))
                ReadPipe_14059EC90(&self->error);
        }
    }
    self->methods->Finish(self);
}
