// Voice codec: updates voice preprocessor gain and noise-suppression settings.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Config
{
    void** methods;
    byte pad[0x60];
    float number;
    int value;
};
struct Preprocessor
{
    int frameSize;
    int count;
    int rate;
    byte pad[12];
    int denoise;
    int agc;
    int vad;
    byte pad2[16];
    int suppression;
    byte pad3[0x50];
    float* noise;
    byte pad4[0x68];
    int enabled;
    float target;
    byte pad5[0x14];
    float gain;
    float maximum;
    float increase;
    float decrease;
};
extern "C" Config* g_MaxGain_141876118;
extern "C" Config* g_Target_141875F38;
extern "C" Config* g_Suppression_141875D58;
extern "C" Config* g_Increase_141875CB8;
extern "C" Config* g_Decrease_141876078;
extern "C" int g_VoiceVersion_14171A578;
extern "C" void* GetStdStream_1411AC5A8(int);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" double Exp_1411CDF00(double);
extern "C" int abs(int);
}

// @decomp va=0x140364690 symbol=UpdateVoicePreprocessor status=cleaned name=UpdateVoicePreprocessor subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int UpdateVoicePreprocessor(Preprocessor* self)
{
    PrintStream_1401DBCB0(GetStdStream_1411AC5A8(2), "warning: %s\n", "The VAD has been replaced by a hack pending a complete rewrite");
    self->agc = 1;
    self->denoise = 1;
    self->enabled = 1;
    self->vad = 1;
    for (int i = 0; i < self->count; ++i)
        self->noise[i] = 0;
    self->maximum = float(Exp_1411CDF00(g_MaxGain_141876118->value * 0.11513f));
    self->target = float(g_Target_141875F38->value);
    if (self->target < 1.0f)
        self->target = 1.0f;
    else if (self->target > 32768.0f)
        self->target = 32768.0f;
    self->suppression = -abs(g_Suppression_141875D58->value);
    float size = float(self->frameSize);
    float rate = float(self->rate);
    self->increase = float(Exp_1411CDF00(g_Increase_141875CB8->value * 0.11513f * size / rate));
    float decrease = float(Exp_1411CDF00(g_Decrease_141876078->value * 0.11513f * size / rate));
    int version = g_VoiceVersion_14171A578;
    self->decrease = decrease;
    return version;
}
