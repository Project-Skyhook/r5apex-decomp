// Source Engine filesystem/audio: VoiceCodec_Frame::Decompress decodes compressed voice frames.
#include "tier0/platform.h"
struct FrameDecoder
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void DecodeFrame(const byte*, byte*) = 0;
};

struct VoiceFrames
{
    byte pad[0x810];
    FrameDecoder* decoder;
    int rawBytes, samples, compressedBytes;
};

// @decomp va=0x1403643a0 symbol=VoiceCodec_Decompress_1403643A0 status=cleaned name=VoiceCodec_Frame::Decompress subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int VoiceCodec_Decompress_1403643A0(VoiceFrames* self, const byte* input, int length, byte* output, int capacity)
{
    if (!self->decoder)
        return 0;
    int written = 0;
    int consumed = 0;
    while (length - consumed >= self->compressedBytes && capacity - written >= self->rawBytes)
    {
        self->decoder->DecodeFrame(input + consumed, output + written);
        consumed += self->compressedBytes;
        written += self->rawBytes;
    }
    return written / 2;
}
