#include <string.h>
#include "vscript/script_variant.h"
#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace PlayerJump
{
struct Entity;
struct Slot { Entity* entity; u32 serial; byte pad[20]; };
extern "C" Slot g_Entities_141F33F58[];

struct Handle
{
    u32 value;
    FORCEINLINE u32 Index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    FORCEINLINE Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Slot& slot = g_Entities_141F33F58[Index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};
struct Player
{
    byte reserved[0x3dc];
    Handle ground;
    byte pad1[0x1a58-0x3e0];
    float jumpTime;
    byte pad2[0x2240-0x1a5c];
    byte* settings;
    byte pad3[0x25dc-0x2248];
    int pressed, released, buttons;
    byte pad4[0x2a68-0x25e8];
    bool active, pad5, used;
    byte pad6;
    float progress;
    bool ending, blocked;
    byte pad7[6];
    float elapsed;
    byte pad8[0x30b8-0x2a7c];
    float timer, lastGroundTime;
};
struct Globals { byte reserved[16]; float time; };
struct Vector { float x,y,z; };
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ClientVM_14D4D9700;
extern "C" Globals* g_Globals_14171F448;
extern "C" u32 g_Allow_142386160;
extern "C" u32 g_Count_142386310;
extern "C" u32 g_Special_142385C80;
extern "C" u32 g_Threshold_1423862F8;
extern "C" u32 g_Stop_142385790;
extern "C" void* g_Callback_141723218;
extern "C" void* ScriptHandle_1407D9330(Player*);
extern "C" bool Check_1408637E0(Player*, Vector*);
extern "C" bool HasJump_1408618F0(Player*);
extern "C" void SetState_1406814B0(Player*, int, bool);

// @decomp va=0x140861c70 symbol=CheckPlayerJump_140861C70 status=cleaned name=CheckPlayerJump subsys=client_entities
extern "C" DECOMP_NOINLINE void CheckPlayerJump_140861C70(Player* p, void*, Vector* velocity)
{
    union { byte* settings; unsigned long long settingsBits; };
    settings = p->settings;
    if (!Check_1408637E0(p, velocity))
        return;
    bool stop = (p->active && p->used && settings[g_Allow_142386160]) ||
                *reinterpret_cast<int*>(settings + g_Count_142386310) <= 1;
    if (!settings[g_Special_142385C80])
    {
        if (!p->active)
        {
            if (!p->ground.Get() && g_Globals_14171F448->time - p->lastGroundTime > .1f && *reinterpret_cast<int*>(settings + g_Count_142386310) <= 0)
                goto finish;
            if ((p->buttons & 2) && *reinterpret_cast<int*>(settings + g_Count_142386310) <= 1)
                goto finish;
            if ((p->pressed & 2) && *reinterpret_cast<int*>(settings + g_Count_142386310) > 1)
                goto finish;
            if (HasJump_1408618F0(p))
                goto finish;
        }
        if (p->active && (p->buttons & 2))
        {
            if (*reinterpret_cast<float*>(settings + g_Threshold_1423862F8) > p->progress || stop)
                goto finish;
        }
    }
    if (!settings[g_Special_142385C80] || p->active || !p->blocked)
        return;
finish:
    if (void* callback = g_Callback_141723218)
    {
        void* h = ScriptHandle_1407D9330(p);
        Variant arg;
        // An entity argument has no element count.
        arg.flags = 0;
        arg.kind = 35;
        arg.object = h;
        ScriptCall_141055BF0(g_ClientVM_14D4D9700, callback, &arg, 1, nullptr, nullptr);
    }
    SetState_1406814B0(p, 7, false);
    if (p->active && settings[g_Allow_142386160])
        p->used = true;
    Globals* globals = g_Globals_14171F448;
    p->active = false;
    p->ending = true;
    memcpy(&p->jumpTime, &PointerOps::ThroughSimd(globals)->time, sizeof(float));
    p->elapsed = 0.f;
    p->active = false;
    if (settings[g_Stop_142385790])
        velocity->z = 0.f;
    p->timer = -1.f;
}
}
