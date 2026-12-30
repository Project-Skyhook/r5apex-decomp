#include "tier0/platform.h"

namespace
{
struct MatVtbl
{
    u8 m_pad00[0x148];
    void (*SetFlag)(void* self, s32 bit, bool val);
    u8 m_pad150[0x1C8];
    u16 (*FindVar)(void* self, const char* name, s32 a3, s32 a4);
};

struct Material
{
    MatVtbl* vtbl;
};

struct MaterialProxy
{
    void* methods;
    Material* material;
    u16 variable;
    byte reserved[2];
    s32 mode;
    s32 index;
};

extern "C" const char g_szEmpty_141324120[];
extern "C" const char* Kv_GetStr_140474AE0(void* kv, const char* key, const char* def);
extern "C" s32 StrCmpI_140466D30(const char* a, const char* b);
}

// @decomp va=0x1406e7860 symbol=MatProxy_InitResultVar_1406E7860 status=cleaned name=MatProxy_InitResultVar subsys=client_entities
extern "C" DECOMP_NOINLINE bool MatProxy_InitResultVar_1406E7860(MaterialProxy* self, Material* mat, void* kv, s32 mode)
{
    const char* name = Kv_GetStr_140474AE0(kv, "resultVar", g_szEmpty_141324120);
    if (!name)
        return false;
    self->index = -1;
    u16 var = mat->vtbl->FindVar(mat, name, mode, 0);
    self->variable = var;
    if (static_cast<s16>(var) == -1)
        return false;
    self->mode = mode;
    if (StrCmpI_140466D30(name, "$alpha") == 0)
        mat->vtbl->SetFlag(mat, 8, true);
    self->material = mat;
    return true;
}
