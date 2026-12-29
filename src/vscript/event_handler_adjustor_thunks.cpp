#include "tier0/platform.h"
#include <intrin.h>

// Secondary interfaces forward the deleting destructor to the owning object.
template<class T>
static FORCEINLINE T* AdjustThis(void* self, u64 offset)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), offset, &base);
    return reinterpret_cast<T*>(base);
}

extern "C" void* Origin_EventHandler_vfunc0_bca50(void* self, u32 flags); // 0x1410bca50

// @decomp va=0x1410bc328 symbol=EventHandler_AdjustDtor_1410bc328 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc328(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bca50(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcab0(void* self, u32 flags); // 0x1410bcab0

// @decomp va=0x1410bc334 symbol=EventHandler_AdjustDtor_1410bc334 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc334(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcab0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcb10(void* self, u32 flags); // 0x1410bcb10

// @decomp va=0x1410bc340 symbol=EventHandler_AdjustDtor_1410bc340 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc340(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcb10(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcb70(void* self, u32 flags); // 0x1410bcb70

// @decomp va=0x1410bc34c symbol=EventHandler_AdjustDtor_1410bc34c status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc34c(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcb70(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcbd0(void* self, u32 flags); // 0x1410bcbd0

// @decomp va=0x1410bc358 symbol=EventHandler_AdjustDtor_1410bc358 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc358(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcbd0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcc30(void* self, u32 flags); // 0x1410bcc30

// @decomp va=0x1410bc364 symbol=EventHandler_AdjustDtor_1410bc364 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc364(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcc30(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcc90(void* self, u32 flags); // 0x1410bcc90

// @decomp va=0x1410bc370 symbol=EventHandler_AdjustDtor_1410bc370 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc370(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcc90(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bccf0(void* self, u32 flags); // 0x1410bccf0

// @decomp va=0x1410bc37c symbol=EventHandler_AdjustDtor_1410bc37c status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc37c(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bccf0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcd50(void* self, u32 flags); // 0x1410bcd50

// @decomp va=0x1410bc388 symbol=EventHandler_AdjustDtor_1410bc388 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc388(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcd50(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcdb0(void* self, u32 flags); // 0x1410bcdb0

// @decomp va=0x1410bc394 symbol=EventHandler_AdjustDtor_1410bc394 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc394(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcdb0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bce10(void* self, u32 flags); // 0x1410bce10

// @decomp va=0x1410bc3a0 symbol=EventHandler_AdjustDtor_1410bc3a0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc3a0(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bce10(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bce70(void* self, u32 flags); // 0x1410bce70

// @decomp va=0x1410bc3ac symbol=EventHandler_AdjustDtor_1410bc3ac status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc3ac(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bce70(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bced0(void* self, u32 flags); // 0x1410bced0

// @decomp va=0x1410bc3b8 symbol=EventHandler_AdjustDtor_1410bc3b8 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc3b8(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bced0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcf30(void* self, u32 flags); // 0x1410bcf30

// @decomp va=0x1410bc3c4 symbol=EventHandler_AdjustDtor_1410bc3c4 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc3c4(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcf30(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcf90(void* self, u32 flags); // 0x1410bcf90

// @decomp va=0x1410bc3d0 symbol=EventHandler_AdjustDtor_1410bc3d0 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc3d0(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcf90(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bcff0(void* self, u32 flags); // 0x1410bcff0

// @decomp va=0x1410bc3dc symbol=EventHandler_AdjustDtor_1410bc3dc status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc3dc(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bcff0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd050(void* self, u32 flags); // 0x1410bd050

// @decomp va=0x1410bc3e8 symbol=EventHandler_AdjustDtor_1410bc3e8 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc3e8(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd050(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd0b0(void* self, u32 flags); // 0x1410bd0b0

// @decomp va=0x1410bc3f4 symbol=EventHandler_AdjustDtor_1410bc3f4 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc3f4(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd0b0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd110(void* self, u32 flags); // 0x1410bd110

// @decomp va=0x1410bc400 symbol=EventHandler_AdjustDtor_1410bc400 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc400(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd110(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd170(void* self, u32 flags); // 0x1410bd170

// @decomp va=0x1410bc40c symbol=EventHandler_AdjustDtor_1410bc40c status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc40c(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd170(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd1d0(void* self, u32 flags); // 0x1410bd1d0

// @decomp va=0x1410bc418 symbol=EventHandler_AdjustDtor_1410bc418 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc418(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd1d0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd230(void* self, u32 flags); // 0x1410bd230

// @decomp va=0x1410bc424 symbol=EventHandler_AdjustDtor_1410bc424 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc424(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd230(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd290(void* self, u32 flags); // 0x1410bd290

// @decomp va=0x1410bc430 symbol=EventHandler_AdjustDtor_1410bc430 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc430(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd290(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd2f0(void* self, u32 flags); // 0x1410bd2f0

// @decomp va=0x1410bc43c symbol=EventHandler_AdjustDtor_1410bc43c status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc43c(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd2f0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd350(void* self, u32 flags); // 0x1410bd350

// @decomp va=0x1410bc448 symbol=EventHandler_AdjustDtor_1410bc448 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc448(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd350(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd3b0(void* self, u32 flags); // 0x1410bd3b0

// @decomp va=0x1410bc454 symbol=EventHandler_AdjustDtor_1410bc454 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc454(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd3b0(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd410(void* self, u32 flags); // 0x1410bd410

// @decomp va=0x1410bc460 symbol=EventHandler_AdjustDtor_1410bc460 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc460(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd410(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd470(void* self, u32 flags); // 0x1410bd470

// @decomp va=0x1410bc46c symbol=EventHandler_AdjustDtor_1410bc46c status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc46c(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd470(AdjustThis<void>(self, 0x38), flags);
}

extern "C" void* Origin_EventHandler_vfunc0_bd4d0(void* self, u32 flags); // 0x1410bd4d0

// @decomp va=0x1410bc478 symbol=EventHandler_AdjustDtor_1410bc478 status=cleaned name=EventHandler::vfunc_0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* EventHandler_AdjustDtor_1410bc478(void* self, u32 flags)
{
    return Origin_EventHandler_vfunc0_bd4d0(AdjustThis<void>(self, 0x38), flags);
}
