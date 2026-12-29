// Source Engine particles: QueueSpriteDraw implementation.
#include "tier0/platform.h"

namespace
{
struct CommandBuffer
{
    void* reserved;
    byte* data;
    u32 offset;
};
struct SpriteCommand
{
    void (*execute)(void*, u32, void*, u32, u32);
    void* particles;
    union { u32 count; volatile u64 countStorage; };
    void* view;
    union
    {
        struct { u32 start, flags; };
        volatile u64 boundsStorage;
    };
};
static_assert(sizeof(SpriteCommand) == 0x28, "sprite command size");

extern "C" void Play_140B06A30(CommandBuffer*);
extern "C" void DrawParticleSprites_140AF4650(void*, u32, void*, u32, u32);
extern "C" CommandBuffer* (*g_TaskAlloc_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
extern "C" void (*g_TaskSubmit_14C1DF328)(u32);
}

// @decomp va=0x140b00be0 symbol=QueueSpriteDraw_140B00BE0 status=cleaned name=QueueSpriteDraw subsys=particles
extern "C" DECOMP_NOINLINE void QueueSpriteDraw_140B00BE0(void*, void* particles, u32 count, void* view,
    u32 start, u32 flags)
{
    CommandBuffer* buffer = g_TaskAlloc_14C1DF318(Play_140B06A30, sizeof(SpriteCommand), 7);
    auto* command = reinterpret_cast<SpriteCommand*>(buffer->data + buffer->offset);
    command->countStorage = 0;
    command->boundsStorage = 0;
    command->execute = DrawParticleSprites_140AF4650;
    command->start = start;
    command->flags = flags;
    command->particles = particles;
    command->count = count;
    command->view = view;
    g_TaskSubmit_14C1DF328(sizeof(SpriteCommand));
}
