// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/lag_history_movement.h"

namespace
{
using Vec3 = LagHistory::Vector;

struct Matrix3x4
{
    float m[3][4];
};

struct ServerOwner
{
    void** vtable;
    uint8_t pad_0008[0x1784];
    int32_t m_mode0;          // 0x178c
    int32_t m_mode1;          // 0x1790
    uint8_t pad_1794[0x4774];
    uint8_t* m_stateTable;    // 0x5f08
    uint8_t pad_5f10[0x678];
    uint8_t m_bOverride;      // 0x6588
};

struct ServerWeapon
{
    uint8_t pad_0000[0x2623];
    uint8_t m_bUseAttachment; // 0x2623
    uint8_t pad_2624[0x30c];
    int32_t m_modeSelect;     // 0x2930
};
} // namespace

extern "C" uint32_t g_MeleeStateOffset_1423880E0;
extern "C" void Server_GetBaseAttackOrigin_140BF4C00(ServerOwner* owner, Vec3* outPos);

// The movement calculation does not access the lag compensation receiver.
static DECOMP_NOINLINE Vec3* Server_GetOriginOffset_140DE4BD0(void*, Vec3* out, LagHistory::Player* p)
{
    return LagHistory::ComputeMovement(out, p);
}

static FORCEINLINE bool UsesMeleeState(ServerOwner* owner)
{
    u64 offset = g_MeleeStateOffset_1423880E0;
    int state = *reinterpret_cast<const volatile int*>(offset + owner->m_stateTable);
    return ((state - 1) & ~2) == 0;
}

// @decomp va=0x140feaaa0 size=237 symbol=Combat_GetAttackOrigin_Server_140FEAAA0 status=cleaned name=Combat_GetAttackOrigin_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* Combat_GetAttackOrigin_Server_140FEAAA0(
    Vec3* outPos,
    ServerOwner* owner,
    const ServerWeapon* weapon)
{
    Server_GetBaseAttackOrigin_140BF4C00(owner, outPos);

    if (owner->m_bOverride != 0 ||
        UsesMeleeState(owner))
    {
        if (weapon->m_bUseAttachment)
        {
            int32_t slot = (weapon->m_modeSelect == 1) ? owner->m_mode1 : owner->m_mode0;
            if (slot > 0)
            {
                Matrix3x4 mat;
                if (reinterpret_cast<bool(*)(ServerOwner*, int32_t, Matrix3x4*)>(owner->vtable[0x920 / 8])(owner, slot, &mat))
                {
                    outPos->x = mat.m[0][3];
                    outPos->y = mat.m[1][3];
                    outPos->z = mat.m[2][3];
                }
            }
        }
    }

    Vec3 offset;
    Vec3* pOff = Server_GetOriginOffset_140DE4BD0(nullptr, &offset, reinterpret_cast<LagHistory::Player*>(owner));
    outPos->x -= pOff->x;
    outPos->y -= pOff->y;
    outPos->z -= pOff->z;
    return outPos;
}
