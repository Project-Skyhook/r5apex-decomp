#include <cstring>
#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>

namespace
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
};
extern "C" ClientLeafSystem g_LeafSystem_16434FF20;
extern "C" u32 g_NextRenderable_16434FF4C;
extern "C" u32 g_RenderableGroups_16434FF50;
extern "C" CRITICAL_SECTION g_RenderableLock_164323518;
extern "C" byte g_RenderableType_142888EE0;
extern "C" byte g_ParticleType_142889780;
extern "C" void* DynamicCast_14119FA5C(void*, int, const void*, const void*, int);
extern "C" void Warning_1408DDC70(const char*, ...);
}

// @decomp va=0x1405c86d0 symbol=AllocateRenderSlot_1405C86D0 status=cleaned name=AllocateRenderSlot subsys=client_entities
extern "C" DECOMP_NOINLINE u16 AllocateRenderSlot_1405C86D0()
{
    EnterCriticalSection(&g_RenderableLock_164323518);
    u32 group = g_NextRenderable_16434FF4C >> 6;
    u16 index;
    u64 available;
    for (; group < 128; ++group)
    {
        available = ~static_cast<u64>(g_LeafSystem_16434FF20.occupied[group]);
        if (available)
            goto allocateSlot;
    }

    for (const auto* entry = g_LeafSystem_16434FF20.renderables;
         reinterpret_cast<intptr_t>(entry) < reinterpret_cast<intptr_t>(g_LeafSystem_16434FF20.renderables + 8192); ++entry)
    {
        ClientRenderable* renderable = entry->renderable;
        if (renderable && !DynamicCast_14119FA5C(renderable, 0, &g_RenderableType_142888EE0, &g_ParticleType_142889780, 0))
        {
            if (Model* model = renderable->methods->GetModel(renderable))
                model->methods->Report(model);
        }
    }
    Warning_1408DDC70("More than %u potentially visible objects, check log for details!\n", 8192u);

    index = 0xffff;
unlock:
    LeaveCriticalSection(&g_RenderableLock_164323518);
    return index;

allocateSlot:
    {
        const u32 bit = static_cast<u32>(__popcnt64((available - 1) & ~available));
        const u32 slot = (group << 6) + bit;
        g_NextRenderable_16434FF4C = slot + 1;

        RenderableSlot& entry = g_LeafSystem_16434FF20.renderables[slot];
        entry.next = 0xffff;
        entry.renderable = nullptr;
        entry.flags = 0x100008;
        VisibilitySlot& visibility = g_LeafSystem_16434FF20.visibility[slot];
        std::memset(&visibility, 0, sizeof(visibility));
        visibility.fraction = -1.0f;

        g_LeafSystem_16434FF20.occupied[group] |= 1ull << bit;
        _ReadWriteBarrier();
        if (g_RenderableGroups_16434FF50 <= group)
            g_RenderableGroups_16434FF50 = group + 1;
        index = static_cast<u16>(slot);
        goto unlock;
    }
}
