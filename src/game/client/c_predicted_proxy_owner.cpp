#include "game/client/entity_handle_lookup.h"

namespace
{
struct ConVarInt
{
    uint8_t pad_0000[0x6c];
    int32_t m_nValue; // 0x6c
};

struct HandleEntBase
{
    void** vtbl;
};

struct PredictedProxy
{
    uint8_t pad_0000[0x43c];
    uint32_t m_hOwner; // 0x43c
};

extern "C" ConVarInt* cvar_1418095A8;
}

// @decomp va=0x1409c9240 symbol=C_PredictedFirstPersonProxy_vfunc_135_1409C9240 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_135 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool C_PredictedFirstPersonProxy_vfunc_135_1409C9240(PredictedProxy* self)
{
    if (!cvar_1418095A8->m_nValue)
        return false;
    HandleEntBase* owner = reinterpret_cast<HandleEntBase*>(ClientHandles::ResolveByIndex(self->m_hOwner));
    if (!owner)
        return false;
    typedef uint8_t* (*GetEntFn)(void*);
    uint8_t* player = reinterpret_cast<GetEntFn>(owner->vtbl[0x550 / 8])(owner);
    using BoolFn = bool (*)(void*);
    if (player && (*reinterpret_cast<BoolFn**>(player))[0x4b8 / 8](player) && player[0x3a92])
        return true;
    return false;
}
