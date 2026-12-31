#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
#pragma pack(push, 4)
struct Point
{
    float x;
    u32 yBits;
    u32 zBits;
};
struct WordPoint { u32 x, y, z; };
struct BoxData
{
    s32 id;
    byte pad[4];
    float value;
    Point first;
    Point saved;
    u64 firstClear[3];
    WordPoint second;
    u64 secondClear[3];
};
#pragma pack(pop)
static_assert(offsetof(BoxData, firstClear) == 0x24, "First reset range offset");
static_assert(offsetof(BoxData, second) == 0x3c, "Second point offset");
static_assert(offsetof(BoxData, secondClear) == 0x48, "Second reset range offset");
}

// @decomp va=0x14090d850 symbol=InitBoxData_14090D850 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void InitBoxData_14090D850(BoxData* out, int id, float value, const Point* first, const WordPoint* second)
{
    out->id = id;
    BoxData* saved = PointerOps::ThroughSimd(out);
    out->value = value;
    const float x = first->x;
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    _mm_store_ss(&out->first.x, _mm_set_ss(x));
    out->first.yBits = first->yBits;
    out->first.zBits = first->zBits;
    _mm_store_ss(&out->saved.x, _mm_set_ss(x));
    _ReadBarrier();
    out->saved.yBits = out->first.yBits;
    out->saved.zBits = out->first.zBits;
    out->firstClear[0] = zero;
    out->firstClear[1] = zero;
    out->firstClear[2] = zero;
    saved->second.x = second->x;
    saved->second.y = second->y;
    saved->second.z = second->z;
    saved->secondClear[0] = zero;
    saved->secondClear[1] = zero;
    saved->secondClear[2] = zero;
}
