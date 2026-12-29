// Server AI NPC activity modifier setter.
#include <intrin.h>
#include "tier0/platform.h"

namespace AIActivityModifiers
{
extern u16 symbols_142371A50[];
struct Modifiers
{
    u16 symbols[36];
    s64 count;
    s64 Find(const u16& symbol)
    {
        for (s64 i = 0; i < count; ++i)
            if (symbols[i] == symbol)
                return i;
        return -1;
    }
};
struct NPC { byte pad[0x5ad0]; Modifiers modifiers; };
}
using namespace AIActivityModifiers;

// @decomp va=0x140ebf160 symbol=AI_SetActivityModifier_140EBF160 status=cleaned name=AI_SetActivityModifier subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetActivityModifier_140EBF160(NPC* self, int id, bool enabled)
{
    auto& symbol = symbols_142371A50[id];
    auto& modifiers = self->modifiers;
    if (enabled)
    {
        _ReadWriteBarrier();
        if (modifiers.Find(symbol) < 0)
        {
            s64 index = modifiers.count++;
            modifiers.symbols[index] = symbol;
        }
    }
    else
    {
        auto index = modifiers.Find(symbol);
        if (index != -1 && modifiers.count > 0)
        {
            if (index != modifiers.count - 1)
                modifiers.symbols[index] = modifiers.symbols[modifiers.count - 1];
            --modifiers.count;
        }
    }
}
