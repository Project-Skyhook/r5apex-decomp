#include "game/server/entity_handle_lookup.h"
#include "mathlib/vector.h"
using namespace ServerHandles;

static FORCEINLINE u8* ResolveEntity(const Entry& slot, u32 handle)
{
    u8* target = slot.entity;
    u32 serial = u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(slot.serial)));
    if (serial != handle >> 16)
        target = nullptr;
    return target;
}

// @decomp va=0x140d2d1e0 size=124 status=cleaned symbol=Helicopter_GetPosition_140D2D1E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Helicopter_GetPosition_140D2D1E0(u8* self, Vector* out)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0x6788);
    u32 low = u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle)));
    if (low != ~0u)
    {
        const Entry& slot = g_EntInfoList_14241F1A8[u16(low)];
        u32 serial = slot.serial;
        if (serial == handle >> 16 && slot.entity)
        {
            u8* target = ResolveEntity(slot, handle);
            Vector position;
            using GetPosition = const Vector* (*)(u8*, Vector*, int);
            void** methods = *reinterpret_cast<void***>(target);
            const Vector& result = *reinterpret_cast<GetPosition>(methods[0x4d0 / 8])(target, &position, 0);
            out->x = result.x;
            out->y = result.y;
            out->z = result.z;
            return true;
        }
    }
    return false;
}
