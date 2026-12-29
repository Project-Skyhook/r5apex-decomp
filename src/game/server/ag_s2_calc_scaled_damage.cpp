// CalcScaledDamage: applies damage-type and custom-flag multipliers via target virtuals or fallback ConVars.
#include "tier0/platform.h"

namespace ScaleDamageValue
{
struct ConVar
{
    byte pad00[0x68];
    float m_flValue; // +0x68
};

struct DamageInfo
{
    byte pad00[0x38];
    float m_flDamage;     // +0x38
    byte pad3C[0x10];
    u32 m_iDamageType;    // +0x4c
    byte pad50[0x0c];
    u32 m_iCustomFlags;   // +0x5c
};

struct Target
{
    void** vtbl;
};

extern "C" ConVar* g_pScaleA_1427BC228;
extern "C" ConVar* g_pScaleB_1427BC188;
extern "C" ConVar* g_pScaleC_1427BBFA8;
extern "C" u32 g_iMask_14D4E6F64;

using ScaleFn = float (*)(Target*);
} // namespace ScaleDamageValue

// @decomp va=0x140def930 symbol=CalcScaledDamage_140DEF930 status=cleaned name=sub_140def930 subsys=server_and_world
extern "C" DECOMP_NOINLINE float CalcScaledDamage_140DEF930(const ScaleDamageValue::DamageInfo* info, ScaleDamageValue::Target* target)
{
    using namespace ScaleDamageValue;
    u32 type = info->m_iDamageType;
    float dmg = info->m_flDamage;
    if (type & 2)
    {
        if (target)
            dmg *= reinterpret_cast<ScaleFn>(target->vtbl[0x18 / 8])(target);
        else
            dmg *= g_pScaleA_1427BC228->m_flValue;
    }
    if (info->m_iCustomFlags & g_iMask_14D4E6F64)
    {
        if (target)
            dmg *= reinterpret_cast<ScaleFn>(target->vtbl[0x20 / 8])(target);
        else
            dmg *= g_pScaleB_1427BC188->m_flValue;
    }
    if (type & 0x20)
    {
        if (target)
            dmg *= reinterpret_cast<ScaleFn>(target->vtbl[0x28 / 8])(target);
        else
            dmg *= g_pScaleC_1427BBFA8->m_flValue;
    }
    if ((type & 8) && target)
        dmg *= reinterpret_cast<ScaleFn>(target->vtbl[0x30 / 8])(target);
    return dmg;
}
