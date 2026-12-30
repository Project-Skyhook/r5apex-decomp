// @decomp-flags /d2Loop1
#include "tier0/platform.h"
#include <intrin.h>
namespace
{
struct ModifierList
{
    byte pad[0x5ad0];
    u16 entries[36];
    s64 count;
    s64 Find(const u16& key) const
    {
        for (s64 i = 0; i < count; ++i)
            if (entries[i] == key)
                return i;
        return -1;
    }
};
extern "C" const u16 g_Modifiers_142371A50[];
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140ebf220 symbol=HasModifier_140EBF220 status=cleaned name=HasModifier subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool HasModifier_140EBF220(const ModifierList* self, int id)
{
    self = reinterpret_cast<const ModifierList*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    if (unsigned(id) <= 34u)
        return self->Find(g_Modifiers_142371A50[id]) >= 0;
    Warning_1408DDB70("modifier with value %d does not index %d", id, 35);
    return false;
}
