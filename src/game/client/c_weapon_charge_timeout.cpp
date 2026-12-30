// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientGlobals
{
    byte pad[0x28];
    float curtime;
};

struct Weapon
{
    byte pad[0x1308];
    float startTime;
    float nextTime;
    float localTime;
    byte gap[0x166c - 0x1314];
    int charges;
    int active;
    byte pad1674[0x1788 - 0x1674];
    void* callback;
    byte pad1790[0x18a4 - 0x1790];
    int threshold;
    byte pad18a8[0x19f1 - 0x18a8];
    bool disabled;
    byte pad19f2[0x27e0 - 0x19f2];
    int mode;
    byte pad27e4[0x2a4c - 0x27e4];
    int useLocalTime;
};

struct Context
{
    struct Methods
    {
        void (*Select)(Context*, int);
    }* methods;
};
struct Argument
{
    void* value;
    int reserved;
    int type;
};
extern "C" ClientGlobals* gpGlobals_Client_14171F448;
extern "C" int g_Slot_14171FB20;
extern "C" int g_Context_141724024;
extern "C" Context* g_Manager_14D415020;
extern "C" void* g_VM_14D4D9700;
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" void* T13_7D9330(Weapon*);
extern "C" void ScriptCall_141055BF0(void*, void*, Argument*, int, void*, void*);
}

// @decomp va=0x140a43f80 size=285 symbol=CheckWeaponChargeTimeout_140A43F80 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CheckWeaponChargeTimeout_140A43F80(Weapon* weapon)
{
    float start = weapon->startTime;
    if (start == 0.f)
        return;

    float cur = gpGlobals_Client_14171F448->curtime;
    if ((weapon->threshold > 0 || (!weapon->mode && !weapon->disabled)) && weapon->useLocalTime > 0)
        cur = weapon->localTime;

    float threshold = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(start), _mm_load_ss(&weapon->nextTime)));
    if (threshold > cur)
        return;
    if (weapon->charges > 0 && weapon->active >= 1)
        return;

    void* const empty = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    weapon->startTime = 0.f;
    if (weapon->callback != empty)
    {
        if (g_Slot_14171FB20 != -1)
        {
            Context* manager = g_Manager_14D415020;
            manager->methods->Select(manager, HashThreeWords_140C40FC0(g_Slot_14171FB20, g_Context_141724024, 0));
        }
        Argument arg;
        void* handle = T13_7D9330(weapon);
        arg.type = 0x230000;
        arg.value = handle;
        ScriptCall_141055BF0(g_VM_14D4D9700, weapon->callback, &arg, 1, nullptr, nullptr);
    }
}
