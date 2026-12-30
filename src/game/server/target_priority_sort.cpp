// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct TargetEntry
{
    u32 m_field_00;         // 0x00
    s32 m_iPriority;        // 0x04
    struct OriginHolder* m_pHolder; // 0x08
    u32 m_field_10;         // 0x10
    float m_flDistSq;       // 0x14
};

struct OriginHolder
{
    u32 m_field_00;
    Vector m_vecOrigin;     // 0x04
};

class CBaseEntity
{
public:
    u8 pad_00[0x230];
    u32 m_iEFlags;          // 0x230
    u8 pad_234[0x450 - 0x234];
    Vector m_vecAbsOrigin;  // 0x450
};

extern "C" void CalcAbsolutePosition_140D00790(CBaseEntity* ent);

} // namespace

// @decomp va=0x140ca69f0 symbol=SortTargetsByPriorityAndDist_140CA69F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SortTargetsByPriorityAndDist_140CA69F0(CBaseEntity* self, TargetEntry* entries, s32* __restrict indices, s32 count)
{
    if (u8(self->m_iEFlags >> 11) & 1)
        CalcAbsolutePosition_140D00790(self);

    for (s32 i = 0; i < count; ++i)
    {
        const Vector& p = entries[i].m_pHolder->m_vecOrigin;
        float dx = self->m_vecAbsOrigin.x - p.x;
        float dy = self->m_vecAbsOrigin.y - p.y;
        float dz = self->m_vecAbsOrigin.z - p.z;
        entries[i].m_flDistSq = dy * dy + dx * dx + dz * dz;
    }

    for (s32 i = 1; i < count; ++i)
    {
        s32 key = indices[i];
        s32 j = i;
        while (j > 0)
        {
            s32 prev = indices[j - 1];
            const TargetEntry& entry = entries[key];
            s32 keyPri = entry.m_iPriority;
            s32 prevPri = entries[prev].m_iPriority;
            if (keyPri < prevPri || (keyPri == prevPri && entry.m_flDistSq > entries[prev].m_flDistSq))
                break;
            indices[j] = prev;
            --j;
        }
        indices[j] = key;
    }
}
