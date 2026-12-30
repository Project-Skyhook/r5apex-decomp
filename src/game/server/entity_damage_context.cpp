#include "tier0/platform.h"

namespace
{
struct DmgNode
{
    u8 pad00[0x08];
    DmgNode* pNext;
    u8 pad10[0x14];
    s32 nDepth;
};
extern "C"
{
    extern void* g_pWorld_14D4ECEF8;
    extern DmgNode* g_pDmgStack_14D4ED1C0;
    void DevWarning_8ddb70(const char* fmt, ...);
    void DmgCtor_140C37840(void* dmg);
    void DmgFill_140D067E0(void* target, s32 amt, void* attacker, void* inflictor, void* extra, void* dmg);
    void TakeDamage_140CE7940(void* target, void* dmg);
}
}

// @decomp va=0x140d066a0 size=310 symbol=Entity_TakeDamageEx_140D066A0 status=cleaned name=sub_140d066a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_TakeDamageEx_140D066A0(u8* target, s32 dmgAmt, u8* attacker, void* inflictor, void* extra)
{
    u8 dmg[0x80];
    DmgCtor_140C37840(dmg);
    if (!attacker)
        attacker = static_cast<u8*>(g_pWorld_14D4ECEF8);
    else
    {
        if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(attacker) + 0x368))(attacker))
        {
            DevWarning_8ddb70("TakeDamage: passing in projectile as attacker");
            return;
        }
    }
    if (dmgAmt > 0x7ffff)
    {
        DevWarning_8ddb70("Damage %i over max damage value of %i", dmgAmt, 0x7ffff);
        dmgAmt = 0x7ffff;
    }
    bool pushed;
    if (!target || !(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(target) + 0x2e8))(target) || target[0x6106] == 0)
    {
        pushed = true;
        for (DmgNode* n = g_pDmgStack_14D4ED1C0; n; n = n->pNext)
            ++n->nDepth;
    }
    else
        pushed = false;
    DmgFill_140D067E0(target, dmgAmt, attacker, inflictor, extra, dmg);
    TakeDamage_140CE7940(target, dmg);
    if (pushed)
    {
        for (DmgNode* n = g_pDmgStack_14D4ED1C0; n; n = n->pNext)
            --n->nDepth;
    }
}
