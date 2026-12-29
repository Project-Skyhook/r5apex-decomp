#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
struct String
{
    char* data;
    size_t capacity;
    s64 grow;
    size_t length;
    ~String()
    {
        length = 0;
        if (grow >= 0 && data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = InitAllocator_140462930();
            g_Allocator_14D40B538->Free(data);
        }
    }
};
struct Pipe { void* read; void* write; };
struct Params { Pipe input, output, error; void* process; String command; int status; };
struct Security { u32 size; void* descriptor; int inherit; };
extern "C" __declspec(dllimport) int CreatePipe(void**, void**, Security*, u32);
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" __declspec(dllimport) void* GetCurrentProcess();
extern "C" __declspec(dllimport) int DuplicateHandle(void*, void*, void*, void**, u32, int, u32);
extern "C" void CUtlString_SetDirect(String*, const char*, size_t);
extern "C" void* Launch_14059F320(void*, Params*, u32, void*);
}

// @decomp va=0x14059f630 symbol=LaunchWithPipes_14059F630 status=cleaned name=LaunchWithPipes subsys=physics
extern "C" DECOMP_NOINLINE void* LaunchWithPipes_14059F630(void* self, const char* command, u32 flags, void* options)
{
    alignas(16) Params params;
    params.command.data = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(&params.command.capacity), _mm_setzero_si128());
    params.command.length = 0;
    CUtlString_SetDirect(&params.command, command, command ? strlen(command) + 1 : 0);
    void* invalid = (void*)-1;
    if (!(flags & 1))
    {
        params.error.write = invalid;
        params.error.read = invalid;
        params.input.write = invalid;
        params.input.read = invalid;
        params.output.write = invalid;
        params.output.read = invalid;
        return Launch_14059F320(self, &params, flags, options);
    }
    Security security;
    security.size = sizeof(security);
    security.inherit = 1;
    security.descriptor = nullptr;
    u32 size = (flags & 16) << 16;
    if (!CreatePipe(&params.output.read, &params.output.write, &security, size))
        return nullptr;
    if (CreatePipe(&params.input.read, &params.input.write, &security, size))
    {
        int ok;
        if (flags & 4)
            ok = CreatePipe(&params.error.read, &params.error.write, &security, size);
        else
        {
            ok = DuplicateHandle(GetCurrentProcess(), params.output.write, GetCurrentProcess(), &params.error.write, 0, 1, 2);
            params.error.read = invalid;
        }
        if (ok)
        {
            void* result = Launch_14059F320(self, &params, flags, options);
            if (result)
                return result;
            CloseHandle(params.error.read);
            CloseHandle(params.error.write);
        }
        CloseHandle(params.input.read);
        CloseHandle(params.input.write);
    }
    CloseHandle(params.output.read);
    CloseHandle(params.output.write);
    return nullptr;
}
