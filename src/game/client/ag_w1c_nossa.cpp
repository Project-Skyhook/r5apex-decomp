// @decomp-flags /d2SSAOptimizer-
// Client entities (< 200 B): override table integer getters indexed by mode.
#include "tier0/platform.h"

namespace AgW1cNoSSA
{

struct OverrideEntry
{
    s32 val0;
    s32 val1;
    u8 pad08[0x10];
};

struct TargetOwnerVtbl
{
    u8 pad00[0x4b8];
    bool (*IsLocal)(void* self);
};

struct TargetPlayer
{
    TargetOwnerVtbl* vtbl;
    u8 pad08[0x986];
    u8 dirty;
    u8 pad98F[0x2641];
    u32 hTarget;
    u8 pad2FD4[0xabf];
    u8 flagB;
};

struct PackedHandle20
{
    u8 pad00[0x20];
    u32 hPacked;
};

extern "C" u8 __ImageBase;
extern "C" void ThunkTarget_1405CC6F0(u8* self, void* a, void* b);
extern "C" void Player_NotifyTarget_14066CFF0(TargetPlayer* player);

} // namespace AgW1cNoSSA

using namespace AgW1cNoSSA;

// @decomp va=0x1406ce200 symbol=GetOverrideVal0_1406CE200 status=cleaned name=sub_1406ce200 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 GetOverrideVal0_1406CE200(u8* self)
{
    s64 mode = *reinterpret_cast<s32*>(self + 0xa14);
    if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode])
        return reinterpret_cast<const OverrideEntry*>(&__ImageBase + 0x281a0f30)[mode].val0;
    return *reinterpret_cast<s32*>(self + 0xa00);
}

// @decomp va=0x1406ce230 symbol=GetOverrideVal1_1406CE230 status=cleaned name=sub_1406ce230 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 GetOverrideVal1_1406CE230(u8* self)
{
    s64 mode = *reinterpret_cast<s32*>(self + 0xa14);
    if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode])
        return reinterpret_cast<const OverrideEntry*>(&__ImageBase + 0x281a0f30)[mode].val1;
    return *reinterpret_cast<s32*>(self + 0xa04);
}

// @decomp va=0x140715c30 symbol=Shared_Vfunc_140715C30 status=cleaned name=shared_vfunc_715c30 subsys=client_entities
extern "C" DECOMP_NOINLINE void Shared_Vfunc_140715C30(u8* self, void* a, void* b)
{
    if (!(self - 0x10))
        self = nullptr;
    ThunkTarget_1405CC6F0(self, a, b);
}

// @decomp va=0x1406787f0 symbol=Player_SetTargetFromPacked_1406787F0 status=cleaned name=sub_1406787f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Player_SetTargetFromPacked_1406787F0(PackedHandle20* src, TargetPlayer* player)
{
    u32 raw = src->hPacked;
    u32 unpacked;
    if (raw == 0xffffffu)
        unpacked = 0xffffffffu;
    else
        unpacked = (raw & 0x3fffu) | ((raw * 4) & 0xffff0000u);
    if (unpacked == player->hTarget)
        return;
    u32 lo = (unpacked == 0xffffffffu) ? 0xffffu : (unpacked & 0xffffu);
    player->hTarget = lo | (unpacked & 0xffff0000u);
    if (player->vtbl->IsLocal(player) && player->flagB)
    {
        Player_NotifyTarget_14066CFF0(player);
        player->dirty = 1;
    }
}
