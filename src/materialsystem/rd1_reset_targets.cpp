// Source Engine materialsystem: ResetAndReleaseRenderTargets implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};
struct ResetTargetCommand
{
    void (*execute)(u16, u16);
    union
    {
        u64 storage;
        struct
        {
            int target;
            u16 handle;
        } args;
    };
};
struct Texture
{
    void** methods;
};
struct MaterialTree
{
    u8 padding[0xa0];
    Texture* specialTargets[64];
};
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" void Play_1403E7060(CommandBuffer*);
extern "C" void CopyRTSlot(u16, u16);
extern "C" const int g_ResetTargetIds_14135DF70[5];
extern "C" const int g_ReleaseTargetIds_14135DF90[6];
extern "C" MaterialTree g_MaterialTree_141986B60;
}

// @decomp va=0x1403e4ee0 symbol=ResetAndReleaseRenderTargets_1403E4EE0 status=cleaned name=ResetAndReleaseRenderTargets subsys=rendering
extern "C" DECOMP_NOINLINE void ResetAndReleaseRenderTargets_1403E4EE0()
{
    for (int id : g_ResetTargetIds_14135DF70)
    {
        constexpr u32 bytes = sizeof(ResetTargetCommand);
        CommandBuffer* buffer = Reserve_1403DE660(Play_1403E7060, bytes, bytes - 9);
        auto* command = reinterpret_cast<ResetTargetCommand*>(buffer->data + buffer->writeOffset);
        std::memset(&command->storage, 0, sizeof(command->storage));
        command->execute = CopyRTSlot;
        command->args.target = id;
        command->args.handle = 0;
        Commit_1403DF1B0(bytes);
    }

    for (int id : g_ReleaseTargetIds_14135DF90)
    {
        Texture* texture = g_MaterialTree_141986B60.specialTargets[id];
        if (texture)
        {
            reinterpret_cast<void (*)(Texture*, int)>(texture->methods[0x78 / 8])(texture, -1);
            g_MaterialTree_141986B60.specialTargets[id] = nullptr;
        }
    }
}

