#include "game/server/entity_handle_lookup.h"

using namespace ServerHandles;
extern "C" void NotifyContact_140C380A0(void*, u8*);

// @decomp va=0x140d7c790 size=102 symbol=BoneFollower_NotifyContact_140D7C790 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void BoneFollower_NotifyContact_140D7C790(u8* self, void* contact, void* first, void* second)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x3a0);
    u8* owner;
    if (h != ~0u)
    {
        const Entry& slot = g_EntInfoList_14241F1A8[u16(h)];
        owner = slot.serial == h >> 16
            ? reinterpret_cast<u8*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(slot.entity))))
            : nullptr;
    }
    else
        owner = nullptr;
    if (owner)
    {
        void** methods = *reinterpret_cast<void***>(owner);
        using Notify = void (*)(u8*, void*, void*, void*);
        reinterpret_cast<Notify>(methods[0x1f0 / 8])(owner, contact, first, second);
        return;
    }
    if (*reinterpret_cast<u32*>(self + 0x4a8) <= 0 && self[0x4a4])
        NotifyContact_140C380A0(contact, self);
}
