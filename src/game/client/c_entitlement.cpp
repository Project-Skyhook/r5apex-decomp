#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Engine
{
    struct Methods
    {
        void* reserved[0xe8 / 8];
        int (*GetEntitlementCount)(Engine*);
        bool (*HasEntitlement)(Engine*, int);
    }* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140772b00 size=83 status=cleaned symbol=HasEntitlement_140772B00 name=HasEntitlement subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasEntitlement_140772B00(s32 idx)
{
    auto* engine = g_Engine_14D415040;
    s64 maxCountInput = static_cast<u32>(engine->methods->GetEntitlementCount(engine));
    unsigned __int64 maxCountBits;
    _addcarry_u64(0, static_cast<unsigned __int64>(maxCountInput), 0, &maxCountBits);
    s64 maxCount = static_cast<s64>(maxCountBits);
    if (idx >= 0 && static_cast<s64>(idx) < maxCount)
    {
        engine = g_Engine_14D415040;
        return engine->methods->HasEntitlement(engine, idx);
    }
    Warning_1408DDB70("Only 0-%d entitlements currently supported by code.", static_cast<s32>(maxCount));
    return false;
}
