// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include "tier0/memalloc.h"

namespace
{
struct Texture
{
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void AddReference(int) = 0;
};
struct TextureSystem
{
    struct Methods
    {
        Texture* (*FindTexture)(TextureSystem*, const char*, int, int, int);
        Texture* (*FindCubeMap)(TextureSystem*, const char*, int, int);
    }* methods;
};
struct Parameter
{
    u16 name;
    u16 offset;
    u8 type;
    s8 flags;
};
struct Material
{
    Parameter* parameters;
    byte* values;
};
struct Context
{
    Material* material;
    byte reserved[12];
    int textureGroup;
};

extern "C" TextureSystem g_TextureSystem_141985E20;

template <bool CacheFlags = false>
static FORCEINLINE void LoadTexture(Context* context, Material*& material, int slot, int flags, byte* pinnedValues = nullptr)
{
    Parameter& parameter = PointerOps::ThroughCarry(material->parameters)[slot];
    auto& value = *reinterpret_cast<void**>((pinnedValues ? pinnedValues : material->values) + parameter.offset);
    const auto flagsByte = CacheFlags ? IndexOps::ThroughCarry(static_cast<u8>(parameter.flags)) : static_cast<u8>(parameter.flags);
    if (static_cast<s8>(flagsByte) < 0)
    {
        if (CacheFlags)
            parameter.flags = static_cast<s8>(flagsByte & 0x7f);
        else
            parameter.flags &= 0x7f;
        char* path = static_cast<char*>(value);
        if (path && *path)
        {
            Texture* texture = g_TextureSystem_141985E20.methods->FindTexture(&g_TextureSystem_141985E20, path, context->textureGroup, 0, flags);
            value = texture;
            texture->AddReference(-1);
            MemAlloc_Get()->FreeImpl(path);
            material = context->material;
        }
        else
        {
            value = nullptr;
        }
    }
}
}

// @decomp va=0x140422eb0 symbol=LoadScreenSpaceTextures_140422EB0 status=cleaned name=screenspace_general::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void LoadScreenSpaceTextures_140422EB0(void*, Context* context)
{
    context = PointerOps::ThroughSimd(context);
    Material* material = context->material;
    byte* values = material->values;
    LoadTexture(context, material, 6, *reinterpret_cast<const int*>(values + 0xcc) ? 0 : 0x80000, values);
    LoadTexture<true>(context, material, 30, *reinterpret_cast<const int*>(values + 0xd0) ? 0 : 0x80000);
    LoadTexture<true>(context, material, 31, *reinterpret_cast<const int*>(values + 0xd4) ? 0 : 0x80000);
    LoadTexture(context, material, 32, *reinterpret_cast<const int*>(values + 0xd8) ? 0 : 0x80000);
}
