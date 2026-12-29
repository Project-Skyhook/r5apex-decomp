// Client entities: script offset type classification, child scalar, and readiness queries.
#include "tier0/platform.h"

// @decomp va=0x1408717a0 symbol=ClientGetOffsetType status=cleaned subsys=client_entities
extern "C" const char* ClientGetOffsetType(const u8* self)
{
    if (self[0x3213])
        {
        if (self[0x3214]) return "scriptOffsetClientOnly";
        return "scriptOffset";
    }
    return "convar";
}

// @decomp va=0x14071bd30 symbol=ClientGetChildScalar status=cleaned subsys=client_entities
extern "C" float ClientGetChildScalar(void* self)
{
    using GetChild = float* (*)(void*);
    float* child = (*static_cast<GetChild**>(self))[0x548 / sizeof(GetChild)](self);
    return child ? child[0x1684 / sizeof(float)] : 0.0f;
}

// @decomp va=0x1406cc310 symbol=ClientIsReady_6CC310 status=cleaned subsys=client_entities
extern "C" bool ClientIsReady_6CC310(const u8* self, const int* other)
{
    if (*reinterpret_cast<const int*>(self + 0x24) > 0 || self[0x10]) return true;
    return !other[10];
}


