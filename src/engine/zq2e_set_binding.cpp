#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Memory
{
    virtual void Reserved() = 0;
    virtual char* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
struct MemoryMethods { void* pad; char* (*Allocate)(Memory*, size_t); };
struct Binding
{
    char* command[2];
    int pad;
    int down;
    byte rest[12];
    bool released;
};
struct ButtonEvent { int type, tick, button, data, data2; };
extern "C"
{
    extern Binding Bindings_160676EE0[];
    extern Memory* Allocator_14D40B538;
    extern Object* Input_14D40B380;
    extern Object* Listener_14B37C3C0;
    extern bool Dirty_1606865D4;
    Memory* GetAllocator_140462930();
    void Dispatch_140242970(ButtonEvent*, int);
    char* Copy_1411BD6D0(char*, const char*, size_t);
}
static FORCEINLINE Memory* Allocator()
{
    if (!Allocator_14D40B538)
        Allocator_14D40B538 = GetAllocator_140462930();
    return Allocator_14D40B538;
}
}

// @decomp va=0x1402405c0 symbol=SetKeyBinding_1402405C0 status=cleaned name=SetKeyBinding subsys=engine_core
extern "C" DECOMP_NOINLINE void SetKeyBinding_1402405C0(int key, const char* text, int slot)
{
    if (key == -1)
        return;
    char** ptr = &Bindings_160676EE0[key].command[slot];
    if (Bindings_160676EE0[key].down)
    {
        ButtonEvent event;
        event.type = 1;
        event.tick = Call<0x60, int>(Input_14D40B380);
        event.button = key;
        event.data = event.data2 = 0;
        Dispatch_140242970(&event, true);
        Bindings_160676EE0[key].released = true;
    }
    union { char* old; u64 oldBits; };
    old = *ptr;
    if (old)
    {
        if (!strcmp(old, text))
            return;
        Allocator()->Free(old);
        *ptr = nullptr;
    }
    _ReadWriteBarrier();
    size_t size = strlen(text);
    Memory* memory = Allocator();
    int length = int(size);
    s64 capacity = static_cast<s64>(length) + 1;
    char* copy = (*reinterpret_cast<MemoryMethods**>(memory))->Allocate(
        reinterpret_cast<Memory*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(memory)))), capacity);
    Copy_1411BD6D0(copy, text, capacity);
    if (capacity > 0)
        copy[_mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity)) - 1] = 0;
    auto* listener = Listener_14B37C3C0;
    copy[length] = 0;
    *ptr = copy;
    Dirty_1606865D4 = true;
    if (listener)
    {
        using Fn = void (*)(Object*, int, const char*, char*);
        auto notify = reinterpret_cast<Fn*>(listener->methods);
        notify[0x290 / 8](Listener_14B37C3C0, key, Call<0xc8, const char*>(Input_14D40B380, key), copy);
    }
}

