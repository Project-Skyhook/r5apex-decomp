// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

namespace FileNotificationsScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct alignas(16) Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    Arguments args;
    void (*callback)();
    FORCEINLINE Entry()
    {
        _ReadWriteBarrier();
        _mm_store_si128((__m128i*)&args.memory, _mm_setzero_si128());
        args.growth = 0;
        args.count = 0;
        native = nullptr;
        _mm_store_si128((__m128i*)&help, _mm_setzero_si128());
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 33;
        signature = nullptr;
        code = 0;
    }
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

extern "C" void Callback_1407AEC60();

// @decomp va=0x140e48370 symbol=RegisterFileNotifications_140E48370 status=cleaned name=RegisterFileNotifications subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterFileNotifications_140E48370()
{
    using namespace FileNotificationsScript;
    void* vm = (void*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_ServerVM_14D4EA680));
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Tells the file system that a file at the exact path provided must exist in the currently loading VPK.";
        entry.name = "VPKNotifyFile";
        entry.native = "VPKNotifyFile";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_1407AEC60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
