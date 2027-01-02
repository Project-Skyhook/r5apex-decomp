#include "tier0/platform.h"
#include <stdint.h>
namespace
{
struct ModelInfo { void** vtbl; };
struct ClientWeapon
{
    uint8_t pad_0000[0x38];
    int32_t m_id;        // 0x38
    uint8_t pad_003c[0x4e5];
    char m_name[0x1320 - 0x521]; // 0x521
    int32_t droppedModelIndex;   // 0x1320
};

extern "C" {
    extern ModelInfo* g_ModelInfo_14D413E20;
    const char* EntGetClass_140620990(void*);
    void Msg_1408DDC70(const char*, ...);
    void EntSetIdx_1407DBE00(void*, int32_t);
}
}

// @decomp va=0x140a39db0 symbol=Client_SetDroppedModel_140A39DB0 status=cleaned name=SetDroppedModel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_SetDroppedModel_140A39DB0(ClientWeapon* self, const char* name)
{
    typedef int32_t (*LookupFn)(void*, const char*);
    int32_t idx = reinterpret_cast<LookupFn>(g_ModelInfo_14D413E20->vtbl[0x10 / 8])(g_ModelInfo_14D413E20, name);
    if (idx < 0)
    {
        const int id = self->m_id;
        Msg_1408DDC70("%i/%s - %s:  SetDroppedModel:  modelname '%s' is not precached\n", id, self->m_name, EntGetClass_140620990(self), name);
        return;
    }
    self->droppedModelIndex = idx;
    int32_t res = 0;
    if (name && *name != '\0')
    {
        int32_t v = reinterpret_cast<LookupFn>(g_ModelInfo_14D413E20->vtbl[0x10 / 8])(g_ModelInfo_14D413E20, name);
        res = (v < 0) ? 0 : v;
    }
    EntSetIdx_1407DBE00(self, res);
}
