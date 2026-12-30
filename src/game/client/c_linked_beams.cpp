#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

namespace
{
struct BeamSetting { u8 reserved[0x6c]; int value; };
extern "C" BeamSetting* g_BeamOverride_1422DE238;
extern "C" u8 g_BeamManager_1422DE290;
extern "C" void DrawBeam_14076CD00(void*, void*, void*);
}

// @decomp va=0x140769d30 symbol=DrawLinkedBeam_140769D30 status=cleaned name=DrawLinkedBeam subsys=client_entities
extern "C" DECOMP_NOINLINE int DrawLinkedBeam_140769D30(u8* self, void* context)
{
    if (!g_BeamOverride_1422DE238->value)
    {
        s64 i = 0;
        auto* children = reinterpret_cast<u32*>(self + 0x110);
        for (; i < 10; ++i, ++children)
        {
            u8* child = ResolveClientHandle(*children);
            if (!child)
                continue;
            using GetSub = void* (*)(void*);
            using ShouldSkip = bool (*)(void*);
            void* sub = (*reinterpret_cast<GetSub**>(child))[0x110 / 8](child);
            if (sub && (*reinterpret_cast<ShouldSkip**>(sub))[0x140 / 8](sub))
                return 0;
        }
    }
    DrawBeam_14076CD00(&g_BeamManager_1422DE290, context, self - 0x10);
    return 0;
}
