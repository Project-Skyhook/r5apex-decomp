// @decomp-flags /fp:precise
#include "vscript/script_variant.h"
#include <intrin.h>

namespace
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;

struct ServerGlobals
{
    byte pad[0x28];
    float curtime;
    byte pad2c[0x78 - 0x2c];
    struct ChangeTable
    {
        byte pad[0x40];
        short flags[1];
    }* changes;
};

struct Weapon
{
    byte pad[0x58];
    short index;
    byte pad5a[0x11f8 - 0x5a];
    float startTime;
    float nextTime;
    float localTime;
    byte gap[0x155c - 0x1204];
    int charges;
    int active;
    byte pad1564[0x16f8 - 0x1564];
    void* callback;
    byte pad1700[0x1814 - 0x1700];
    int threshold;
    byte pad1818[0x1961 - 0x1818];
    bool disabled;
    byte pad1962[0x2750 - 0x1962];
    int mode;
    byte pad2754[0x29bc - 0x2754];
    int useLocalTime;
};

struct Context
{
    struct Methods
    {
        void (*Select)(Context*, int);
    }* methods;
};
extern "C" ServerGlobals* gpGlobals_Server_14D4EC368;
extern "C" int g_Slot_141725118;
extern "C" int g_Context_14172CAC4;
extern "C" Context g_Manager_14241D000;
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" void* GetScriptInstance_140B5EB70(Weapon*);
}

// @decomp va=0x141008030 size=307 symbol=CheckWeaponChargeTimeout_141008030 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CheckWeaponChargeTimeout_141008030(Weapon* weapon)
{
    float start = weapon->startTime;
    if (start == 0.f)
        return;

    float cur = gpGlobals_Server_14D4EC368->curtime;
    if ((weapon->threshold > 0 || (!weapon->mode && !weapon->disabled)) && weapon->useLocalTime > 0)
        cur = weapon->localTime;

    float threshold = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(start), _mm_load_ss(&weapon->nextTime)));
    if (threshold > cur)
        return;
    if (weapon->charges > 0 && weapon->active >= 1)
        return;

    if (weapon->startTime != 0.f)
    {
        if (weapon->index != -1)
            _InterlockedOr16(&gpGlobals_Server_14D4EC368->changes->flags[weapon->index], 0x200);
        weapon->startTime = 0.f;
    }
    if (weapon->callback != nullptr)
    {
        if (g_Slot_141725118 != -1)
        {
            Context* manager = &g_Manager_14241D000;
            int key = HashThreeWords_140C40FC0(g_Slot_141725118, g_Context_14172CAC4, 0);
            manager->methods->Select(manager, key);
        }
        Variant arg;
        void* handle = GetScriptInstance_140B5EB70(weapon);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, weapon->callback, &arg, 1, nullptr, nullptr);
    }
}
