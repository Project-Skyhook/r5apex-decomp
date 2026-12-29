// @decomp-flags /fp:precise
// Server weapon networked float field setter helpers.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

template<size_t Offset>
static FORCEINLINE int SetNetworkFloat(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;

    const Value& arg = vm->args[1];
    float value = arg.type == 0x05000004 ? arg.number : float(arg.integer);
    auto* entity = static_cast<u8*>(receiver);
    float& field = *reinterpret_cast<float*>(entity + Offset);
    if (field != value)
    {
        int index = *reinterpret_cast<u16*>(entity + 0x58);
        if (short(index) != -1)
            _InterlockedOr16(g_entityList_14D4EC368->flags + short(index) + 32, 0x200);
        field = value;
    }

    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

// @decomp va=0x140fe27b0 symbol=WeaponField_SetFloat_140fe27b0 status=cleaned name=WeaponField_SetFloat_140fe27b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponField_SetFloat_140fe27b0(VM* vm)
{
    return SetNetworkFloat<0x1204>(vm);
}

// @decomp va=0x1410244e0 symbol=WeaponField_SetFloat_1410244e0 status=cleaned name=WeaponField_SetFloat_1410244e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponField_SetFloat_1410244e0(VM* vm)
{
    return SetNetworkFloat<0x11f8>(vm);
}

// @decomp va=0x1410370a0 symbol=WeaponField_SetFloat_1410370a0 status=cleaned name=WeaponField_SetFloat_1410370a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponField_SetFloat_1410370a0(VM* vm)
{
    return SetNetworkFloat<0xb60>(vm);
}

// @decomp va=0x141037200 symbol=WeaponField_SetFloat_141037200 status=cleaned name=WeaponField_SetFloat_141037200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponField_SetFloat_141037200(VM* vm)
{
    return SetNetworkFloat<0xb5c>(vm);
}

// @decomp va=0x141037360 symbol=WeaponField_SetFloat_141037360 status=cleaned name=WeaponField_SetFloat_141037360 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponField_SetFloat_141037360(VM* vm)
{
    return SetNetworkFloat<0xb58>(vm);
}

// @decomp va=0x1410374c0 symbol=WeaponField_SetFloat_1410374c0 status=cleaned name=WeaponField_SetFloat_1410374c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponField_SetFloat_1410374c0(VM* vm)
{
    return SetNetworkFloat<0xb54>(vm);
}

// @decomp va=0x141037fc0 symbol=WeaponField_SetFloat_141037fc0 status=cleaned name=WeaponField_SetFloat_141037fc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponField_SetFloat_141037fc0(VM* vm)
{
    return SetNetworkFloat<0xb3c>(vm);
}
