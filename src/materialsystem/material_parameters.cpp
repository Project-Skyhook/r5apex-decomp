// @decomp-remove-flags /GT
// @decomp-flags /GA
#include <intrin.h>
#include "tier0/platform.h"

namespace MaterialParameters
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

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x5b0 / 8];
        void* (*GetErrorTexture)(MaterialSystem*);
    }* methods;
};

extern "C" MaterialSystem g_Materials_1635A6540;
extern "C" void PrepareTexture_1403AB3C0(Material*);
extern "C" __declspec(thread) int g_MaterialMode;
} // namespace MaterialParameters

using namespace MaterialParameters;

// @decomp va=0x1403b0620 size=116 status=cleaned symbol=CMaterial_Vfunc107_1403B0620 name=CMaterial::vfunc_107 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 CMaterial_Vfunc107_1403B0620(Material* self, short index)
{
    Prepare(self);
    auto& entry = self->parameters[index];
    u8* value = self->data[g_MaterialMode] + entry.offset;
    return (!entry.type) ? *reinterpret_cast<s32*>(value) : static_cast<s32>(*reinterpret_cast<f32*>(value));
}

// @decomp va=0x1403b05b0 symbol=GetTextureParameter_1403B05B0 status=cleaned name=CMaterial::GetTextureParameter subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* GetTextureParameter_1403B05B0(Material* material, short index)
{
    auto* self = reinterpret_cast<Material*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(material))));
    PrepareTexture_1403AB3C0(self);
    int mode = _mm_cvtsi128_si32(_mm_cvtsi32_si128(g_MaterialMode));
    const auto& entry = self->parameters[index];
    void* texture = *reinterpret_cast<void**>(self->data[mode] + entry.offset);
    if (texture == reinterpret_cast<void*>(-1))
        return g_Materials_1635A6540.methods->GetErrorTexture(&g_Materials_1635A6540);
    return texture;
}
