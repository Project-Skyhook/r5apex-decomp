#pragma once
#include "tier0/platform.h"

namespace ClientLeaves
{
struct Model;
struct ClientRenderable
{
    struct Methods
    {
        void* reserved;
        Model* (*GetModel)(ClientRenderable*);
    }* methods;
};
struct Model
{
    struct Methods
    {
        void* reserved[6];
        void (*Report)(Model*);
    }* methods;
};
struct RenderableSlot
{
    ClientRenderable* renderable;
    u16 next;
    u16 reserved;
    u32 flags;
};
struct VisibilitySlot
{
    u32 timestamp;
    float fraction;
    u64 mask;
};
struct ClientLeafSystem
{
    byte reserved[0x38];
    s64 occupied[128];
    byte reserved438[0x2c38 - 0x438];
    RenderableSlot renderables[8192];
    byte reserved22C38[0xa2c40 - 0x22c38];
    VisibilitySlot visibility[8192];
    byte reservedC2C40[0x126cc8 - 0xc2c40];
    u16 dirty[8192];
};
extern "C" ClientLeafSystem g_LeafSystem_16434FF20;
static_assert(sizeof(RenderableSlot) == 0x10, "Renderable stride");
static_assert(offsetof(ClientLeafSystem, renderables) == 0x2c38, "Renderable array");
static_assert(offsetof(ClientLeafSystem, dirty) == 0x126cc8, "Dirty queue");
extern "C" volatile long g_DirtyEdictCount_16447ABE8;
}
