// Material system: resolves the tool texture name for a material.
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

namespace
{
struct Parameter
{
    u16 id;
    u16 offset;
    u8 type;
    signed char flags;
};

struct Material
{
    u8 reserved[0x1c];
    u16 name;
    byte pad1e[8];
    u8 state;
    u8 padding[0x11];
    Parameter* parameters;
    u8* data[2];
    u16 count;
    byte pad52[0xbe];
    void* texture;
};

extern "C" bool LoadVars_1403AD7E0(Material*, void*, void*, void*);

static FORCEINLINE void Prepare(Material* self)
{
    if (!(self->state & 0x18))
        LoadVars_1403AD7E0(self, nullptr, nullptr, nullptr);
}

extern "C" u16 Lookup_1403DB220(const char*);
extern "C" const u8 g_Compatible_14130A0D0[10][10];

extern "C" bool HasFlag_1403AE6E0(Material*, const char*);
extern "C" const char* GetString_1403B0910(Material*, u16);
extern "C" void InitializeSymbols_14047FDC0();
extern "C" void* g_SymbolTable_14D40E7D0;
extern "C" const char* GetSymbol_14033D690(void*, u16*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" char g_TextureName_1699EED50[256];

static FORCEINLINE u16 Find(Material* self)
{
    int types[] = {7, 8};
    Prepare(self);
    u16 id = Lookup_1403DB220("$baseTexture");
    if (id != 0xffff)
    {
        for (size_t i = 0; i < self->count; ++i)
        {
            if (self->parameters[i].id != id)
                continue;
            int type = self->parameters[i].type;
            for (ptrdiff_t j = 0; j < 2; ++j)
                if (type == types[j])
                    return u16(i);
            for (ptrdiff_t j = 0; j < 2; ++j)
                if (g_Compatible_14130A0D0[types[j]][type])
                    return u16(i);
            break;
        }
    }
    return 0xffff;
}
}

// @decomp va=0x1403ae080 symbol=Material_ToolTexture_1403AE080 status=cleaned name=Material_ToolTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* Material_ToolTexture_1403AE080(Material* self)
{
    Prepare(self);
    if (HasFlag_1403AE6E0(self, "%noToolTexture"))
        goto fail;
    {
        short index = Find(self);
        const char* name;
        if (index != -1)
            name = GetString_1403B0910(self, index);
        else
        {
            u16 symbol = self->name;
            InitializeSymbols_14047FDC0();
            name = GetSymbol_14033D690(g_SymbolTable_14D40E7D0, &symbol);
        }
        if (!name || !strcmp(name, "(null)") || ptrdiff_t(strlen(name)) >= 251)
            goto fail;
        byte flags;
        _addcarry_u8(0, self->state >> 7, 0, &flags);
        Format_14047CBE0(g_TextureName_1699EED50, 256, (flags & 1) ? "%s.vtf" : "materials/%s.vtf", name);
        return g_TextureName_1699EED50;
    }
fail:
    return nullptr;
}
