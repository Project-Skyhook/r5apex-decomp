// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include <float.h>
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    void** methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte middle[0x450 - 0x234];
    Vector origin;
};
struct Entry { NPC* entity; unsigned serial; byte pad[36]; };
struct Member { unsigned handle; byte pad[0x38 - 4]; Member* next; };
struct Group { byte pad[0x68]; Member* first; };

struct Saved { unsigned handle; int slot; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" void UpdateOrigin_140D00790(NPC*);

static FORCEINLINE bool Taken(const Saved* saved, int count, int slot)
{
    for (int i = 0; i < count; ++i)
        if (saved[i].slot == slot)
            return true;
    return false;
}
}

// @decomp va=0x140eeac20 symbol=PickFollowerSlots_140EEAC20 status=cleaned name=PickFollowerSlots subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void PickFollowerSlots_140EEAC20(Group* group, const Vector* positions, Saved* saved)
{
    int count = 0;
    for (Member* member = group->first; member; member = member->next)
    {
        union { unsigned handle; struct { unsigned index:16; unsigned serial:16; }; };
        _addcarry_u32(0, 0, member->handle, &handle);
        if (handle == ~0u)
            continue;
        Entry& entry0 = g_Entities_14241F1A8[u16(handle)];
        NPC* found = entry0.serial == (handle >> 16) ? entry0.entity : nullptr;
        _ReadWriteBarrier();
        if (!found)
            continue;
        Entry& entry1 = g_Entities_14241F1A8[_mm_cvtsi128_si32(_mm_cvtsi32_si128(u16(handle)))];
        NPC* npc = entry1.serial == (handle >> 16) ? entry1.entity : nullptr;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(npc->flags >> 11)) & 1)
            UpdateOrigin_140D00790(npc);
        Vector origin = npc->origin;
        float best = FLT_MAX;
        int slot = -1;
        for (int i = 0; i < 3; ++i)
        {
            if (Taken(saved, count, i))
                continue;
            float x = positions[i].x - origin.x;
            float y = positions[i].y - origin.y;
            float z = positions[i].z - origin.z;
            float distance = x*x + y*y + z*z;
            if (best > distance)
            {
                best = distance;
                slot = i;
            }
        }
        saved[count].handle = handle;
        saved[count].slot = slot;
        ++count;
    }
    for (ptrdiff_t i = count; i < 3; ++i)
        saved[i].handle = ~0u;
}
