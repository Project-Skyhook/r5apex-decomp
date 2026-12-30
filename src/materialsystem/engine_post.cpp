#include "tier0/memalloc.h"
#include "materialsystem/shader_config.h"
#include <intrin.h>

using namespace ShaderConfig;

// @decomp va=0x14041fbe0 symbol=EnginePost_vfunc10 status=cleaned name=Engine_Post::CShader::vfunc_10 subsys=rendering
extern "C" DECOMP_NOINLINE s32 EnginePost_vfunc10(void* self, const ShaderCfg* info, ShaderObj* shadow, ShaderParams* dyn)
{
    (void)self;
    (void)info;
    dyn->vertexFormat = 0x2000001ull;
    dyn->vsName = "basic_vs40";
    dyn->psName = "engine_post_ps50";
    dyn->extra74 = 0x600;
    dyn->extra70 = 0;
    u64 dynValue;
    _addcarry_u64(0, reinterpret_cast<u64>(dyn), 0, &dynValue);
    dyn = reinterpret_cast<ShaderParams*>(dynValue);
    dyn->stateFlags &= 0xffefu;
    dyn->stateFlags &= 0xfffeu;
    shadow->flags = 0x80000000ull;
    if (!shadow->state)
    {
        shadow->state = MemAlloc_Get()->AllocImpl(0x170);
    }
    return 1;
}
