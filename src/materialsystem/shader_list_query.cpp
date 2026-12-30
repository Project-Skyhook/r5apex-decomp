#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct SymbolTable
{
    alignas(8) u8 storage[0x60];
};
extern "C" SymbolTable* SymbolTable_Init_14047FFF0(SymbolTable*, int, u16, bool);
extern "C" void ClearSymbols_1404800A0(SymbolTable*);
extern "C" const char* g_ShaderList_14130B0A0[];
extern "C" void* MoveMemory_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1403dfac0 symbol=GetShaderList_1403DFAC0 status=cleaned name=CShaderSystem::vfunc_13 subsys=rendering
extern "C" DECOMP_NOINLINE int GetShaderList_1403DFAC0(void*, int startInput, int count, const char** output)
{
    unsigned startBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(startInput)));
    int start = static_cast<int>(startBits);
    const s64 startOffset = start;
    SymbolTable table;
    SymbolTable_Init_14047FFF0(&table, start, 512, true);
    const int end = start + count;
    const int copied = (end < 29 ? end : 29) - start;
    if (output)
        MoveMemory_14119E100(output, g_ShaderList_14130B0A0 + startOffset, static_cast<size_t>(copied) * sizeof(*output));
    ClearSymbols_1404800A0(&table);
    return copied;
}
