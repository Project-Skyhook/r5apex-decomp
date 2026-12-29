// Voice codec: runs optional preprocessing/filtering and encodes a voice packet.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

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
