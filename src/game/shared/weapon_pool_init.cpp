// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <utility>
#include <intrin.h>

namespace
{
#pragma pack(push, 4)
struct Slot
{
    int index, reserved;
    u64 values[6];
    int count, pad;
    u64 data;
    int mode, pad2;
    u64 context, handles, scale;
    int status;
    u64 next;
    u8 enabled, pad3[3];
    u64 owner;
    int active;
    u64 state;
    int flags;
    u8 ready, pad4[3];
    int target;
    u8 pad5[12];
    u8 valid, pad6[11];

    FORCEINLINE void Reset(bool first) volatile
    {
        index = -1;
        if (first)
            handles = ~u64(0);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
        values[4] = 0;
        values[5] = 0;
        count = 0;
        data = 0;
        mode = 0;
        context = 0;
        handles = ~u64(0);
        scale = 0x3f800000;
        next = 0;
        enabled = 0;
        status = 0;
        owner = 0;
        state = 0;
        flags = 0;
        ready = 0;
        valid = 0;
        active = 1;
        target = -1;
    }
};
#pragma pack(pop)

struct Pool { int count, reserved; Slot slots[64]; };
static_assert(sizeof(Slot) == 0xb0, "Slot stride");

template<size_t... I>
static FORCEINLINE void ResetBatch(Slot* slots, std::index_sequence<I...>)
{
    int reset[] = { (slots[I].Reset(I == 0), 0)... };
    (void)reset;
}
}

extern "C" Pool g_weaponPool_16570D750;

// @decomp va=0x140a1a810 symbol=WeaponPool_Init_140A1A810 status=matched name=sub_140a1a810 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Pool* WeaponPool_Init_140A1A810()
{
    u64 left = 64;
    // The loop cursor is 0x1c bytes into the first slot of each batch.
    u64 slots = reinterpret_cast<u64>(g_weaponPool_16570D750.slots) + 0x1c;
    do
    {
        ResetBatch(reinterpret_cast<Slot*>(slots - 0x1c), std::make_index_sequence<8>{});
        _addcarry_u64(0, slots, 8 * sizeof(Slot), &slots);
        _subborrow_u64(0, left, 8, &left);
    } while (left);
    g_weaponPool_16570D750.count = 0;
    return &g_weaponPool_16570D750;
}
