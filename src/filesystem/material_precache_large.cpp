// Source Engine filesystem: PrecacheMaterial implementation.
#include "tier0/platform.h"

namespace
{
struct Material
{
    u8 pad[0x10];
    void* shader;
    u32 reserved;
    u16 name;
    u16 group;
    int type;
    u16 state;
    u16 flags;
    u8 pad28[0xFC];
    int changes;
};

extern "C" bool LoadVars_1403AD7E0(Material*, void*, void*, void*);
extern "C" void EnsureSymbols_14047FDC0();
extern "C" void* g_SymbolTable_14D40E7D0;
extern "C" const char* NameForSymbol_14033D690(void*, u16*);
extern "C" void LoadShader_1403ABDB0(Material*, const char*, int);
extern "C" bool InitState_1403ACCC0(Material*);
extern "C" void Fallback_1403ACDE0(Material*);
extern "C" void UpdateState_1403AF0E0(Material*);
extern "C" void UpdateFlags_1403ACB30(Material*);
}

// @decomp va=0x1403ab3c0 symbol=PrecacheMaterial_1403AB3C0 status=cleaned name=PrecacheMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void PrecacheMaterial_1403AB3C0(Material* self)
{
    if (self->flags & 6)
        return;
    if (!(self->flags & 0x18) && !LoadVars_1403AD7E0(self, nullptr, nullptr, nullptr))
        return;

    self->flags |= 2;
    if (self->shader)
    {
        u16 name = self->name;
        EnsureSymbols_14047FDC0();
        const char* text = NameForSymbol_14033D690(g_SymbolTable_14D40E7D0, &name);
        LoadShader_1403ABDB0(self, text, self->type);
    }
    if (!InitState_1403ACCC0(self))
        Fallback_1403ACDE0(self);

    ++self->changes;
    UpdateState_1403AF0E0(self);
    UpdateFlags_1403ACB30(self);
    self->flags = (self->flags & ~2) | 4;
}
