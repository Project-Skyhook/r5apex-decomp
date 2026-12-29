// Construct the PIN telemetry header once per session.
#include "vscript/script_instance.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientTelemetryHeader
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
    Buffer()
    {
        memory = nullptr;
        capacity = 0;
        growth = 0;
        size = 0;
    }
    ~Buffer()
    {
        size = 0;
        if (growth >= 0 && memory)
            GetMemAlloc()->Free(memory);
    }
};
struct Setting { byte pad[0x6c]; int enabled; };
extern "C" int created_1685A0090;
extern "C" Setting* option_14232C428;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Serialize_1408F0900(VM*, Buffer*, int);
extern "C" void Log_1408F0EC0(VM*, Buffer*, int);
extern "C" void Grow_1401C8320(Buffer*, s64);
extern "C" void SetHeader_1402730D0(int, int, int, const char*);

// The binding expects numeric VM arguments.
static FORCEINLINE int ReadInt(const Value& arg, u32 type)
{
    int result;
    if (type & 0x04000000)
        result = type == 0x05000004 ? int(arg.number) : arg.integer;
    return result;
}
}
using namespace ClientTelemetryHeader;

// @decomp va=0x1408d5450 symbol=CreateHeader_1408D5450 status=matched name=Telemetry_CreatePINHeader subsys=client_entities
extern "C" DECOMP_NOINLINE int CreateHeader_1408D5450(VM* vm)
{
    if (created_1685A0090)
    {
        Error_1408DDB70("Already created PIN telemetry header");
        return 0;
    }
    const auto* args = vm->args;
    const auto firstType = args[1].type;
    created_1685A0090 = 1;
    int first = ReadInt(args[1], firstType);
    int second = ReadInt(args[2], args[2].type);
    Buffer data;
    Serialize_1408F0900(vm, &data, 0);
    if (option_14232C428->enabled)
    {
        Buffer info;
        Log_1408F0EC0(vm, &info, 0);
    }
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
    SetHeader_1402730D0(0, first, second, data.memory);
    return 0;
}


