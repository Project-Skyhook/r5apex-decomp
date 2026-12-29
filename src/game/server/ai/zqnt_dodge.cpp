// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;
static FORCEINLINE Entity* Receiver(Entity* e)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(e), 0, &address);
    return reinterpret_cast<Entity*>(address);
}
struct Entity
{
    struct Methods
    {
        void* slots[72];
        Entity* (*GetCombatTarget)(Entity*);
        void* more[69];
        int (*GetRangeMode)(Entity*);
    }* methods;
};
static FORCEINLINE Entity::Methods* MethodsFor(Entity* entity)
{
    return reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(entity))))->methods;
}

struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x59a0 - 8];
    int schedule;
    byte scheduleState[0x5a34 - 0x59a4];
    unsigned conditions;
    byte animationState[0x5ad0 - 0x5a38];
    byte modifiers[0x48];
    int modifierCount;
    byte settingsState[0x5b40 - 0x5b1c];
    int settings;
    byte rangeState[0x5ba0 - 0x5b44];
    float distance;
    byte limits[0x5ea4 - 0x5ba4];
    float range;
    byte pad[4];
    float alternateRange;
    byte actionState[0x6580 - 0x5eb0];
    bool suppressAnimation;
    byte damageState[0x65d8 - 0x6581];
    float lastDamageTime;
    int damageCount;
};
struct Settings
{
    byte pad[0x199c];
    float maxRange;
    float minTime;
    int maxDamageCount;
    byte reserved[0x1b0c - 0x19a8];
    float rangeOffset;
    byte tail[0x1e10 - 0x1b10];
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Settings* volatile g_AI_DamageSettings_165E4B850;
extern "C" Globals* g_AI_DamageGlobals_14D4EC368;
extern "C" float GetDamageAnimationDelay_140C36D10(NPC*);
extern "C" int SelectSequence_140B4C6F0(NPC*, int, void*, int);
extern "C" float GetSequenceDuration_140CC5A90(NPC*, int, int, float);
extern "C" bool AI_StartAtOrigin_140EBE820(NPC*, int, float, float, int, void*);
extern "C" void CAI_MarkDamageTaken_140E8C700(NPC*);

// @decomp va=0x140ed9040 symbol=SelectSchedule_BackwardDodge_140ED9040 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_BackwardDodge_140ED9040(NPC* self)
{
    const int index = self->settings;
    const Settings* table = g_AI_DamageSettings_165E4B850;
    u64 offset = s64(index) * sizeof(Settings);
    _addcarry_u64(0, offset, 0, &offset);
    u64 base = reinterpret_cast<u64>(table);
    const Settings& settings = *reinterpret_cast<const Settings*>(base + offset);
    if (self->damageCount >= settings.maxDamageCount ||
        settings.minTime > g_AI_DamageGlobals_14D4EC368->time - self->lastDamageTime ||
        self->suppressAnimation || GetDamageAnimationDelay_140C36D10(self) > 0.0f)
        return 0;

    Entity* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return 0;
    Entity* target = MethodsFor(enemy)->GetCombatTarget(Receiver(enemy));
    if (!target)
        return 0;

    const float range = MethodsFor(target)->GetRangeMode(Receiver(target)) == 1 ? self->alternateRange : self->range;
    const float maximum = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(settings.maxRange),
                                                  _mm_set_ss(range - settings.rangeOffset)));
    if (self->distance > maximum && !(static_cast<byte>(self->conditions >> 18) & 1))
        return 0;

    const int sequence = SelectSequence_140B4C6F0(self, 243, self->modifiers, self->modifierCount);
    if (sequence != -1)
    {
        const float duration = GetSequenceDuration_140CC5A90(self, sequence, 6, 1.0f);
        if (AI_StartAtOrigin_140EBE820(self, sequence, 0.0f, duration, 9, nullptr))
        {
            CAI_MarkDamageTaken_140E8C700(self);
            return 81;
        }
        if (self->schedule != 84)
            return 84;
    }
    return 0;
}

