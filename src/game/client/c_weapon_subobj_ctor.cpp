// @decomp va=0x1409ee090 symbol=CWeaponSubObj_Ctor_1409EE090 status=cleaned subsys=weapons_and_combat
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <cstddef>

namespace
{
struct NetField
{
    u8 pad00[0x28];
    s32 val28; // +0x28
    u8 val2c;  // +0x2c
    u8 pad2d[0x3c - 0x2d];
    u8 val3c;  // +0x3c
};

struct Obj
{
    const void* vtbl0;   // +0x00
    u8 pad08[0x08];
    const void* vtbl10;  // +0x10
    const void* vtbl18;  // +0x18
    const void* vtbl20;  // +0x20
    const void* vtbl28;  // +0x28
    u8 pad30[0x58 - 0x30];
    u32 flags;           // +0x58
    u8 pad5c[0x458 - 0x5c];
    NetField netField;   // +0x458 (sizeof == 0x40)
    u8 pad498[0x4dc - 0x498];
    u32 mode;            // +0x4dc
    u8 pad4e0[0xa00 - 0x4e0];
    u64 ptrA00;          // +0xa00
};
static_assert(offsetof(Obj, mode) == 0x4dc, "mode");
static_assert(offsetof(Obj, ptrA00) == 0xa00, "ptrA00");

extern "C" const void* const g_Vtbl0_1414B0390[];
extern "C" const void* const g_Vtbl10_1414AA1B0[];
extern "C" const void* const g_Vtbl18_1414AFF68[];
extern "C" const void* const g_Vtbl20_1414AFEE0[];
extern "C" const void* const g_Vtbl28_1414B2080[];

extern "C" void BaseCtor_1406161B0(Obj*);
extern "C" void NetworkStateChanged_1407F12F0(NetField*);
} // namespace

extern "C" DECOMP_NOINLINE Obj* CWeaponSubObj_Ctor_1409EE090(Obj* self)
{
    BaseCtor_1406161B0(self);
    self->flags |= 4;
    self->vtbl0 = g_Vtbl0_1414B0390;
    self->vtbl10 = g_Vtbl10_1414AA1B0;
    self->vtbl18 = g_Vtbl18_1414AFF68;
    self->vtbl20 = g_Vtbl20_1414AFEE0;
    self->vtbl28 = g_Vtbl28_1414B2080;
    self->mode = 0x80000;
    self->ptrA00 = reinterpret_cast<u64>(PointerOps::ThroughSimd<void>(nullptr));

    NetField* nf = &self->netField;
    if (nf->val2c != 5)
    {
        NetworkStateChanged_1407F12F0(nf);
        nf->val2c = 5;
    }
    s32 prev = nf->val28;
    if (prev != 3)
    {
        nf->val28 = 3;
        if (static_cast<s8>(prev) < 0)
            NetworkStateChanged_1407F12F0(nf);
    }
    nf->val3c = 3;
    NetworkStateChanged_1407F12F0(nf);
    return self;
}
