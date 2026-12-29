// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from zqfr_aspect.cpp ---
namespace src_m0 {
// Material system: selects the closest supported display aspect ratio for a resolution.

extern "C" double fabs(double);
#pragma intrinsic(fabs)
extern "C" const float g_AspectRatios_141306FD0[];

// @decomp va=0x1403684f0 symbol=FindClosestAspectRatio status=cleaned name=FindClosestAspectRatio subsys=files_and_rpak
extern "C" DECOMP_NOINLINE unsigned FindClosestAspectRatio(int width, int height)
{
    float ratio = float(width) / float(height);
    float best = 3.402823466e+38f;
    unsigned index = 5;
    for (unsigned i = 0; i < 5; ++i)
    {
        float difference = float(fabs(g_AspectRatios_141306FD0[i] - ratio));
        if (difference < best)
        {
            best = difference;
            index = i;
        }
    }
    return index;
}
} // namespace src_m0

// --- Merged from zqfr_encode_voice.cpp ---
namespace src_m1 {
// Voice codec: runs optional preprocessing/filtering and encodes a voice packet.

namespace
{
struct Bits
{
    u8* data;
    int bitCount;
    int bytePosition;
    int bitPosition;
    int owned;
    int overflow;
    int capacity;
};
struct Codec
{
    void** methods;
    int quality;
    int reserved;
    void*** encoder;
    void*** decoder;
    void* process;
    int version;
    Bits bits;
    byte tail[16];
};
extern "C" int g_PacketSizes_141306EC0[];
extern "C" int* g_FilterEnabled_141875E98;
extern "C" int* g_PreprocessEnabled_141875FD8;
extern "C" int* g_Suppression_141875D58;
extern "C" int g_VoiceVersion_14171A578;
extern "C" void FilterSamples_140365580(short*);
extern "C" int UpdateVoicePreprocessor(void*);
extern "C" void ProcessSamples_1411F4A50(void*, short*);
extern "C" double Log_141201FE0(double);
extern "C" double Floor_141201798(double);
extern "C" int abs(int);
extern "C" double fabs(double);
#pragma intrinsic(fabs)
extern "C" void*** g_Peak_141745818;
extern "C" void*** g_Transmit_1417465B8;
extern "C" int* g_SilenceFrames_141745B38;
extern "C" int* g_CheckSilence_141745EF8;
extern "C" float* g_Threshold_1417459F8;
extern "C" int g_SilentFrames_1696A9EE0;
extern "C" void FinishBits_1411DCAD0(Bits*);
}

// @decomp va=0x140364a40 symbol=EncodeVoicePacket status=cleaned name=EncodeVoicePacket subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool EncodeVoicePacket(Codec* self, short* input, u8* output)
{
    if (g_FilterEnabled_141875E98[27])
        FilterSamples_140365580(input);
    if (g_PreprocessEnabled_141875FD8[27])
    {
        if (self->version != g_VoiceVersion_14171A578)
            self->version = UpdateVoicePreprocessor(self->process);
        auto* state = static_cast<float*>(self->process);
        int gain = int(Floor_141201798(Log_141201FE0(state[69]) * 8.6858 + 0.5));
        reinterpret_cast<int*>(state)[13] = -abs(g_Suppression_141875D58[27] - gain);
        ProcessSamples_1411F4A50(self->process, input);
    }
    float samples[160];
    float peak = 0;
    auto* src = input;
    for (int i = 0; i < 160; ++i, ++src)
    {
        samples[i] = float(*src);
        float magnitude = float(fabs(samples[i]));
        if (magnitude > peak)
            peak = magnitude;
    }
    auto& bits = self->bits;
    bits.data[0] = 0;
    bits.bitCount = 0;
    bits.bytePosition = 0;
    bits.bitPosition = 0;
    bits.overflow = 0;
    reinterpret_cast<void(*)(void*, float)>((*g_Peak_141745818)[15])(g_Peak_141745818, peak);
    int frames = g_SilenceFrames_141745B38[27];
    if (frames > 0 && g_CheckSilence_141745EF8[27])
    {
        ++g_SilentFrames_1696A9EE0;
        if (peak > g_Threshold_1417459F8[26])
            g_SilentFrames_1696A9EE0 = 0;
        if (g_SilentFrames_1696A9EE0 > frames)
        {
            reinterpret_cast<void(*)(void*, int)>((*g_Transmit_1417465B8)[16])(g_Transmit_1417465B8, 0);
            return false;
        }
    }
    reinterpret_cast<void(*)(void*, int)>((*g_Transmit_1417465B8)[16])(g_Transmit_1417465B8, 1);
    reinterpret_cast<void(*)(void*, float*, Bits*)>((*self->encoder)[6])(self->encoder, samples, &bits);
    int bitPosition = bits.bitPosition;
    int limit = g_PacketSizes_141306EC0[self->quality];
    int bytePosition = bits.bytePosition;
    int count = bits.bitCount;
    FinishBits_1411DCAD0(&bits);
    bits.bitCount = count;
    bits.bitPosition = bitPosition;
    bits.bytePosition = bytePosition;
    int bytes = (count + 7) >> 3;
    bytes = limit <= bytes ? limit : bytes;
    for (int i = 0; i < bytes; ++i)
        output[i] = bits.data[i];
    return true;
}
} // namespace src_m1

// --- Merged from zqfr_preprocess.cpp ---
namespace src_m2 {
// Voice codec: updates voice preprocessor gain and noise-suppression settings.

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
} // namespace src_m2
