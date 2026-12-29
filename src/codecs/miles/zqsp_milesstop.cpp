#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Pair
{
    int first, second;
    byte data[24];
};
struct Sample
{
    void* handle;
    byte pad[0x158a8 - 8];
};
struct Capture
{
    bool active;
    byte data[0x58b8 - 1];
    void* memory;
};
extern "C"
{
extern void* Driver_1655B96F0;
extern void* Queue_1655B96F8;
extern bool Saving_1655B96C0;
extern bool Recording_1655B96B0;
extern bool Running_165600A50;
extern bool Stopping_1655B9604;
extern void* Thread_165600A48;
extern void* Event_165600A40;
extern u64 Lock_1655B96A8, Lock_1655B96B8;
extern u64 Read_165600A30, Write_165600A38, Released_165600F78;
extern Pair Pairs_1655FFA30[128];
extern u16 Current_1655F28B4;
extern void* Device_14D4DD000;
extern Sample Samples_1693D24B8[2];
extern Capture Capture_14D4DF230;
extern Object* Allocator_14D40B538;
Object* InitMemory_140462930();
void* Clear_14119FFD0(void*, int, size_t);
void DestroyLock_140469140(void*);
void Release_1408AD630(int*);
void Stop_140953E80(u16, bool);
extern void (*SetQueueSave_1412970C8)(void*, void*);
extern void* (*GetOutput_141297110)(void*, int);
extern void (*SetCapture_141297230)(void*, void*, void*);
extern u32 (*Wait_141296880)(void*, u32);
extern int (*Close_141296928)(void*);
extern void (*DestroySample_1412972C8)(void*);
extern void (*DestroyQueue_141297208)(void*);
extern void (*DestroyDriver_1412970F8)(void*);
extern void (*Shutdown_141297190)();
}
}

// @decomp va=0x140959f50 symbol=MilesShutdown_140959F50 status=cleaned name=ShutdownMilesDriver subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void MilesShutdown_140959F50()
{
    SetQueueSave_1412970C8(Driver_1655B96F0, nullptr);
    Saving_1655B96C0 = false;
    SetCapture_141297230(GetOutput_141297110(Driver_1655B96F0, 0), nullptr, nullptr);
    Recording_1655B96B0 = false;
    Running_165600A50 = false;
    Wait_141296880(Thread_165600A48, ~0u);
    Close_141296928(Thread_165600A48);
    Thread_165600A48 = nullptr;
    Close_141296928(Event_165600A40);
    Event_165600A40 = nullptr;
    DestroyLock_140469140(&Lock_1655B96A8);
    DestroyLock_140469140(&Lock_1655B96B8);
    while (Read_165600A30 != Write_165600A38)
    {
        Pair& pair = Pairs_1655FFA30[Read_165600A30 & 127];
        Release_1408AD630(&pair.second);
        Release_1408AD630(&pair.first);
        Released_165600F78 += 2;
        ++Read_165600A30;
    }
    while (Current_1655F28B4)
        Stop_140953E80(Current_1655F28B4, true);

    Device_14D4DD000 = nullptr;
    Sample* samples = Samples_1693D24B8;
    for (s64 remaining = 2; remaining; ++samples, --remaining)
    {
        Sample& sample = *samples;
        if (sample.handle)
            DestroySample_1412972C8(sample.handle);
        sample.handle = nullptr;
    }
    Capture_14D4DF230.active = false;
    void* memory = Capture_14D4DF230.memory;
    if (memory)
    {
        Object* allocator = Allocator_14D40B538;
        if (!allocator)
            Allocator_14D40B538 = allocator = InitMemory_140462930();
        Call<0x28, void>(allocator, memory);
    }
    Clear_14119FFD0(&Capture_14D4DF230, 0, sizeof(Capture));
    Stopping_1655B9604 = true;
    DestroyQueue_141297208(Queue_1655B96F8);
    DestroyDriver_1412970F8(Driver_1655B96F0);
    Shutdown_141297190();
    Stopping_1655B9604 = false;
}
