// @decomp-flags /fp:precise
#include "game/client/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <cassert>

namespace CockpitHud
{
struct Source
{
    struct Owner
    {
        struct Table { void* pad[6]; void* (*Entity)(Owner*); }* methods;
    };
    struct Table { void* unused; Owner* (*GetOwner)(Source*); }* methods;
};
struct Material
{
    struct Table { void* pad[17]; void (*Apply)(Material*, int, int, int); }* methods;
};
struct Target { byte pad[16]; Material* material; };
struct Setting { byte pad[0x68]; float value; };
struct Globals { byte pad[16]; float time; };
struct Player
{
    byte pad[0x3e0];
    int health;
    byte reserved[0x510 - 0x3e4];
    int maximum;
    byte gap[0x1788 - 0x514];
    unsigned titan;
    byte gap2[0x1bf4 - 0x178c];
    float start, unused, hidden;
    byte gap3[0x3be0 - 0x1c00];
    float previous, hit;
};
struct Entity
{
    struct Table { void* pad[170]; Player* (*GetPlayer)(Entity*); }* methods;
    byte pad[0xd64];
    bool critical;
};
struct Cockpit
{
    byte pad[0x43c];
    unsigned owner;
    byte gap[0x1384 - 0x440];
    float fov;
    byte gap2[0x1490 - 0x1388];
    float amounts[5];
    float alpha[5];
    bool fixedAlpha[5];
    byte gap3[3];
    float size[5];
    bool fixedSize[5];
    byte gap4[3];
    float offsets[5][2];
};

static_assert(offsetof(Cockpit, amounts) == 0x1490, "Cockpit cell strengths");
static_assert(offsetof(Player, maximum) == 0x510, "Max health");
static_assert(offsetof(Player, previous) == 0x3be0, "Previous health fraction");

extern "C" byte entityType_142888A58, cockpitType_142889568;
extern "C" Cockpit* RuntimeCast_14119FA5C(void*, int, const void*, const void*, int);
extern "C" Globals* globals_14171F448;
extern "C" Setting *top_142337A18, *bottom_142335A98, *left_142337668, *right_142335EF8, *center_142334968;
extern "C" float Sin_141203360(float);
extern "C" float lastTime_14D4DD010;
extern "C" bool wasCritical_14D4DCFF6;
extern "C" int lastLevel_14D4DD00C;
extern "C" void Hud_DrawCell_1409683E0(Target*, Cockpit*, int, int, int, float, float, float, float, float);
extern "C" void Draw_1409682C0(Target*, int, int, float, float, float, float);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
    return slot.serial == handle >> 16 ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}
static FORCEINLINE float Clamp(float n)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(n), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}
static FORCEINLINE void Decay(float& value)
{
    if (value > 650.0f)
    {
        const float result = value - 10.0f;
        value = _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&result), _mm_setzero_ps()));
        return;
    }
    const float result = value - 8.0f;
    value = _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&result), _mm_setzero_ps()));
}
static FORCEINLINE float Ease(float t)
{
    return Sin_141203360(float(t * 3.141592653589793 * 0.5));
}
}

using namespace CockpitHud;

// @decomp va=0x140968620 symbol=Hud_Cockpit_140968620 status=cleaned name=HudPanel::UpdateCockpit subsys=hud_and_rui
extern "C" void Hud_Cockpit_140968620(Target* target, Source* source)
{
    if (!source)
        return;
    auto owner = source->methods->GetOwner(source);
    assert(owner != nullptr);
    auto cockpit = RuntimeCast_14119FA5C(owner->methods->Entity(owner), 0, &entityType_142888A58, &cockpitType_142889568, 0);
    if (!cockpit)
        return;
    auto entity = Resolve(cockpit->owner);
    if (!entity)
        return;
    auto player = entity->methods->GetPlayer(entity);
    // A live Titan cockpit is attached to its controlling player.
    assert(player && target && target->material);
    if (player->hidden != 0.0f)
    {
        for (int y = 0; y != 4; ++y)
            for (int x = 0; x != 4; ++x)
                Draw_1409682C0(target, x, y, 1.0f, 0.0f, 0.5f, 0.5f);
        target->material->methods->Apply(target->material, 0, 0, 0);
    }
    else
    {
        cockpit->fov = 70.0f;
        assert(player->maximum > 0);
        float maximum = float(player->maximum);
        int health = player->health;
        float ratio = Clamp(health / maximum);
        float loss = Clamp(player->previous - ratio);
        auto* globals = PointerOps::ThroughSimd(globals_14171F448);
        if (loss > 0)
            player->hit = loss + globals->time;
        for (int i = 0; i < 5; ++i)
            Decay(cockpit->amounts[i]);

        float now = globals->time;
        const float start = player->start;
        float hit = player->hit;
        float top = Clamp((now - start) - top_142337A18->value);
        float bottom = Clamp((now - start) - bottom_142335A98->value);
        float left = Clamp((now - start) - left_142337668->value);
        float right = Clamp((now - start) - right_142335EF8->value);
        float center = _mm_cvtss_f32(_mm_set_ss(Clamp((now - start) - center_142334968->value)));
        auto titan = Resolve(player->titan);
        bool critical = titan && titan->critical;
        const s64 levels = _mm_cvtsi128_si64(_mm_cvtsi64_si128(1));
        float total = float(levels);
        float fraction = 0.0f;
        if (health)
        {
            float step = maximum / total;
            int segment = int((health - 1) / step);
            int remainder = int(health - _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_set_ss(fraction), segment)) * step);
            fraction = Clamp(remainder / step);
        }
        float weight = float(critical ? 0.0 : double(fraction)) * 0.9f + 0.1f;
        int level = int((health - 1) / (maximum / total));
        if (level < lastLevel_14D4DD00C || (critical && !wasCritical_14D4DCFF6))
            lastTime_14D4DD010 = now;
        if (lastTime_14D4DD010 > now)
            lastTime_14D4DD010 = 0;
        float age = now - lastTime_14D4DD010;
        wasCritical_14D4DCFF6 = critical;
        lastLevel_14D4DD00C = level;
        float pulse = age > 2.5f ? 0.0f : age <= 0 ? 1.0f : Ease(1.0f - age / 2.5f);
        float fade = age > 4.0f ? 1.0f : age <= 0 ? 0.0f : Ease(age * 0.25f);
        weight *= fade;
        Hud_DrawCell_1409683E0(target, cockpit, 1, 1, 1, hit, top, ratio, weight, pulse);
        Hud_DrawCell_1409683E0(target, cockpit, 3, 1, 3, hit, bottom, ratio, weight, pulse);
        Hud_DrawCell_1409683E0(target, cockpit, 0, 0, 2, hit, left, ratio, fade, pulse);
        Hud_DrawCell_1409683E0(target, cockpit, 4, 2, 2, hit, right, ratio, fade, pulse);
        Hud_DrawCell_1409683E0(target, cockpit, 2, 1, 2, hit, center, ratio, 1.0f, 0.0f);
        player->previous = ratio;
        target->material->methods->Apply(target->material, 0, 0, 0);
    }
}
