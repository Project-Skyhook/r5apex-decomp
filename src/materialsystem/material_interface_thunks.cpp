// Material system interface adjustment thunks (connect, disconnect, query)
#include "tier0/platform.h"
#include <intrin.h>

extern "C" void* Material_Query_1403BBE50(void* self, const char* name);

// @decomp va=0x1403cc238 symbol=Material_Query_AdjustThis status=cleaned name=CMaterialSystem::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE void* Material_Query_AdjustThis(u8* self, const char* name)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 8, &base);
    return Material_Query_1403BBE50(reinterpret_cast<void*>(base), name);
}

extern "C" void Material_Disconnect_1403BBCD0(void* self);

// @decomp va=0x1403cc47c symbol=Material_Disconnect_AdjustThis status=cleaned name=CMaterialSystem::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE void Material_Disconnect_AdjustThis(u8* self)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 8, &base);
    return Material_Disconnect_1403BBCD0(reinterpret_cast<void*>(base));
}

extern "C" bool Material_Connect_1403BB880(void* self, void* factory);

// @decomp va=0x1403cc488 symbol=Material_Connect_AdjustThis status=cleaned name=CMaterialSystem::vfunc_1 subsys=rendering
extern "C" DECOMP_NOINLINE bool Material_Connect_AdjustThis(u8* self, void* factory)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 8, &base);
    return Material_Connect_1403BB880(reinterpret_cast<void*>(base), factory);
}

extern "C" s32 Material_EmptyResult_1401E3990(void* self);

// @decomp va=0x1403cc608 symbol=Material_EmptyResult_AdjustThis status=cleaned name=Material_EmptyResult_AdjustThis subsys=rendering
extern "C" DECOMP_NOINLINE s32 Material_EmptyResult_AdjustThis(u8* self)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 8, &base);
    return Material_EmptyResult_1401E3990(reinterpret_cast<void*>(base));
}
