// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace RopeVisibility
{
struct Slot { byte* entity; u32 serial; byte reserved[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Vector { float x, y, z; };
extern byte* medium_14241CDC8;
extern byte* far_14241D4D8;
extern void CalcAbsPosition_140D00790(byte*);
extern void UpdateVisibility_140D649B0(byte*);
extern const Vector& GetPosition_140B38600(byte*);
extern void SetAbsOrigin_140D01340(byte*, const Vector&);

static FORCEINLINE const Vector& Origin(byte* entity)
{
    if (byte(*reinterpret_cast<unsigned*>(entity + 0x230) >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    return *reinterpret_cast<Vector*>(entity + 0x450);
}

static FORCEINLINE int& Range(byte* entity)
{
    return *reinterpret_cast<int*>(entity + 0xe8);
}

static FORCEINLINE float Square(float v) { return v * v; }
}
using namespace RopeVisibility;

// @decomp va=0x140e04580 symbol=UpdateRopeVisibility_140E04580 status=cleaned name=UpdateRopeVisibility subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateRopeVisibility_140E04580(byte* rope)
{
    byte* start = reinterpret_cast<Handle*>(rope + 0xc90)->Get();
    byte* end = reinterpret_cast<Handle*>(rope + 0xc94)->Get();
    if (start && end)
    {
        const Vector& b = Origin(end);
        const Vector& a = Origin(start);
        float distance = Square(b.x - a.x) + Square(b.y - a.y) + Square(b.z - a.z);
        int range;
        if (distance < Square(*reinterpret_cast<float*>(medium_14241CDC8 + 0x68) - 1000.f))
            range = 2;
        else if (distance < Square(*reinterpret_cast<float*>(far_14241D4D8 + 0x68) - 1000.f))
            range = 3;
        else
            range = 4;
        if (range != Range(rope))
        {
            Range(rope) = range;
            UpdateVisibility_140D649B0(rope);
        }
        if (range > Range(start))
        {
            Range(start) = range;
            UpdateVisibility_140D649B0(start);
        }
        if (range > Range(end))
        {
            Range(end) = range;
            UpdateVisibility_140D649B0(end);
        }

        if (start != rope && end != rope)
        {
            const Vector& __restrict to = GetPosition_140B38600(end);
            const Vector& __restrict from = GetPosition_140B38600(start);
            Vector center;
            float x = (from.x + to.x);
            float z = (from.z + to.z);
            center.x = x * 0.5f;
            float y = (from.y + to.y);
            center.y = y * 0.5f;
            center.z = z * 0.5f;
            SetAbsOrigin_140D01340(rope, center);
        }
    }
}
