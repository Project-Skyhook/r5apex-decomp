// Source Engine particles: item list processing and ring buffer helpers.
#include "tier0/platform.h"

namespace
{
struct Item250_w4j
{
    void* ptr08;
    s32   res10;
    u32   pad0c;
    u8    data18[0x240];
};
static_assert(sizeof(Item250_w4j) == 0x250, "Item250_w4j size");

struct List250_w4j
{
    s32         count;
    u32         pad04;
    Item250_w4j items[1];
};
} // namespace

extern "C" {
extern u8  g_ringBuf_169903df0[];
extern s32 g_ringIdx_16981cfe0;
s32 __fastcall ProcessItem_140f65700(void* ptr, void* data);
void* __fastcall RingInit_140b2bd50(s32 idx);
void __fastcall RingFill_140b2cda0(void* self, void* dst, u32 bytes);
void __fastcall DoorDetach_140ddd200(u8* ent, u8* door, u32 zero);
void __fastcall DoorClear_140d7ad70(u8* member);
void __fastcall DoorPost_140cf7b80(u8* door);
}

namespace
{
struct EntSlot_pm
{
    void* ent;
    u32   serial;
    u32   pad0c;
    u8    pad10[0x20];
};
static_assert(sizeof(EntSlot_pm) == 0x30, "EntSlot_pm size");
} // namespace

extern "C" extern EntSlot_pm g_entList_14241f1a8[];

static FORCEINLINE u8* GetEnt_pm(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot_pm* e = &g_entList_14241f1a8[h & 0xffffu];
    return (e->serial == (h >> 16)) ? static_cast<u8*>(e->ent) : nullptr;
}

// @decomp va=0x140f6d300 symbol=ProcessList250_140F6D300 status=cleaned name=sub_140f6d300 subsys=particles
extern "C" DECOMP_NOINLINE void ProcessList250_140F6D300(void* /*self*/, List250_w4j* list)
{
    for (s32 i = 0; i < list->count; ++i)
    {
        void* p = list->items[i].ptr08;
        list->items[i].res10 = ProcessItem_140f65700(p, &list->items[i].data18);
    }
}

// @decomp va=0x140b2d120 symbol=RingGetSlot_140B2D120 status=cleaned name=sub_140b2d120 subsys=particles
extern "C" DECOMP_NOINLINE void* RingGetSlot_140B2D120(u8* self)
{
    if (*reinterpret_cast<s32*>(self) == 0)
        return RingInit_140b2bd50(*reinterpret_cast<s32*>(self + 8));
    g_ringIdx_16981cfe0 = static_cast<s32>(static_cast<u32>(g_ringIdx_16981cfe0 + 1) % 3u);
    RingFill_140b2cda0(self, g_ringBuf_169903df0 + static_cast<s64>(g_ringIdx_16981cfe0) * 0x100, 0x100);
    return g_ringBuf_169903df0 + static_cast<s64>(g_ringIdx_16981cfe0) * 0x100;
}

// @decomp va=0x140b7a540 symbol=CPropDoor_vfunc_134 status=cleaned name=CPropDoor::vfunc_134 subsys=particles
extern "C" DECOMP_NOINLINE void CPropDoor_vfunc_134(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x13d4);
    if (GetEnt_pm(h))
        DoorDetach_140ddd200(GetEnt_pm(h), self, 0);
    *reinterpret_cast<u32*>(self + 0x13d4) = 0xffffffffu;
    DoorClear_140d7ad70(self + 0x12f8);
    DoorPost_140cf7b80(self);
}
