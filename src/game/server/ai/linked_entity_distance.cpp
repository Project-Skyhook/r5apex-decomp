// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "game/server/entity_handle_lookup.h"

template<bool KeepHandle = false>
static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (KeepHandle ? !ServerHandles::IsAssigned(handle) : handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

extern "C" void UpdateAbsPosition_140D00790(u8*);

static FORCEINLINE const Vector& Origin(u8* entity)
{
    u8 flags = u8(*reinterpret_cast<u32*>(entity + 0x230) >> 11);
    if (flags & 1)
        UpdateAbsPosition_140D00790(entity);
    return *reinterpret_cast<Vector*>(entity + 0x450);
}

// @decomp va=0x140e85d50 symbol=IsLinkedEntityDistant_140E85D50 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsLinkedEntityDistant_140E85D50(u8* self)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0x50);
    if (!ResolveOwner<true>(handle))
        return false;
    auto& info = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    u8* entity = info.serial == handle >> 16 ? info.entity : nullptr;
    const Vector& target = Origin(entity);
    const Vector& owner = Origin(*reinterpret_cast<u8**>(self + 8));
    const float dx = owner.x;
    _ReadBarrier();
    const float dy = owner.y;
    const float dz = owner.z;
    const float y = dy - target.y;
    const float z = dz - target.z;
    const float x = dx - target.x;
    if (x * x + y * y + z * z > 900.0f * 900.0f)
    {
        _ReadBarrier();
        return true;
    }
    return false;
}
