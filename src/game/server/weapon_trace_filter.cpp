#include <intrin.h>
#include "game/server/entity_handle_lookup.h"

using namespace ServerHandles;
extern "C" bool CTraceFilterEntity_ShouldHit_140C41890(u8*, u8*);
extern "C" bool IsFriendlyTeam_Impl(int, int);

// @decomp va=0x141016820 size=158 symbol=WeaponTrace_ShouldHit_141016820 status=cleaned name=WeaponTrace_ShouldHit subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponTrace_ShouldHit_141016820(u8* self, u8* other)
{
    if (!CTraceFilterEntity_ShouldHit_140C41890(self, other))
        return false;
    if (other)
    {
        u8* owner = *reinterpret_cast<u8**>(self + 0xd8);
        if (owner)
        {
            u32 handle = *reinterpret_cast<u32*>(owner + 0x3a0);
            if (IsAssigned(handle))
            {
                Entry& entry = g_EntInfoList_14241F1A8[u16(handle)];
                u32 serial = entry.serial;
                u8* entity = nullptr;
                if (serial == handle >> 16 && (entity = entry.entity))
                {
                    owner = entity;
                    u32 copy;
                    _addcarry_u32(0, 0, handle >> 16, &copy);
                    if (serial != copy)
                        owner = nullptr;
                }
            }
            u64 otherValue;
            _addcarry_u64(0, reinterpret_cast<u64>(other), 0, &otherValue);
            other = reinterpret_cast<u8*>(otherValue);
            if (owner && IsFriendlyTeam_Impl(*reinterpret_cast<int*>(owner + 0x594), *reinterpret_cast<int*>(other + 0x594)))
                return false;
        }
    }
    return true;
}
