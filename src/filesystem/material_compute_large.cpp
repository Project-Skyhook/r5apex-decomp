// Source Engine filesystem: CMaterial::GetComputeState implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Shader
{
    struct Methods
    {
        void* reserved[13];
        void (*update)(Shader*, void*, void*);
    }* ops;
};

struct Material
{
    byte pad[0x10];
    Shader* shader;
    byte pad18[0x30];
    void* params;
    byte pad50[0x18];
    u32 version;
    int reserved;
    int flags;
    byte pad74[0x74];
    u32* data;
    byte padf0[0x34];
    u32 changes;
};

struct ComputeState
{
    void* params;
    u32* data;
    Shader* shader;
    void* state;
    int flags;
};

extern "C" u32 g_ShaderVersion_14C198A9C;
extern "C" u8 g_BaseShader_1428852D0[];
extern "C" u8 g_ComputeShader_1428852A8[];
extern "C" Shader* CastShader_14119FA5C(Shader*, int, void*, void*, int);
}

// @decomp va=0x1403af030 symbol=Material_GetComputeState_1403AF030 status=cleaned name=CMaterial::GetComputeState subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int Material_GetComputeState_1403AF030(Material* self, ComputeState* out)
{
    auto* state = &self->version;
    u32 version = (self->changes & 0xffff) | g_ShaderVersion_14C198A9C;
    if (*state != version)
    {
        Shader* shader = CastShader_14119FA5C(self->shader, 0, g_BaseShader_1428852D0, g_ComputeShader_1428852A8, 0);
        *state = version;
        shader->ops->update(shader, self->params, state);
    }
    out->data = self->data + 1;
    out->params = self->params;
    out->shader = self->shader;
    out->state = state;
    out->flags = self->flags;
    return 0;
}
