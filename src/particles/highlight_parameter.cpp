#include "game/server/weapon_clip_network.h"
#include "mathlib/vector.h"
#include <cstring>

struct Highlight
{
    u8 pad[0x120];
    u32 data[48];
    u8 reserved[0x218 - 0x1e0];
    s32 activeGroup;
};

extern "C" bool EnableHighlighting_140B5A1E0(Highlight*);
extern "C" void HighlightEntity_OnActiveChanged_140B5A260(Highlight*);
extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x140b5a6f0 symbol=Highlight_SetParameter_140B5A6F0 status=cleaned name=Highlight_SetParameter subsys=particles
extern "C" DECOMP_NOINLINE void Highlight_SetParameter_140B5A6F0(Highlight* self, u32 group, u32 slot, const Vector* value)
{
    if (group <= 7)
    {
        if (slot <= 1)
        {
            if (!EnableHighlighting_140B5A1E0(self))
                return;
            const s32 slotIndex = static_cast<s32>(slot + group * 2);
            const s64 firstComponent = static_cast<s64>(slotIndex) * 3;
            if (std::memcmp(&self->data[firstComponent], value, 2 * sizeof(float)) != 0 ||
                std::memcmp(&self->data[firstComponent + 2], &value->z, sizeof(float)) != 0)
            {
                NetworkScript::MarkNetworkChange(reinterpret_cast<u8*>(self) + 0x58);
                std::memcpy(&self->data[firstComponent], &value->x, sizeof(float));
                std::memcpy(&self->data[firstComponent + 1], &value->y, sizeof(float));
                std::memcpy(&self->data[firstComponent + 2], &value->z, sizeof(float));
            }
            if (static_cast<s32>(group) == self->activeGroup)
                HighlightEntity_OnActiveChanged_140B5A260(self);
        }
        else
        {
            Warning_1408DDB70("Highlight: function parameter id should be >= 0 and < %d. Actual value is %d.\n",
                             2, static_cast<s32>(slot));
        }
    }
    else
    {
        Warning_1408DDB70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n",
                         8, static_cast<s32>(group));
    }
}
