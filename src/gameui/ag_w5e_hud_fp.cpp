// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// HUD progress bar range setter requiring /fp:precise.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;

namespace AgW5eHudFp {

struct ProgressBar_hf {
    struct Vtbl {
        void* pad0[24];
        const char* (*GetName)(ProgressBar_hf*);
        void* pad1[173];
        bool (*IsProgressBar)(ProgressBar_hf*);
    }* vtbl;
    u8 pad08[0x2F4];
    float m_flMin;
    float m_flInvRange;
    float m_flStart;
    float m_flDuration;
};

struct HudElement_hf {
    u8 pad00[0x28];
    ProgressBar_hf* m_pPanel;
};

extern "C" void HudWarn_8ddb70_hf(const char* fmt, ...);

} // namespace AgW5eHudFp

using namespace AgW5eHudFp;

// @decomp va=0x1409802f0 size=200 status=cleaned symbol=CHudElement__SetProgressRange_hf
extern "C" DECOMP_NOINLINE void CHudElement__SetProgressRange_hf(
    HudElement_hf* self, float minVal, float maxVal, float start, float finish
) {
    if (!self->m_pPanel->vtbl->IsProgressBar(self->m_pPanel)) {
        ProgressBar_hf* panel = self->m_pPanel;
        HudWarn_8ddb70_hf("Hud element is not a progress bar. (%s)", panel->vtbl->GetName(panel));
    } else {
        ProgressBar_hf* panel = self->m_pPanel;
        panel->m_flStart = start;
        if (maxVal == minVal) {
            panel->m_flInvRange = 1.0f;
            panel->m_flMin = 0.0f;
            panel->m_flDuration = 0.0f;
        } else {
            panel->m_flMin = minVal;
            panel->m_flInvRange = 1.0f / (maxVal - minVal);
            panel->m_flDuration = finish - start;
        }
    }
}
