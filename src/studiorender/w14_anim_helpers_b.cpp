// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace EntityNameAccess
{

struct ModelSub
{
    u8  pad00[0x0C];
    s32 m_nNameOff;          // +0x0C
};

struct ModelWrap
{
    u8        pad00[0x08];
    ModelSub* m_pSub;        // +0x08
};

struct NameEnt
{
    void**      m_pVtbl;     // +0x00
    u8          pad08[0x28];
    const char* m_szName30;  // +0x30
};

extern "C" ModelWrap* GetModelWrap_1405A7500(void* anim);

} // namespace EntityNameAccess

// Returns the entity's explicit name (+0x30) if non-empty, otherwise its studio model name string.
// @decomp va=0x1407dbd40 symbol=C_BaseEntity_GetEntityOrModelName status=cleaned name=C_BaseEntity::GetEntityOrModelName subsys=animation
extern "C" const char* C_BaseEntity_GetEntityOrModelName(EntityNameAccess::NameEnt* self)
{
    using namespace EntityNameAccess;
    if (self->m_szName30 && self->m_szName30[0])
        return self->m_szName30;
    using GetAnimFn = void* (*)(NameEnt*);
    void* anim = reinterpret_cast<GetAnimFn>(self->m_pVtbl[0x110 / 8])(self);
    if (!anim || !GetModelWrap_1405A7500(anim))
        return nullptr;
    ModelSub* sub = GetModelWrap_1405A7500(anim)->m_pSub;
    if (sub->m_nNameOff == 0)
        return nullptr;
    return reinterpret_cast<const char*>(sub) + sub->m_nNameOff;
}
