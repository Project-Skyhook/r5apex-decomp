// CInputWin32 per-context key-state byte accessors
#include <intrin.h>
#include "tier0/platform.h"

struct InputContextTable
{
    u8 reserved[0x940];
    int active;
    u8* entries;
};

template<int Offset>
static FORCEINLINE u8 ReadInputState(InputContextTable* self, int key)
{
    int context = self->active;
    if (context == -1)
        return reinterpret_cast<u8*>(self)[Offset + key];
    // Context entries use the same layout as the default state, biased by 0x368.
    u64 state;
    _addcarry_u64(0, u64(context) * 0x5e0, reinterpret_cast<u64>(self->entries), &state);
    return *reinterpret_cast<u8*>(state + u64(key) + Offset - 0x368);
}

// @decomp va=0x14051da70 symbol=CInputWin32_ReadState304 status=cleaned name=CInputWin32::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CInputWin32_ReadState304(InputContextTable* self, int key)
{
    return ReadInputState<0x304>(self, key);
}

// @decomp va=0x14051dab0 symbol=CInputWin32_ReadState30B status=cleaned name=CInputWin32::vfunc_12 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CInputWin32_ReadState30B(InputContextTable* self, int key)
{
    return ReadInputState<0x30b>(self, key);
}

// @decomp va=0x14051daf0 symbol=CInputWin32_ReadState312 status=cleaned name=CInputWin32::vfunc_13 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CInputWin32_ReadState312(InputContextTable* self, int key)
{
    return ReadInputState<0x312>(self, key);
}

// @decomp va=0x14051db30 symbol=CInputWin32_ReadState319 status=cleaned name=CInputWin32::vfunc_16 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CInputWin32_ReadState319(InputContextTable* self, int key)
{
    return ReadInputState<0x319>(self, key);
}

// @decomp va=0x14051db70 symbol=CInputWin32_ReadState38C status=cleaned name=CInputWin32::vfunc_17 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CInputWin32_ReadState38C(InputContextTable* self, int key)
{
    return ReadInputState<0x38c>(self, key);
}

// @decomp va=0x14051dbb0 symbol=CInputWin32_ReadState5F8 status=cleaned name=CInputWin32::vfunc_18 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CInputWin32_ReadState5F8(InputContextTable* self, int key)
{
    return ReadInputState<0x5f8>(self, key);
}

// @decomp va=0x14051dbf0 symbol=CInputWin32_ReadState4C2 status=cleaned name=CInputWin32::vfunc_19 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CInputWin32_ReadState4C2(InputContextTable* self, int key)
{
    return ReadInputState<0x4c2>(self, key);
}

// @decomp va=0x14051dc30 symbol=CInputWin32_ReadState72E status=cleaned name=CInputWin32::vfunc_20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CInputWin32_ReadState72E(InputContextTable* self, int key)
{
    return ReadInputState<0x72e>(self, key);
}
