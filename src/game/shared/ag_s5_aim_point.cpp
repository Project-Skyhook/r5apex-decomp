// @decomp-flags /fp:fast
// Source Engine: Target aim point lookup (server and client).
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct TargetDesc
{
    uint8_t pad_0000[0x14];
    Vec3 m_aimOffset; // 0x14
};

struct ServerAimEnt
{
    void** vtable;
};

struct ClientAimEnt
{
    void** vtable;
};
} // namespace

extern "C" void Server_ComputeHitOrigin_140BE1970(void* pObj, Vec3* outPos, int flags);
extern "C" void Client_ComputeHitOrigin_140858710(void* pObj, Vec3* outPos, int flags);

// @decomp va=0x140f9eef0 symbol=Combat_GetAimPoint_Server_140F9EEF0 status=cleaned name=Combat_GetAimPoint_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* Combat_GetAimPoint_Server_140F9EEF0(
    Vec3* outPos,
    ServerAimEnt* owner,
    ServerAimEnt* target,
    bool preferDesc)
{
    if (preferDesc)
    {
        if (!target ||
            (!reinterpret_cast<bool(*)(ServerAimEnt*)>(target->vtable[0x2e8 / 8])(target) &&
             !reinterpret_cast<bool(*)(ServerAimEnt*)>(target->vtable[0x230 / 8])(target)))
        {
            TargetDesc* desc = reinterpret_cast<TargetDesc*(*)(ServerAimEnt*)>(owner->vtable[0xaf0 / 8])(owner);
            *outPos = desc->m_aimOffset;
            return outPos;
        }
    }

    if (target && reinterpret_cast<bool(*)(ServerAimEnt*)>(target->vtable[0x2e8 / 8])(target))
    {
        Server_ComputeHitOrigin_140BE1970(target, outPos, 0);
        return outPos;
    }

    reinterpret_cast<Vec3*(*)(ServerAimEnt*, Vec3*)>(target->vtable[0x4a8 / 8])(target, outPos);
    return outPos;
}

// @decomp va=0x1409d7710 symbol=Combat_GetAimPoint_Client_1409D7710 status=cleaned name=Combat_GetAimPoint_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* Combat_GetAimPoint_Client_1409D7710(
    Vec3* outPos,
    ClientAimEnt* owner,
    ClientAimEnt* target,
    bool preferDesc)
{
    if (preferDesc)
    {
        if (!target ||
            (!reinterpret_cast<bool(*)(ClientAimEnt*)>(target->vtable[0x4b8 / 8])(target) &&
             !reinterpret_cast<bool(*)(ClientAimEnt*)>(target->vtable[0x598 / 8])(target)))
        {
            TargetDesc* desc = reinterpret_cast<TargetDesc*(*)(ClientAimEnt*)>(owner->vtable[0x880 / 8])(owner);
            *outPos = desc->m_aimOffset;
            return outPos;
        }
    }

    if (target)
    {
        void* hitObj = reinterpret_cast<void*(*)(ClientAimEnt*)>(target->vtable[0x550 / 8])(target);
        if (hitObj)
        {
            Client_ComputeHitOrigin_140858710(hitObj, outPos, 0);
            return outPos;
        }
    }

    reinterpret_cast<Vec3*(*)(ClientAimEnt*, Vec3*)>(target->vtable[0x638 / 8])(target, outPos);
    return outPos;
}
