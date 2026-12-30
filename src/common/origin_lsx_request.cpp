#include "tier0/platform.h"

namespace
{
struct LSXRequest
{
    byte data[0x1e8];
    void* callback;
};
}

// @decomp va=0x1410e75f0 symbol=LSXRequest_HasCallback_1E8 status=cleaned name=LSXRequest::HasCallback subsys=origin_sdk
extern "C" DECOMP_NOINLINE bool LSXRequest_HasCallback_1E8(const LSXRequest* self)
{
    return self->callback != nullptr;
}
