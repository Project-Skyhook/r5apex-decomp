// VGUI empty ConVar and Win32 surface interface adjustment thunks
#include "tier0/platform.h"
#include <intrin.h>

extern "C" bool EmptyConVar_IsFlagSet_1401F9930(void* self, u32 flag);

// @decomp va=0x140482cb4 symbol=EmptyConVar_IsFlagSet_AdjustThis status=cleaned name=CEmptyConVar::vfunc_6 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool EmptyConVar_IsFlagSet_AdjustThis(u8* self, u32 flag)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 0x40, &base);
    return EmptyConVar_IsFlagSet_1401F9930(reinterpret_cast<void*>(base), flag);
}

extern "C" const char* EmptyConVar_GetName_1401FF240(void* self);

// @decomp va=0x140482cc0 symbol=EmptyConVar_GetName_AdjustThis status=cleaned name=CEmptyConVar::vfunc_4 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* EmptyConVar_GetName_AdjustThis(u8* self)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 0x40, &base);
    return EmptyConVar_GetName_1401FF240(reinterpret_cast<void*>(base));
}

extern "C" bool Win32Surface_False_1401F9930(void* self);

// @decomp va=0x140530d30 symbol=Win32Surface_False_AdjustThis status=cleaned name=CWin32Surface::vfunc_16 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Win32Surface_False_AdjustThis(u8* self)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 8, &base);
    return Win32Surface_False_1401F9930(reinterpret_cast<void*>(base));
}
