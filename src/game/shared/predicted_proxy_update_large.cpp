// Source Engine: Updates predicted first-person proxy state prior to data update.
#include "tier0/platform.h"

namespace
{
struct Sample
{
    int flags;
    float origin[3];
    byte pad[0x48 - 0x10];
    int cell[3];
    float offset[3];
};

extern "C" volatile float g_DefaultOffset_167215060[3];
extern "C" void BasePreDataUpdate_14061AAE0(byte*, int);

static FORCEINLINE void ResetSample(Sample* volatile& sample, int cell)
{
    sample->cell[0] = cell;
    sample->cell[1] = cell;
    sample->cell[2] = cell;
    auto& offset = sample->offset;
    offset[0] = g_DefaultOffset_167215060[0];
    offset[1] = g_DefaultOffset_167215060[1];
    static_cast<volatile float&>(offset[2]) = g_DefaultOffset_167215060[2];
}

static FORCEINLINE void UpdateOrigin(Sample* sample, int width)
{
    sample->origin[0] = float(sample->cell[0] * width - 65536) + sample->offset[0];
    sample->origin[1] = float(sample->cell[1] * width - 65536) + sample->offset[1];
    sample->origin[2] = float(sample->cell[2] * width - 65536) + sample->offset[2];
}
}

// @decomp va=0x1409c9770 symbol=PredictedProxy_PreDataUpdate_1409C9770 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PredictedProxy_PreDataUpdate_1409C9770(byte* self, int type)
{
    *reinterpret_cast<int*>(self + 0x101C) = *reinterpret_cast<int*>(self + 0xAC);
    *reinterpret_cast<int*>(self + 0x1040) = *reinterpret_cast<int*>(self + 0xF14);
    *reinterpret_cast<int*>(self + 0x103C) = *reinterpret_cast<int*>(self + 0xEF4);
    self[0x1028] = self[0xA16];
    self[0xA15] = self[0xA14];
    BasePreDataUpdate_14061AAE0(self, type);
    if (type == 1)
    {
        auto samples = reinterpret_cast<Sample**>(self + 0xC0);
        int& width = *reinterpret_cast<int*>(self + 0x3A0);
        int cell = 65536 / int(float(width));
        ResetSample(samples[0], cell);
        ResetSample(samples[1], cell);
        ResetSample(samples[2], cell);

        byte* entity = self - 0x18;
        using Query = bool (*)(byte*);
        if ((*reinterpret_cast<Query**>(entity))[0x4B0 / 8](entity))
        {
            int size = width;
            UpdateOrigin(samples[2], size);
            UpdateOrigin(samples[1], size);
        }
    }
}
