// Voice codec: implements DestroyVoiceCodec, DecodeVoicePacket.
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
    void* reserved2;
    Bits bits;
    byte tail[16];
};
struct Filter
{
    int mode;
    byte pad[44];
    double step;
    double gain;
    double factor;
    byte tail[16];
};
extern "C" void* memset(void*, int, u64);
extern "C" void* g_VoiceMethods_141354410[];
extern "C" void* g_BaseVoiceMethods_1413543D8[];
extern "C" void FreeProcess_1411F71A0(void*);
extern "C" Filter* g_FirstFilter_1635975F8;
extern "C" Filter* g_SecondFilter_1635A3A88;
extern "C" Filter* g_ThirdFilter_1635A3A80;
extern "C" void InitVoiceFilter_140364FA0(Filter*);
extern "C" void*** g_MemAlloc_14D40B538;
extern "C" void*** CreateGlobalMemAlloc();
extern "C" void DeleteCodec_14117FCF0(void*, u64);
extern "C" int g_PacketSizes_141306EC0[];
extern "C" void* GetStdStream_1411AC5A8(int);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" u8* ResizeVoicePacket_140461330(u8*, u64);

__forceinline void ResetFilter(Filter* filter)
{
    memset(filter, 0, sizeof(*filter));
    filter->mode = 1;
    filter->gain = 1.0;
    filter->step = 0.0009070294784580499;
    filter->factor = 1.0;
    InitVoiceFilter_140364FA0(filter);
}
}

// @decomp va=0x140364510 symbol=DestroyVoiceCodec status=cleaned name=DestroyVoiceCodec subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Codec* DestroyVoiceCodec(Codec* self, unsigned flags)
{
    self->methods = g_VoiceMethods_141354410;
    if (self->encoder)
    {
        reinterpret_cast<void(*)(void*)>((*self->encoder)[5])(self->encoder);
        self->encoder = nullptr;
    }
    if (self->decoder)
    {
        reinterpret_cast<void(*)(void*)>((*self->decoder)[8])(self->decoder);
        self->decoder = nullptr;
    }
    if (self->process)
    {
        FreeProcess_1411F71A0(self->process);
        self->process = nullptr;
    }
    ResetFilter(g_FirstFilter_1635975F8);
    ResetFilter(g_SecondFilter_1635A3A88);
    ResetFilter(g_ThirdFilter_1635A3A80);
    if (self->bits.owned)
    {
        auto* data = self->bits.data;
        if (!g_MemAlloc_14D40B538)
            g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
        reinterpret_cast<void(*)(void*, void*)>((*g_MemAlloc_14D40B538)[5])(g_MemAlloc_14D40B538, data);
    }
    self->methods = g_BaseVoiceMethods_1413543D8;
    if (flags & 1)
        DeleteCodec_14117FCF0(self, sizeof(*self));
    return self;
}

// @decomp va=0x140364da0 symbol=DecodeVoicePacket status=cleaned name=DecodeVoicePacket subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DecodeVoicePacket(Codec* self, const u8* input, short* output)
{
    auto& bits = self->bits;
    int size = g_PacketSizes_141306EC0[self->quality];
    if (size > bits.capacity)
    {
        PrintStream_1401DBCB0(GetStdStream_1411AC5A8(2), "notification: %s\n", "Packet is larger than allocated buffer");
        if (bits.owned)
        {
            if (auto* resized = ResizeVoicePacket_140461330(bits.data, size))
            {
                bits.capacity = size;
                bits.data = resized;
            }
            else
            {
                size = bits.capacity;
                PrintStream_1401DBCB0(GetStdStream_1411AC5A8(2), "warning: %s\n", "Could not resize input buffer: truncating input");
            }
        }
        else
        {
            PrintStream_1401DBCB0(GetStdStream_1411AC5A8(2), "warning: %s\n", "Do not own input buffer: truncating oversize input");
            size = bits.capacity;
        }
    }
    for (int i = 0; i < size; ++i)
        bits.data[i] = input[i];
    bits.bytePosition = 0;
    bits.bitPosition = 0;
    bits.bitCount = size * 8;
    bits.overflow = 0;
    float samples[160];
    reinterpret_cast<void(*)(void*, Bits*, float*)>((*self->decoder)[9])(self->decoder, &bits, samples);
    for (int i = 0; i < 160; ++i)
        output[i] = short(samples[i]);
}

