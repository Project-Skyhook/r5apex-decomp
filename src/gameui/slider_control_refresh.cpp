// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
namespace SliderUI
{
struct Panel { u8 reserved[0x310]; };
struct ConVarRef {
    void* vtable;
    struct ConVarValue {
        u8 pad_00[0x68];
        float m_flValue;
    };
    struct Slot { ConVarValue* val; void* pad; } m_pSlots[];
};

struct SliderControl : Panel {
    u8 pad_310[0x10];
    float m_flValue;         // +0x320
    u8 pad_324[0x0C];
    ConVarRef* m_pConVar;    // +0x330
    u8 pad_338[0x08];
    const char* m_pCvarName; // +0x340
    u8 pad_348[0x10];
    s64 m_nCvarNameCap;      // +0x358
    u8 m_cvarFlag;           // +0x360
};

struct IConVarSystem {
    void** vtable;
    bool IsFlagSet() {
        typedef bool (*Fn)(IConVarSystem*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x260))(this);
    }
    const char* GetString(u8 flag, const char* name, bool b) {
        typedef const char* (*Fn)(IConVarSystem*, u8, const char*, bool);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x310))(this, flag, name, b);
    }
};

extern IConVarSystem* g_pConVarSystem_14D415040;
extern s32 g_nConVarSlot_14D4DCF8C;
extern void* g_pNullConVarVtable_1423323C0;
void SliderControl_SetValue_14094DD90(SliderControl* self, float value, bool force);
void Slider_SetPlaylistVar_14094DFF0(SliderControl* self, const char* name);
extern "C" double atof_1411B2F0C(const char* str);

// @decomp va=0x140950180 size=239 status=cleaned symbol=SliderControl__vfunc_135 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl__vfunc_135(SliderControl* self) {
    ConVarRef* cvar = self->m_pConVar;
    if (cvar && cvar->vtable != &g_pNullConVarVtable_1423323C0) {
        float val = cvar->m_pSlots[g_nConVarSlot_14D4DCF8C].val->m_flValue;
        if (val != self->m_flValue)
            SliderControl_SetValue_14094DD90(self, val, true);
    }

    s64 cap = self->m_nCvarNameCap;
    if (!cap) return;
    _ReadBarrier();
    if (cap == 1)
        return;

    if (g_pConVarSystem_14D415040->IsFlagSet())
        return;

    // Empty-string fallback at 0x141324120.
    const char* name = !self->m_nCvarNameCap ? "" : self->m_pCvarName;
    const char* str = g_pConVarSystem_14D415040->GetString(self->m_cvarFlag, name, true);
    if (!str) {
        Slider_SetPlaylistVar_14094DFF0(self, nullptr);
        return;
    }

    float parsed = static_cast<float>(atof_1411B2F0C(str));
    if (parsed != self->m_flValue)
        SliderControl_SetValue_14094DD90(self, parsed, true);
}
}
