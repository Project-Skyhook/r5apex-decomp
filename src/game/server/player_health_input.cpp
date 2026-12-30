// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace PlayerHealth
{
struct VariantValue
{
    u8 pad00[0x10];
    s32 m_int;  // 0x10
    u8 pad14[0x10];
    s32 m_type; // 0x24
};

struct DamageInfo
{
    u8 pad00[0x2c];
    s32 m_attacker; // 0x2c
    u8 pad30[0x50];
};

template<typename T, size_t Offset, size_t VfuncOff>
struct CNetVarField
{
    T m_val;

    __forceinline void Notify()
    {
        u8* outer = reinterpret_cast<u8*>(this) - Offset;
        reinterpret_cast<void(__fastcall*)(void*, void*)>(
            (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
    }

    __forceinline void Set(const T& v)
    {
        if (m_val != v)
        {
            Notify();
            m_val = v;
        }
    }

    __forceinline void operator=(const T& v) { Set(v); }
    __forceinline void operator+=(T d) { Set(m_val + d); }
};

struct CBaseEntity
{
    u8 pad00[0x58];
    s16 m_edict58;
    u8 pad5a[0x488 - 0x5a];
    s32 m_maxHealth488;                            // 0x488
    CNetVarField<s32, 0x48c, 0x7b8> m_health;      // 0x48c
    u8 pad490[0x14];
    u8 m_lifeState4a4;                             // 0x4a4
    u8 pad4a5[0x03];
    u32 m_flags4a8;                                // 0x4a8
};

extern "C" DamageInfo* InitDamageInfo_140C37940(DamageInfo*, CBaseEntity*, CBaseEntity*, float, s32);
extern "C" void TakeDamage_140CE7940(CBaseEntity*, DamageInfo*);

// @decomp va=0x140dd4430 size=260 status=cleaned symbol=PlayerSetHealth_140DD4430 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PlayerSetHealth_140DD4430(CBaseEntity* self, VariantValue* v)
{
    s32 target = (v->m_type == 5) ? v->m_int : 0;
    s32 cur = self->m_health.m_val;
    s32 diff = abs(cur - target);
    if (target > cur)
    {
        if (self->m_flags4a8 <= 0 && self->m_lifeState4a4)
        {
            float fdiff = _mm_cvtss_f32(_mm_set_ss(static_cast<float>(diff)));
            if (self->m_edict58 != -1 && self->m_lifeState4a4 == 2)
            {
                s32 maxH = self->m_maxHealth488;
                if (cur < maxH)
                {
                    self->m_health += static_cast<s32>(fdiff);
                    if (self->m_health.m_val > maxH)
                        self->m_health = maxH;
                }
            }
        }
    }
    else if (target < cur)
    {
        DamageInfo info;
        TakeDamage_140CE7940(self, InitDamageInfo_140C37940(&info, self, self, static_cast<float>(diff), 0));
    }
}
}
