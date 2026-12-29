// CEntitySonarColorProxy::Init material proxy initialization.
#include "tier0/platform.h"

namespace EntitySonarColorInit
{
struct KeyValues;

struct IMaterialVtbl
{
    u8 m_pad00[0x318];
    s16 (*FindVar)(void* self, const char* name, s32 defaultType, bool complain);
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct CEntitySonarColorProxy
{
    void* vtbl;              // +0x00
    IMaterial* m_pMaterial;  // +0x08
    u16 m_nResultVar;        // +0x10
    u8 m_pad12[0x0e];
    s16 m_nSameTeamVar;      // +0x20
    s16 m_nOtherTeamVar;     // +0x22
    s16 m_nNeutralTeamVar;   // +0x24
};

extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defaultValue);
extern "C" bool InitResultBase_1406E7860(void* self, IMaterial* mat, KeyValues* kv, s32 varType);
} // namespace EntitySonarColorInit

using namespace EntitySonarColorInit;

// @decomp va=0x14073b2d0 symbol=EntitySonarColorProxy_Init_14073B2D0 status=cleaned name=CEntitySonarColorProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool EntitySonarColorProxy_Init_14073B2D0(CEntitySonarColorProxy* self, IMaterial* mat, KeyValues* kv)
{
    const char* sameName = KV_GetString_140474AE0(kv, "sameTeamColorVar", "");
    if (!sameName)
        return false;
    s16 sameVar = mat->vtbl->FindVar(mat, sameName, 3, false);
    self->m_nSameTeamVar = static_cast<u16>(sameVar);
    if (sameVar == -1)
        return false;

    const char* otherName = KV_GetString_140474AE0(kv, "otherTeamColorVar", "");
    if (!otherName)
        return false;
    s16 otherVar = mat->vtbl->FindVar(mat, otherName, 3, false);
    self->m_nOtherTeamVar = static_cast<u16>(otherVar);
    if (otherVar == -1)
        return false;

    self->m_nNeutralTeamVar = -1;
    const char* neutralName = KV_GetString_140474AE0(kv, "neutralTeamColorVar", "");
    if (neutralName && neutralName[0] != '\0')
    {
        s16 neutralVar = mat->vtbl->FindVar(mat, neutralName, 3, false);
        self->m_nNeutralTeamVar = static_cast<u16>(neutralVar);
        if (neutralVar == -1)
            return false;
    }

    if (!InitResultBase_1406E7860(self, mat, kv, 3))
        return false;
    return true;
}
