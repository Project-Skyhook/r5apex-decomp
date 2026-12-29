// Source Engine particles: find first rejecting entity in handle list.
#include "tier0/platform.h"

namespace AgW4nPartFindRej
{
struct EntInfo48
{
    u8* entity;
    u32 serial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct HandleList
{
    u8 pad00[0x08];
    u32 handles[9];
};

extern "C" EntInfo48 g_EntList_14241F1A8[];
extern "C" bool CheckEnt_140B52D20(HandleList* self, u8* ent);

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle != 0xFFFFFFFFu)
    {
        EntInfo48& s = g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (s.serial == (handle >> 16))
            return s.entity;
    }
    return nullptr;
}
} // namespace AgW4nPartFindRej

using namespace AgW4nPartFindRej;

// @decomp va=0x140b52db0 size=146 status=cleaned symbol=HandleList_FindRejected_140B52DB0 name=sub_140b52db0 subsys=particles
extern "C" DECOMP_NOINLINE u8* HandleList_FindRejected_140B52DB0(HandleList* self, signed char count)
{
    s64 n = count;
    for (s64 i = 0; i < n; ++i)
    {
        u8* ent = ResolveHandle(self->handles[static_cast<s32>(i)]);
        if (ent && !CheckEnt_140B52D20(self, ent))
            return ent;
    }
    return nullptr;
}
