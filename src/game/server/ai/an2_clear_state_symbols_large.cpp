// Server AI clear state symbols.
#include "tier0/platform.h"

namespace
{
struct SymbolList
{
    u16 symbols[36];
    ptrdiff_t count;

    ptrdiff_t Find(const u16& symbol) const
    {
        ptrdiff_t size = count;
        for (ptrdiff_t i = 0; i < size; ++i)
            if (symbols[i] == symbol)
                return i;
        return -1;
    }

    void FastRemove(const u16& symbol)
    {
        ptrdiff_t i = Find(symbol);
        if (i != -1 && count > 0)
        {
            if (i != count - 1)
                symbols[i] = symbols[count - 1];
            --count;
        }
    }
};

struct NPC
{
    byte pad[0x5ad0];
    SymbolList list;
    byte state[0x5f3c - 0x5b20];
    int mode;
    int reserved;
    bool active;
};

extern "C" u16 g_Symbol_142371A58;
extern "C" u16 g_Symbol_142371A5A;
extern "C" u16 g_Symbol_142371A60;
}

// @decomp va=0x140ec0830 symbol=ClearStateSymbols_140EC0830 status=cleaned name=ClearStateSymbols subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearStateSymbols_140EC0830(NPC* npc)
{
    npc->mode = 0;
    npc->active = false;
    npc->list.FastRemove(g_Symbol_142371A58);
    npc->list.FastRemove(g_Symbol_142371A5A);
    npc->list.FastRemove(g_Symbol_142371A60);
}
