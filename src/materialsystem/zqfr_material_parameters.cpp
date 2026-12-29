// Material system: reads raw and 2/3/4-component material parameter values.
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

extern __declspec(thread) volatile int g_MaterialMode;

static FORCEINLINE u8* Value(Material* self, short index)
{
    Prepare(self);
    int mode = g_MaterialMode;
    return self->parameters[index].offset + self->data[mode];
}
}

// @decomp va=0x1403b0720 symbol=Material_ParameterData status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u8* Material_ParameterData(Material* self, short index)
{
    return Value(self, index);
}

// @decomp va=0x1403b0780 symbol=Material_Parameter2 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_Parameter2(Material* self, short index, float* dest)
{
    auto values = reinterpret_cast<float*>(Value(self, index));
    dest[0] = values[0];
    dest[1] = values[1];
}

// @decomp va=0x1403b0800 symbol=Material_Parameter3 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_Parameter3(Material* self, short index, float* dest)
{
    auto values = reinterpret_cast<float*>(Value(self, index));
    dest[0] = values[0];
    dest[1] = values[1];
    dest[2] = values[2];
}

// @decomp va=0x1403b0880 symbol=Material_Parameter4 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_Parameter4(Material* self, short index, float* dest)
{
    auto values = reinterpret_cast<float*>(Value(self, index));
    dest[0] = values[0];
    dest[1] = values[1];
    dest[2] = values[2];
    dest[3] = values[3];
}
