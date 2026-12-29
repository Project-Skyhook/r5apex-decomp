// Serialize the two script values belonging to a named PIN event.
#include "vscript/script_instance.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace PinEvent
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

using namespace ScriptBinding;
struct Buffer
{
    char* memory;
    s64 capacity;
    s64 growth;
    s64 size;
    Buffer() = default;
    explicit Buffer(bool) 
    {
        memory = nullptr;
        capacity = 0;
        growth = 0;
        size = 0;
    }
    ~Buffer()
    {
        size = 0;
        if (growth >= 0)
        {
            if (memory)
            {
                GetMemAlloc()->Free(memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Setting { byte pad[0x6c]; int enabled; };
extern "C" int created_169509718;
extern "C" Setting* option_1423947C8;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Serialize_1408F0900(VM*, Buffer*, int);
extern "C" void Log_140C804E0(VM*, Buffer*, int);
extern "C" void Grow_1401C8320(Buffer*, s64);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& result)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    result = arg.stringObject + 0x40;
}
extern "C" void Send_140273F70(int, const char*, const char*, const char*);

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = u32(_mm_cvtsi128_si64(_mm_cvtsi64_si128(vm->top-1)));
    u64 address;
    _addcarry_u64(0, u64(index)*16, u64(vm->stack), &address);
    Value& slot = *(Value*)address;
    vm->top = index;
    u32 flag = slot.type & 0x08000000;
    slot.tag = 0x1000001;
    if (flag)
    {
        RefCounted* object = slot.object;
        slot.object = nullptr;
        if (!--object->refs)
            object->Release();
    }
    else
        slot.object = nullptr;
}

static FORCEINLINE char* Text(Buffer& data)
{
    if (!data.size)
    {
        data.size = 1;
        if (data.capacity < 1)
        {
            Grow_1401C8320(&data, 1 - data.capacity);
            if (data.capacity < 1)
                data.size = data.capacity;
        }
        data.memory[0] = 0;
    }
    return data.memory;
}
}
using namespace PinEvent;

// @decomp va=0x140c687a0 symbol=AddEvent_140C687A0 status=matched name=sub_140c687a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int AddEvent_140C687A0(VM* __restrict vm, void*, void*)
{
    if (!created_169509718)
    {
        Error_1408DDB70("Must create PIN telemetry header before adding events");
        return 0;
    }
    const char* name = nullptr;
    Name(vm, 1, name);
    if (strlen(name) > 64)
    {
        Error_1408DDB70("Event name is too long: \"%s\"", name);
        return 0;
    }
    Buffer last, first;
    last.memory = nullptr; last.capacity = 0;
    last.growth = 0;
    first.memory = nullptr; first.capacity = 0;
    first.growth = 0;
    last.size = 0;
    first.size = 0;
    vm = (VM*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)vm));
    if (option_1423947C8->enabled)
    {
        Value* stack = vm->stack;
        u32 top = vm->top;
        Value& arg = stack[top - 2];
        vm->top = top + 1;
        Value& dest = stack[top];
        if (arg.type & 0x08000000)
            ++arg.object->refs;
        ReplaceSlot(dest, arg);
        Buffer debugFirst(true);
        Log_140C804E0(vm, &debugFirst, 1);
        Pop(vm);
        Buffer debugLast(true);
        Log_140C804E0(vm, &debugLast, 1);
    }
    Serialize_1408F0900(vm, &last, 0);
    Pop(vm);
    Serialize_1408F0900(vm, &first, 0);
    Send_140273F70(1, name, Text(first), Text(last));
    return 0;
}

