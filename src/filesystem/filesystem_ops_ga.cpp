// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine filesystem: CMaterial integer parameter getter.
#include "tier0/platform.h"

namespace AgW4nFilesMatInt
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
} // namespace AgW4nFilesMatInt

using namespace AgW4nFilesMatInt;

// @decomp va=0x1403b0620 size=116 status=cleaned symbol=CMaterial_Vfunc107_1403B0620 name=CMaterial::vfunc_107 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 CMaterial_Vfunc107_1403B0620(Material* self, short index)
{
    Prepare(self);
    auto& entry = self->parameters[index];
    u8* value = self->data[g_MaterialMode] + entry.offset;
    return (!entry.type) ? *reinterpret_cast<s32*>(value) : static_cast<s32>(*reinterpret_cast<f32*>(value));
}
