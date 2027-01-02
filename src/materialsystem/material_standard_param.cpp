#include "tier0/platform.h"

namespace
{
struct MatParam
{
    u16 id;
    u16 offset;
    u8  type;
    u8  flags;
};

struct MaterialObj
{
    u8        pad_00[0x26];
    u8        flags26;
    u8        pad_27[0x11];
    MatParam* params;
    u8*       data[2];
    u16       numParams;
};
} // namespace

extern "C" {
extern u8*          g_StandardParamNames_141358a98[];
extern u8           g_StandardParamFlag_14130a116[];
bool LoadVars_1403AD7E0(MaterialObj*, void*, void*, void*);
u16         __fastcall sub_1403db220(void* name);
const char* __fastcall Material_ParameterString_1403B0910(MaterialObj* mat, s16 idx);
}

// @decomp va=0x1403b01c0 symbol=CMaterial_vfunc_98 status=cleaned name=CMaterial::vfunc_98 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CMaterial_vfunc_98(MaterialObj* mat, u32 paramId)
{
    void* name = g_StandardParamNames_141358a98[paramId];
    if ((mat->flags26 & 0x18) == 0)
        LoadVars_1403AD7E0(mat, nullptr, nullptr, nullptr);
    u16 id = sub_1403db220(name);
    if (id != 0xffff)
    {
        size_t count = mat->numParams;
        for (size_t i = 0; i < count; ++i)
        {
            if (mat->params[i].id == id)
            {
                if (g_StandardParamFlag_14130a116[mat->params[i].type] != 0 && static_cast<s16>(i) != -1)
                    return Material_ParameterString_1403B0910(mat, static_cast<s16>(i));
                break;
            }
        }
    }
    return nullptr;
}
