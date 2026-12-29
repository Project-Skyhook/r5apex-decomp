// Joint/batch list update and client weapon viewmodel helpers.
#include "tier0/platform.h"

namespace {

struct Item250_w3j {
    void* ptr08;
    s32   res10;
    u32   pad0c;
    u8    data18[0x240];
};
static_assert(sizeof(Item250_w3j) == 0x250, "Item250_w3j size");

struct List250_w3j {
    s32         count;
    u32         pad04;
    Item250_w3j items[1];
};

struct GlobalVars_w3j {
    u8 pad00[0x3c];
    s32 mode3c;
};

} // namespace

extern "C" {
s32 __fastcall ProcessItem_140A8BE10_w3jt(void* ptr, void* data);
extern GlobalVars_w3j* g_pGlobals_w3jwf2;
void __fastcall SyncAnim_140623050_w3jwf2(u8* self);
u8 __fastcall TryUpdate_1408E6440_w3jwf2(u32 a, void* b, void* c, u8 d, u8 e, u32 f);
void __fastcall PostUpdate_140A584F0_w3jwf2(u8* self);
}

// @decomp va=0x140aa4a20 size=89 status=cleaned symbol=Weapon_ProcessBatch_w3j
extern "C" DECOMP_NOINLINE void Weapon_ProcessBatch_w3j(void* /*self*/, List250_w3j* list) {
    for (s32 i = 0; i < list->count; ++i) {
        void* p = list->items[i].ptr08;
        list->items[i].res10 = ProcessItem_140A8BE10_w3jt(p, &list->items[i].data18);
    }
}

// @decomp va=0x140a5bfa0 size=100 status=cleaned symbol=C_Wpn_UpdateViewmodel_w3j
extern "C" DECOMP_NOINLINE void C_Wpn_UpdateViewmodel_w3j(u8* self) {
    SyncAnim_140623050_w3jwf2(self);
    u32 id = *reinterpret_cast<u32*>(self + 0x168c);
    void* info = *reinterpret_cast<void**>(self + 0x16b8);
    s32 mode = g_pGlobals_w3jwf2->mode3c;
    if (TryUpdate_1408E6440_w3jwf2(id, info, self + 0x1870, mode == 3, mode == 2, 0)) {
        PostUpdate_140A584F0_w3jwf2(self);
    }
}
