#include "tier0/platform.h"
#include <cassert>
#include <intrin.h>
namespace
{
struct ModelPropSubVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
};

struct ModelPropSub
{
    ModelPropSubVtbl* vtbl;
};

struct ModelPropBase
{
    u8 m_pad00[0x134];
    s32 m_nCount; // +0x134
};

struct ModelPropOverride
{
    u8 m_pad00[0x60];
    s32 m_nCount; // +0x60
};

struct ModelPropData
{
    u8 m_pad00[0x08];
    ModelPropBase* m_pBase;         // +0x08
    ModelPropOverride* m_pOverride; // +0x10
};

struct ModelPropEnt
{
    u8 m_pad00[0x10];
    ModelPropSub m_sub10;     // +0x10
    u8 m_pad18[0xF1C];
    float m_flValues[107];      // +0xF34

    ModelPropData* m_pData;   // +0x10E0
};

}
extern "C" void ModelProp_Init_1407CA870(ModelPropEnt* self);

// @decomp va=0x1405ecc20 symbol=ModelProp_GetFloat_1405ECC20 status=cleaned name=sub_1405ecc20 subsys=client_entities
extern "C" DECOMP_NOINLINE float ModelProp_GetFloat_1405ECC20(ModelPropEnt* self, s32 index)
{
    if (!self->m_pData && self->m_sub10.vtbl->GetExtra(&self->m_sub10))
        ModelProp_Init_1407CA870(self);
    ModelPropData* data = self->m_pData;
    if (!data)
    {
        _ReadBarrier();
        return 0.f;
    }

    s32 count;
    if (!data->m_pOverride)
    {
        if (data->m_pBase)
            count = data->m_pBase->m_nCount;
        else
            count = 0;
    }
    else
        count = data->m_pOverride->m_nCount;
    if (count < index || index < 0)
        return 0.f;
    assert(index < 107);
    return self->m_flValues[index];
}
