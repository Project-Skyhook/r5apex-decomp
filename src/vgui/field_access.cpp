// VGUI panel field indexing, bit-flag, and conversion helpers
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140480fe0 symbol=FieldOp_480FE0 status=cleaned name=VGui::IndexU64Ptr subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64* FieldOp_480FE0(u64** p, int index)
{
    return *p + index;
}

// @decomp va=0x1404980c0 symbol=shared_vfunc_4980c0_4980C0 status=cleaned name=VGui::GetFlagBit9_0x320 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 shared_vfunc_4980c0_4980C0(u16* p)
{
    return (p[0x190] >> 9) & 1;
}

// @decomp va=0x1404c4c40 symbol=FieldOp_4C4C40 status=cleaned name=VGui::ReadFloatAsInt_0x204 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FieldOp_4C4C40(float* p)
{
    return int(p[0x204/4]);
}

// @decomp va=0x1404d4090 symbol=FieldOp_4D4090 status=cleaned name=VGui::SetFlagBit3_0x108 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FieldOp_4D4090(u8* p, u8 value)
{
    p[0x108] &= ~8;
    p[0x108] |= value << 3;
}

// @decomp va=0x1405093c0 symbol=CVGuiTree_vfunc_277_5093C0 status=cleaned name=CVGuiTree::vfunc_277 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGuiTree_vfunc_277_5093C0(u8* p, u8 value)
{
    p[0x27c] &= ~2;
    p[0x27c] |= value << 1;
}
