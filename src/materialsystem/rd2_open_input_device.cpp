// Source Engine materialsystem: OpenInputDevice implementation.
#include "tier0/platform.h"
#include <string.h>
#include <new>

namespace
{
struct SRWLock { void* state; };
struct Buffer
{
    SRWLock lock;
    byte padding[120];
};
struct InputDevice
{
    Buffer read;
    Buffer write;
    void* readThread;
    void* writeThread;
};
struct ThreadArguments
{
    Buffer* read;
    Buffer* write;
    void* file;
};
struct Timeouts
{
    unsigned long interval;
    unsigned long readMultiplier;
    unsigned long readConstant;
    unsigned long writeMultiplier;
    unsigned long writeConstant;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void* OpenInputReadHandle_14043A1F0(char*);
extern "C" unsigned long ReadInputReports_14043A690(ThreadArguments*);
extern "C" unsigned long WriteInputReports_14043A7A0(ThreadArguments*);
extern "C" __declspec(dllimport) void* CreateFileA(const char*, unsigned long, unsigned long, void*, unsigned long, unsigned long, void*);
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" __declspec(dllimport) int SetCommTimeouts(void*, Timeouts*);
extern "C" __declspec(dllimport) void InitializeSRWLock(SRWLock*);
extern "C" __declspec(dllimport) void* CreateThread(void*, size_t, unsigned long (*)(ThreadArguments*), ThreadArguments*, unsigned long, unsigned long*);

static FORCEINLINE ThreadArguments* AllocateArguments()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    void* memory = allocator->Allocate(sizeof(ThreadArguments));
    return memory ? new (memory) ThreadArguments{} : nullptr;
}
}

// @decomp va=0x14043aa30 symbol=OpenInputDevice_14043AA30 status=cleaned name=OpenInputDevice subsys=rendering
extern "C" DECOMP_NOINLINE bool OpenInputDevice_14043AA30(InputDevice* device)
{
    char path[256];
    void* read = OpenInputReadHandle_14043A1F0(path);
    void* invalid = reinterpret_cast<void*>(~uintptr_t{0});
    if (read == invalid)
        return false;
    void* write = CreateFileA(path, 0x40000000, 3, nullptr, 3, 0, nullptr);
    if (write == invalid)
    {
        CloseHandle(read);
        return false;
    }

    Timeouts timeouts{};
    timeouts.readConstant = 100;
    timeouts.writeConstant = 100;
    SetCommTimeouts(read, &timeouts);
    SetCommTimeouts(write, &timeouts);
    memset(&device->read, 0, sizeof(Buffer));
    memset(&device->write, 0, sizeof(Buffer));
    InitializeSRWLock(&device->read.lock);
    InitializeSRWLock(&device->write.lock);

    ThreadArguments* arguments = AllocateArguments();
    arguments->read = &device->read;
    arguments->write = &device->write;
    arguments->file = read;
    device->readThread = CreateThread(nullptr, 65536, ReadInputReports_14043A690, arguments, 65536, nullptr);
    arguments = AllocateArguments();
    arguments->read = &device->read;
    arguments->write = &device->write;
    arguments->file = write;
    device->writeThread = CreateThread(nullptr, 65536, WriteInputReports_14043A7A0, arguments, 65536, nullptr);
    return true;
}
