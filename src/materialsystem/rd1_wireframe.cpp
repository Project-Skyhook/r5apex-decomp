// Source Engine materialsystem: Basic::BasicForceWireframe::CShader::InitForceWireframeParameters and CShaderSystem::GetShaderSystemValue helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct WireframeParameters
{
    unsigned flags;
    unsigned flags2;
    u8 padding[0x64];
    int mode;
};
}

// @decomp va=0x14041c180 symbol=InitForceWireframeParameters_14041C180 status=cleaned name=Basic::BasicForceWireframe::CShader::InitForceWireframeParameters subsys=rendering
extern "C" DECOMP_NOINLINE void InitForceWireframeParameters_14041C180(void*, WireframeParameters** params)
{
    auto* shader = params[1];
    shader->flags |= 0x20000000;
    _ReadWriteBarrier();
    const unsigned flags = shader->flags | 0x40;
    shader->flags2 |= 0x40000;
    shader->flags = flags;
    if (!(flags & 0x20000))
        shader->mode = 1;
}

namespace
{
struct SymbolTable
{
    u8 storage[0x60];
};
extern "C" SymbolTable* SymbolTable_Init_14047FFF0(SymbolTable*, int, u16, bool);
extern "C" void ClearSymbols_1404800A0(SymbolTable*);
}

// @decomp va=0x1403dfa80 symbol=GetShaderSystemValue_1403DFA80 status=cleaned name=CShaderSystem::GetShaderSystemValue subsys=rendering
extern "C" DECOMP_NOINLINE int GetShaderSystemValue_1403DFA80(void*, int value)
{
    alignas(8) SymbolTable table;
    SymbolTable_Init_14047FFF0(&table, value, 512, true);
    ClearSymbols_1404800A0(&table);
    return 29;
}
