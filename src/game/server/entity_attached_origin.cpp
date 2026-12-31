#include "mathlib/vector.h"
#include "game/server/entity_handle_lookup.h"
#include <string.h>
namespace
{
extern "C" void UpdateEntBounds_140D00790(u8*);
static FORCEINLINE u8* ResolveHandle(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    ServerHandles::Entry& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}
}

// @decomp va=0x140dcfa90 size=157 symbol=Entity_GetAttachedAbsOrigin_140DCFA90 status=cleaned name=sub_140dcfa90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_GetAttachedAbsOrigin_140DCFA90(
    u8* self, u8* ent, u8* a3, Vector4D* out)
{
    (void)self;
    (void)a3;
    if (ResolveHandle(*reinterpret_cast<u32*>(ent + 0x310)) == nullptr)
    {
        memset(out, 0, sizeof(*out));
        return;
    }
    if (static_cast<u8>(*reinterpret_cast<u32*>(ent + 0x230) >> 11) & 1)
        UpdateEntBounds_140D00790(ent);
    Vector value = *reinterpret_cast<Vector*>(ent + 0x450);
    out->y = value.y;
    out->z = value.z;
    out->x = value.x;
}
