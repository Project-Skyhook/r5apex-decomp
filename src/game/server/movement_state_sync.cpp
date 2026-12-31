// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace MovementState
{
struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* globals_14D4EC368;
template<class T>
static FORCEINLINE T& Field(byte* entity, size_t offset)
{
    return *reinterpret_cast<T*>(entity + offset);
}

static FORCEINLINE void Changed(byte* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(globals_14D4EC368->flags + short(index) + 32, 0x200);
}

static FORCEINLINE void SetCell(byte* entity, size_t offset, float position, int width, float bias)
{
    int cell = position < 0.0f ? int(position + bias) / width :
        int(position) / width + 65536 / width;
    _ReadWriteBarrier();
    Changed(entity);
    Field<int>(entity, offset) = cell;
    _ReadWriteBarrier();
}

static FORCEINLINE void CopyVector(byte* entity, size_t dest, size_t src)
{
    Field<float>(entity, dest) = Field<float>(entity, src);
    Field<float>(entity, dest + 4) = Field<float>(entity, src + 4);
    Field<float>(entity, dest + 8) = Field<float>(entity, src + 8);
}
}
using namespace MovementState;

// @decomp va=0x140c1f380 size=879 symbol=SyncMovementState_140C1F380 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SyncMovementState_140C1F380(byte* __restrict entity)
{
    if (!entity[0x15e0] || entity[0x14d8] || entity[0x15cc] || Field<u32>(entity, 0x14dc) - 1 > 4)
    {
        Changed(entity);
        Changed(entity);
        const float bias = _mm_cvtss_f32(_mm_set_ss(65536.0f));
        float x = Field<float>(entity, 0x554);
        Field<volatile float>(entity, 0x15f0) = x;
        Field<u32>(entity, 0x15f4) = Field<volatile u32>(entity, 0x558);
        Field<volatile u32>(entity, 0x15f8) = Field<volatile u32>(entity, 0x55c);
        int width = int(float(Field<volatile int>(entity, 0x540)));
        SetCell(entity, 0x15e4, x, width, bias);
        SetCell(entity, 0x15e8, Field<float>(entity, 0x15f4), width, bias);
        SetCell(entity, 0x15ec, Field<float>(entity, 0x15f8), width, bias);
        Changed(entity);
        Changed(entity);
        Changed(entity);
        CopyVector(entity, 0x15fc, 0x468);
    }
    if (!entity[0x15e0] || entity[0x14d8] || entity[0x15cc] || Field<u32>(entity, 0x158c) - 1 > 3)
    {
        Changed(entity);
        Changed(entity);
        Changed(entity);
        CopyVector(entity, 0x1608, 0x560);
        Changed(entity);
        CopyVector(entity, 0x1614, 0x3e8);
    }
}
