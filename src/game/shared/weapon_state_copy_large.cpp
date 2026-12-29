// Source Engine: Copies a packed weapon state structure field-by-field.
#include "tier0/platform.h"

struct PackedWeaponState
{
    u32 values[7];
    u32 index : 14;
    u32 mode : 2;
    u32 sequence : 13;
    u32 flagA : 1;
    u32 flagB : 1;
    u32 flagC : 1;
    u32 flagD : 1;
    u32 target : 14;
    u32 slot : 11;
    byte state;
    u32 tail[3];
};

// @decomp va=0x140a5e030 symbol=CopyWeaponState_140A5E030 status=cleaned name=CopyWeaponState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE PackedWeaponState* CopyWeaponState_140A5E030(PackedWeaponState* dst, const PackedWeaponState* src)
{
    dst->values[0] = src->values[0];
    dst->values[1] = src->values[1];
    dst->values[2] = src->values[2];
    dst->values[3] = src->values[3];
    dst->values[4] = src->values[4];
    dst->values[5] = src->values[5];
    dst->values[6] = src->values[6];
    dst->index = src->index;
    dst->mode = src->mode;
    dst->sequence = src->sequence;
    dst->flagA = src->flagA;
    dst->flagB = src->flagB;
    dst->flagC = src->flagC;
    dst->flagD = src->flagD;
    dst->target = src->target;
    dst->slot = src->slot;
    dst->state = src->state;
    dst->tail[0] = src->tail[0];
    dst->tail[1] = src->tail[1];
    dst->tail[2] = src->tail[2];
    return dst;
}
