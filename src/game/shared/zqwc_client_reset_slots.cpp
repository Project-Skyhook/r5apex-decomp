// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace ClientWeaponSlots
{
struct Weapon
{
    byte pad[0x1458];
    int active;
    int ids[8];
    int states[8];
    float weights[8];
    byte reserved[32];
    int flags[8];
    float offsets[8];
    float times[8];
    int tags[8];
    byte reserved2[8];
    int secondary[8];
    int counts[8];
    float starts[8];
};
extern "C" bool Predicted_140A386C0(Weapon*);
extern "C" void* g_Player_14D4138E0;
extern "C" byte* g_Engine_14D415040;
extern "C" void Warn_1408DDB70(const char*, ...);

// @decomp va=0x140a55430 symbol=ResetWeaponSlots_140A55430 status=cleaned name=ResetWeaponSlots subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetWeaponSlots_140A55430(Weapon* self, bool tags, bool secondary)
{
    if (Predicted_140A386C0(self) && g_Player_14D4138E0)
    {
        for (int i=0; i<8; ++i)
        {
            if (self->ids[i] != -1)
                self->ids[i] = -1;
            self->states[i] = 0;
            if (self->weights[i] != 0.f)
                self->weights[i] = 0.f;
            if (self->flags[i] != 0)
                self->flags[i] = 0;
            if (self->offsets[i] != 0.f)
                self->offsets[i] = 0.f;
            if (self->times[i] != 0.f)
                self->times[i] = -3.402823466e38f;
            if (secondary)
            {
                if (self->secondary[i] != -1)
                    self->secondary[i] = -1;
                if (self->counts[i] != 0)
                    self->counts[i] = 0;
                if (self->starts[i] != 0.f)
                    self->starts[i] = -1.f;
            }
            if (tags && self->tags[i] != -1)
                self->tags[i] = -1;
        }
        self->active = 0;
    }
    else
    {
        using Check = bool(*)(byte*);
        if (!(*reinterpret_cast<Check**>(g_Engine_14D415040))[0x7e8 / 8](g_Engine_14D415040))
            Warn_1408DDB70("Cannot be called from non-predicted client script");
    }
}
}

