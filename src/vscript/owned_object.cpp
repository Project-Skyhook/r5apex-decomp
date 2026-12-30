#include "tier0/platform.h"

namespace
{
struct OwnedObject
{
    bool owned;
    void* object;
};
}

extern "C" void DestroyObject_14115FEE8(void* object);
extern "C" void DestroyWrappedObject_141158F84(void* object);

// @decomp va=0x1410a7ec0 symbol=ReleaseOwnedObject_1410A7EC0 status=cleaned name=ReleaseOwnedObject subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ReleaseOwnedObject_1410A7EC0(OwnedObject* owner)
{
    if (owner->owned)
        DestroyObject_14115FEE8(owner->object);
}

// @decomp va=0x1410a7ed0 symbol=ReleaseWrappedObject_1410A7ED0 status=cleaned name=ReleaseWrappedObject subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ReleaseWrappedObject_1410A7ED0(OwnedObject* owner)
{
    if (owner->owned)
        DestroyWrappedObject_141158F84(owner->object);
}
