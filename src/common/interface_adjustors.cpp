#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
// The secondary interface follows the primary vtable pointer.
FORCEINLINE void* InterfaceOwner(void* secondary)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(secondary), sizeof(void*), &base);
    return reinterpret_cast<void*>(base);
}
}

extern "C" void InterfaceNoOp_1401B3280(void* self);
extern "C" void AddSweptBox_140208990(void*, const Vector&, const Vector&, const Vector&,
                                     const Vector&, const Vector&, int, int, int, int, float);

extern "C" int CMaterialSystem_InitInternal_1403BBFD0(void* self);
extern "C" void CMaterialSystem_Shutdown_1403BCAE0(void* self);

// @decomp va=0x1403cc440 symbol=MaterialSystem_Init status=cleaned subsys=rendering
extern "C" int MaterialSystem_Init(void* appSystem)
{
    return CMaterialSystem_InitInternal_1403BBFD0(InterfaceOwner(appSystem));
}

// @decomp va=0x1403cc614 symbol=MaterialSystem_Shutdown status=cleaned subsys=rendering
extern "C" void MaterialSystem_Shutdown(void* appSystem)
{
    CMaterialSystem_Shutdown_1403BCAE0(InterfaceOwner(appSystem));
}

// @decomp va=0x1403cc2f0 symbol=MaterialSystem_EmptyMethod status=cleaned subsys=rendering
extern "C" void MaterialSystem_EmptyMethod(void* appSystem)
{
    InterfaceNoOp_1401B3280(InterfaceOwner(appSystem));
}

// @decomp va=0x140229260 symbol=DebugOverlay_AddSweptBox status=cleaned subsys=engine_core
extern "C" void DebugOverlay_AddSweptBox(void* overlay, const Vector& start, const Vector& end,
                                         const Vector& mins, const Vector& maxs, const Vector& angles,
                                         int red, int green, int blue, int alpha, float duration)
{
    AddSweptBox_140208990(InterfaceOwner(overlay), start, end, mins, maxs, angles,
                           red, green, blue, alpha, duration);
}
