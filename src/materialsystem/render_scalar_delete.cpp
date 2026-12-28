// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_1403CABD0(void* self);
extern "C" void DestroyObject_1403B9D70(void* self);
extern "C" void DestroyObject_1403BB460(void* self);
extern "C" void DestroyObject_1404024E0(void* self);

// @decomp va=0x1403cac90 symbol=CConCommandMemberAccessor_ScalarDelete_1403CAC90 status=cleaned name=CConCommandMemberAccessor::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void* CConCommandMemberAccessor_ScalarDelete_1403CAC90(void* self, unsigned flags)
{
    DestroyObject_1403CABD0(self);
    if (flags & 1)
        SizedDelete(self, 0xA0);
    return self;
}

// @decomp va=0x1403d2400 symbol=sub_1403d2400_ScalarDelete_1403D2400 status=cleaned name=sub_1403d2400 subsys=rendering
extern "C" DECOMP_NOINLINE void* sub_1403d2400_ScalarDelete_1403D2400(void* self, unsigned flags)
{
    DestroyObject_1403B9D70(self);
    if (flags & 1)
        SizedDelete(self, 0x100);
    return self;
}

// @decomp va=0x1403d2db0 symbol=sub_1403d2db0_ScalarDelete_1403D2DB0 status=cleaned name=sub_1403d2db0 subsys=rendering
extern "C" DECOMP_NOINLINE void* sub_1403d2db0_ScalarDelete_1403D2DB0(void* self, unsigned flags)
{
    DestroyObject_1403BB460(self);
    if (flags & 1)
        SizedDelete(self, 0x290);
    return self;
}

// @decomp va=0x140402f30 symbol=wstring_convert_ScalarDelete_140402F30 status=cleaned name=wstring_convert::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void* wstring_convert_ScalarDelete_140402F30(void* self, unsigned flags)
{
    DestroyObject_1404024E0(self);
    if (flags & 1)
        SizedDelete(self, 0x78);
    return self;
}
