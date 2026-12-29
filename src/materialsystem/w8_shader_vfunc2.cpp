#include "tier0/platform.h"

namespace W8ShaderVfunc2
{

struct ParamInfo28
{
    u8 data[0x28];
};
static_assert(sizeof(ParamInfo28) == 0x28, "ParamInfo28 size");

extern "C" ParamInfo28 g_BaseParams_14130af60[];
extern "C" ParamInfo28 g_Params_14d403230[];
extern "C" ParamInfo28 g_Params_14d4030a8[];
extern "C" ParamInfo28 g_Params_14d4034e0[];
extern "C" ParamInfo28 g_Params_14d403580[];
extern "C" ParamInfo28 g_Params_14d4035d0[];
extern "C" ParamInfo28 g_Params_14d4036f0[];
extern "C" ParamInfo28 g_Params_14d4035a8[];
extern "C" ParamInfo28 g_Params_14d4038b0[];
extern "C" ParamInfo28 g_Params_14d403980[];
extern "C" ParamInfo28 g_Params_14d403a50[];
extern "C" ParamInfo28 g_Params_14d403b68[];
extern "C" ParamInfo28 g_Params_14d403b90[];
extern "C" ParamInfo28 g_Params_14d403cd0[];
extern "C" ParamInfo28 g_Params_14d403d00[];
extern "C" ParamInfo28 g_Params_14d403e90[];
extern "C" ParamInfo28 g_Params_14d4043e0[];
extern "C" ParamInfo28 g_Params_14d4044d0[];
extern "C" ParamInfo28 g_Params_14d4043b8[];
extern "C" ParamInfo28 g_Params_14d404570[];
extern "C" ParamInfo28 g_Params_14d4044a8[];
extern "C" ParamInfo28 g_Params_14d4045d0[];
extern "C" ParamInfo28 g_Params_14d404ad0[];
extern "C" ParamInfo28 g_Params_14d405390[];
extern "C" ParamInfo28 g_Params_14d4053e0[];
extern "C" ParamInfo28 g_Params_14d4054d0[];
extern "C" ParamInfo28 g_Params_14d4055f0[];
extern "C" ParamInfo28 g_Params_14d405368[];
extern "C" ParamInfo28 g_Params_14d405cd0[];
extern "C" ParamInfo28 g_Params_14d405ca8[];

} // namespace W8ShaderVfunc2
using namespace W8ShaderVfunc2;

#define DEFINE_SHADER_VFUNC2(va, sym, name, tbl) \
    extern "C" DECOMP_NOINLINE ParamInfo28* sym(void* self, int idx) \
    { \
        (void)self; \
        if (idx < 8) \
            return &g_BaseParams_14130af60[idx]; \
        return &tbl[idx - 8]; \
    }

// Returns shader parameter metadata across base (0..7), Basic (8..24), and BasicForceWireframe (25+) tables.
// @decomp va=0x14041c120 symbol=BasicForceWireframe_vfunc_2_14041c120 status=cleaned name=Basic::BasicForceWireframe::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE ParamInfo28* BasicForceWireframe_vfunc_2_14041c120(void* self, int idx)
{
    (void)self;
    if (idx < 0x19)
    {
        if (idx < 8)
            return &g_BaseParams_14130af60[idx];
        return &g_Params_14d403230[idx - 8];
    }
    return &g_Params_14d4030a8[idx - 0x19];
}

