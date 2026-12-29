// @decomp-flags /volatile:iso
// Source Engine: Initializes a weapon state block with default sentinel pairs.
#include "tier0/platform.h"
#include <cfloat>
extern "C" const u8 g_weaponTable_1414B0DD8[];
#pragma pack(push, 4)
namespace
{
struct WeaponState
{
    const u8* table;
    int count;
    u64 handles[4], dataA[4], dataB[4], reserved[4], dataC[4];
    float timesA[8], timesB[8];
    u64 refs[4];
    int active;
    int unused;
    u64 slots[4];
    u8 padding[0x20];
    float weights[8];
    u8 gap[0x24];
    struct Record { u64 value; u8 pad[0x20]; } records[3];
};
}
#pragma pack(pop)

// The constructor writes the default handles before resetting each pair.
template<int i>
static FORCEINLINE void ResetPair(volatile WeaponState& s)
{
    s.handles[i] = ~u64(0);
    s.dataA[i] = 0;
    s.dataB[i] = 0;
    s.dataC[i] = 0;
    s.timesA[2 * i] = -FLT_MAX;
    s.timesB[2 * i] = -FLT_MAX;
    s.weights[2 * i] = -1.0f;
    s.refs[i] = ~u64(0);
    s.timesA[2 * i + 1] = -FLT_MAX;
    s.timesB[2 * i + 1] = -FLT_MAX;
    s.weights[2 * i + 1] = -1.0f;
}

// @decomp va=0x1409f4c40 symbol=WeaponState_Init status=cleaned name=WeaponState_Init subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE WeaponState* WeaponState_Init(WeaponState* state)
{
    volatile WeaponState& s = *state;
    s.table = g_weaponTable_1414B0DD8;
    s.handles[0] = ~u64(0);
    s.handles[1] = ~u64(0);
    s.handles[2] = ~u64(0);
    s.handles[3] = ~u64(0);
    s.refs[0] = ~u64(0);
    s.refs[1] = ~u64(0);
    s.refs[2] = ~u64(0);
    s.refs[3] = ~u64(0);
    s.slots[0] = ~u64(0);
    s.slots[1] = ~u64(0);
    s.slots[2] = ~u64(0);
    s.slots[3] = ~u64(0);
    s.records[0].value = 0;
    s.records[1].value = 0;
    s.records[2].value = 0;
    s.count = 0;
    s.dataA[0] = 0;
    s.dataB[0] = 0;
    s.dataC[0] = 0;
    s.handles[0] = ~u64(0);
    s.timesA[0] = -FLT_MAX;
    s.timesB[0] = -FLT_MAX;
    s.weights[0] = -1.0f;
    s.refs[0] = ~u64(0);
    s.timesA[1] = -FLT_MAX;
    s.timesB[1] = -FLT_MAX;
    s.weights[1] = -1.0f;
    ResetPair<1>(s);
    ResetPair<2>(s);
    ResetPair<3>(s);
    s.active = 0;
    return state;
}
