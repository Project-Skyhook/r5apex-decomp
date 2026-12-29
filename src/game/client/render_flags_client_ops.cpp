#include "tier0/platform.h"
#include <intrin.h>

namespace {
struct RenderEntity { u8 pad[0x741]; bool renderable; u16 index; };
// Each entity occupies two eight-byte cells. The flags live in the first.
struct RenderCell { u32 flags; u8 reserved[4]; };
}

extern "C" RenderCell g_RenderRecords_164352B64[];
extern "C" void SQ_FieldError_8DDB70(const char*, ...);

// @decomp va=0x140624cb0 symbol=DisableRenderWithCockpit_624CB0 status=cleaned name=DisableRenderWithCockpit subsys=client_entities
extern "C" DECOMP_NOINLINE void DisableRenderWithCockpit_624CB0(RenderEntity* entity)
{
    if (!entity->renderable)
        return SQ_FieldError_8DDB70("DisableRenderWithCockpit called on an entity that isn't renderable.\n");
    u64 index = entity->index;
    u64 cell;
    _addcarry_u64(0, index, index, &cell);
    g_RenderRecords_164352B64[cell].flags &= ~0x2000000u;
}

// @decomp va=0x140624d10 symbol=DisableRenderWithHud_624D10 status=cleaned name=DisableRenderWithHud subsys=client_entities
extern "C" DECOMP_NOINLINE void DisableRenderWithHud_624D10(RenderEntity* entity)
{
    if (!entity->renderable)
        return SQ_FieldError_8DDB70("DisableRenderWithHud called on an entity that isn't renderable.\n");
    u64 index = entity->index;
    u64 cell;
    _addcarry_u64(0, index, index, &cell);
    g_RenderRecords_164352B64[cell].flags &= ~0x8000000u;
}

// @decomp va=0x140624da0 symbol=DisableRenderWithViewModelsNoZoom_624DA0 status=cleaned name=DisableRenderWithViewModelsNoZoom subsys=client_entities
extern "C" DECOMP_NOINLINE void DisableRenderWithViewModelsNoZoom_624DA0(RenderEntity* entity)
{
    if (!entity->renderable)
        return SQ_FieldError_8DDB70("DisableRenderWithViewModelsNoZoom called on an entity that isn't renderable.\n");
    u64 index = entity->index;
    u64 cell;
    _addcarry_u64(0, index, index, &cell);
    g_RenderRecords_164352B64[cell].flags &= ~0x10000000u;
}
