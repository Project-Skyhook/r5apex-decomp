#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct FloatPairVtbl
{
    u8 pad00[0x48];
    void (__fastcall* Compute)(void* self, void* a, void* b); // +0x48
};

struct FloatPairObj
{
    f32 x;               // +0x00
    f32 y;               // +0x04
    u8 pad08[0x18];
    f32 out0;            // +0x20
    f32 out1;            // +0x24
    u8 pad28[0x10];
    FloatPairVtbl* vtbl; // +0x38
    u8 pad40[0x10];
    void* argA;          // +0x50
    u64* argB;           // +0x58
    void* p0;            // +0x60
    void* p1;            // +0x68
};
extern "C" f32 Evaluate_1402167B0(FloatPairObj* self, void* p0, void* p1);                 // 0x1402167b0
}

// @decomp va=0x140217500 symbol=FloatPairObj_Eval status=cleaned name=sub_140217500 subsys=engine_core
extern "C" DECOMP_NOINLINE void FloatPairObj_Eval(FloatPairObj* self)
{
    void* p1 = self->p1;
    void* p0 = self->p0;
    f32 y = self->y;
    f32 r0 = Evaluate_1402167B0(self, p0, p1);
    self->out0 = r0;
    static_cast<volatile FloatPairObj*>(self)->x = y;
    f32 r1 = Evaluate_1402167B0(self, p0, p1);
    self->out1 = r1;
    _ReadBarrier();
    if (self->vtbl && self->vtbl->Compute)
        self->vtbl->Compute(self, self->argA, self->argB);
    else
        memcpy(self->argB, &self->out0, sizeof(u64));
}
