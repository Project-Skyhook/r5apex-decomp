// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <immintrin.h>

namespace UpdateFollowers
{
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];

struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    FORCEINLINE byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[value & 65535];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Follower { int bone; Handle handle; };
struct __declspec(align(16)) Matrix { __m128 m[3]; };
struct Globals { byte pad[16]; float time; };

extern Globals* globals_14D4EC368;
extern void CalcAbsPosition_140D00790(byte*);
extern bool CheckMove_140BD1630(byte*, Matrix, const Matrix&);
extern void Invalidate_140B5DFD0(byte*, int);
extern void Reset_140CCCCA0(byte*);
extern void Update_140B4E700(byte*);
extern void Schedule_140B5CEC0(byte*, float, const char*);

template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}
}
using namespace UpdateFollowers;

// @decomp va=0x140df98b0 symbol=UpdatePropFollowers_140DF98B0 status=cleaned name=shared_vfunc_df98b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePropFollowers_140DF98B0(byte* self)
{
    using Init = void (*)(byte*);
    using Animate = void (*)(byte*, byte*);
    using BoneTransform = void (*)(byte*, int, Matrix&);
    float cycle = Field<float>(self, 0xfe4);
    if (!Field<void*>(self, 0xdd0))
        (*reinterpret_cast<Init**>(self))[277](self);
    (*reinterpret_cast<Animate**>(self))[287](self, self);
    int& count = Field<int>(self, 0x12f8);
    if (self[0xeb8])
    {
        Follower*& followers = Field<Follower*>(self, 0x1300);
        for (int i = 0; i < count; ++i)
        {
            if (!followers[i].handle.Get())
                continue;
            Matrix next;
            (*reinterpret_cast<BoneTransform**>(self))[285](self, followers[i].bone, next);
            byte* child = followers[i].handle.Get();
            if (byte(Field<u32>(child, 0x230) >> 11) & 1)
                CalcAbsPosition_140D00790(child);

            if (CheckMove_140BD1630(child, *reinterpret_cast<Matrix*>(child + 0x400), next))
            {
                if (Field<float>(self, 0xfe4) != cycle)
                {
                    Field<float>(self, 0xfe4) = cycle;
                    Invalidate_140B5DFD0(self, 8);
                    Reset_140CCCCA0(self);
                }
                Update_140B4E700(self);
                break;
            }
        }
    }
    if (count)
    {
        Globals* globals = globals_14D4EC368;
        Field<int>(self, 0x1320) = 2;
        Schedule_140B5CEC0(self, globals->time, nullptr);
    }
}
