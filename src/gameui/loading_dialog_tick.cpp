// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ProgressBar
{
    byte reserved[0x2b4];
    byte dirty;
    byte reserved2b5[3];
    unsigned revision;
};

struct LoadingDialog
{
    byte reserved[0x758];
    ProgressBar* bar;
    byte reserved760[0xe];
    bool active;
    byte reserved76f[5];
    float lastUpdate;
};

extern "C" double Plat_FloatTime_140466C00();
}

// @decomp va=0x14094b0b0 symbol=LoadingDialog_Tick_14094B0B0 status=cleaned name=LoadingDialog::Tick subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void LoadingDialog_Tick_14094B0B0(LoadingDialog* self)
{
    if (!self->bar || !self->active)
        return;

    const float now = static_cast<float>(Plat_FloatTime_140466C00());
    if (now > self->lastUpdate + 0.09f)
    {
        auto* bar = self->bar;
        auto* revision = reinterpret_cast<unsigned*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&bar->revision))));
        self->lastUpdate = now;
        bar->dirty = 1;
        ++*revision;
    }
}
