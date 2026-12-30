// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

namespace MaterialParameter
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
    u8 reserved[0x26];
    u8 state;
    u8 padding[0x11];
    Parameter* parameters;
    u8* data[2];
};

extern "C" bool LoadVars_1403AD7E0(Material*, void*, void*, void*);

static FORCEINLINE void Prepare(Material* self)
{
    if (!(self->state & 0x18))
        LoadVars_1403AD7E0(self, nullptr, nullptr, nullptr);
}

extern "C" __declspec(thread) int g_MaterialMode;
} // namespace MaterialParameter

using namespace MaterialParameter;

extern "C" const char* FormatShaderParamValue_1403DD040(Parameter*, void*);

// @decomp va=0x1403b0910 symbol=Material_ParameterString_1403B0910 status=cleaned name=Material_ParameterString subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* Material_ParameterString_1403B0910(Material* self, short index)
{
    Prepare(self);
    _ReadBarrier();
    auto& entry = self->parameters[index];
    u8* value = self->data[static_cast<volatile int&>(g_MaterialMode)] + entry.offset;
    if (entry.type == 7)
        return *reinterpret_cast<const char**>(value);
    return FormatShaderParamValue_1403DD040(&entry, value);
}

// @decomp va=0x1403b0520 symbol=Material_ParameterSet_1403B0520 status=cleaned name=Material_ParameterSet subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_ParameterSet_1403B0520(Material* self, short index)
{
    Prepare(self);
    _ReadBarrier();
    auto& entry = self->parameters[index];
    u8* value = self->data[g_MaterialMode] + entry.offset;
    const char* text = *reinterpret_cast<const char**>(value);
    if (!text)
        return false;
    if (entry.flags < 0 && !*text)
        return false;
    return true;
}
