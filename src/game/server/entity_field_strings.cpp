#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFields
{
extern "C"
{
    extern u8 g_FieldDefs_165C41D60[];
    bool CheckFieldMode_140FFD790(u8* self);
    void ApplyFieldString_141010BA0(u8* self, const char* s, bool inv);
}

// @decomp va=0x140c79fd0 size=273 symbol=Entity_ApplyFieldStrings_140C79FD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ApplyFieldStrings_140C79FD0(u8* self, u16 typeId)
{
    // Preserve the field type across the primary and grouped string callbacks.
    u32 id;
    _addcarry_u32(0, typeId, 0, &id);
    typeId = u16(id);
    u8* base = *reinterpret_cast<u8**>(self + 0x15a8);
    u16 off = *reinterpret_cast<u16*>(g_FieldDefs_165C41D60 + static_cast<u64>(typeId) * 32 + 0x14);
    const char* s = *reinterpret_cast<const char**>(base + off + 0x1300);
    if (s && s[0] != '\0')
        ApplyFieldString_141010BA0(self, s, !CheckFieldMode_140FFD790(self));
    for (u64 g = 0; g < *reinterpret_cast<u32*>(base + 0x4550); ++g)
    {
        u16* desc = reinterpret_cast<u16*>(base + 0x2450 + g * 8);
        for (u64 i = 0; i < desc[2]; ++i)
        {
            u8* entry = base + (desc[1] + 0x255 + i) * 16;
            if (*reinterpret_cast<u16*>(entry) != typeId)
                continue;
            const char* str = reinterpret_cast<const char*>(base + 0x6f8 + *reinterpret_cast<u16*>(entry + 4));
            if (str && str[0] != '\0')
                ApplyFieldString_141010BA0(self, str, !CheckFieldMode_140FFD790(self));
        }
    }
}

}
