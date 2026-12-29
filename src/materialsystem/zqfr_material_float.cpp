// Material system: reads a float material parameter value.
// @decomp-remove-flags /GT
// @decomp-flags /GA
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

extern __declspec(thread) int g_MaterialMode;
}

// @decomp va=0x1403b06a0 symbol=Material_ParameterFloat status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE float Material_ParameterFloat(Material* self, short index)
{
    Prepare(self);
    auto& entry = self->parameters[index];
    int mode = g_MaterialMode;
    auto value = entry.offset + self->data[mode];
    if (!entry.type)
        return static_cast<float>(*reinterpret_cast<int*>(value));
    return *reinterpret_cast<float*>(value);
}
