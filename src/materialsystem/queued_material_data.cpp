// CMaterialSystem queued material data submission helpers
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace MaterialQueueData
{
struct Context
{
    u8 reserved[0x100];
    void* immediate;
};

struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

struct Point { float xyz[3]; };
struct Transform { float rows[3][4]; };
struct alignas(16) Bounds { float corners[2][4]; };
extern "C" void* Allocate_1403DE730(u32 size, u32 alignment);
template<class T>
static FORCEINLINE T* Copy(const T* input)
{
    if (!input)
        return nullptr;
    u32 alignment;
    _addcarry_u32(0, alignof(T), 0, &alignment);
    T* copy = static_cast<T*>(Allocate_1403DE730(alignment + sizeof(T) - alignof(T), alignment));
    *copy = *input;
    return copy;
}
}
using namespace MaterialQueueData;

extern "C" void Play_1402A0370(CommandBuffer*);
extern "C" void Dispatch_14041FA20(const Point*);

// @decomp va=0x1403c60c0 symbol=QueueMaterialData_155 status=cleaned name=CMaterialSystem::vfunc_155 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueMaterialData_155(void*, const Point* input)
{
    struct Command
    {
        decltype(&Dispatch_14041FA20) execute;
        Point* value;
    };
    Point* copy = Copy(input);
    auto* cmd = Reserve<Command>(Play_1402A0370);
    cmd->execute = Dispatch_14041FA20;
    cmd->value = copy;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Dispatch_14041FA40(const Transform*);

// @decomp va=0x1403c6140 symbol=QueueMaterialData_156 status=cleaned name=CMaterialSystem::vfunc_156 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueMaterialData_156(void*, const Transform* input)
{
    struct Command
    {
        decltype(&Dispatch_14041FA40) execute;
        Transform* value;
    };
    Transform* copy = Copy(input);
    auto* cmd = Reserve<Command>(Play_1402A0370);
    cmd->execute = Dispatch_14041FA40;
    cmd->value = copy;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Play_1403CB560(CommandBuffer*);
extern "C" void Dispatch_14041E2E0(const Bounds*, float x, float y);

// @decomp va=0x1403c6240 symbol=QueueMaterialData_158 status=cleaned name=CMaterialSystem::vfunc_158 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueMaterialData_158(void*, const Bounds* input, float x, float y)
{
    struct Command
    {
        decltype(&Dispatch_14041E2E0) execute;
        Bounds* value;
        float x, y;
    };
    Bounds* copy = Copy(input);
    auto* cmd = Reserve<Command>(Play_1403CB560);
    cmd->execute = Dispatch_14041E2E0;
    cmd->value = copy;
    cmd->x = x;
    cmd->y = y;
    Commit_1403DF1B0(sizeof(Command));
}
