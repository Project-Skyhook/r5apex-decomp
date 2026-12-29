// Voice codec: compresses PCM audio frames into an encoded output buffer.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Codec
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Encode(const short* samples, byte* output);
};

struct Encoder
{
    void* vtable;
    short samples[1024];
    int buffered;
    Codec* codec;
    int reserved;
    int frameSize;
    int frameBytes;
};

#define Minimum(a, b) ((a) < (b) ? (a) : (b))
}

// @decomp va=0x140364200 symbol=EncodeAudioFrames_140364200 status=cleaned name=VoiceCodec_Frame::Compress subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int EncodeAudioFrames_140364200(Encoder* encoder, const short* input, int count, byte* output, int capacity)
{
    if (!encoder->codec)
        return 0;

    int written = 0;
    while (encoder->buffered + count >= encoder->frameSize)
    {
        if (capacity - written < encoder->frameBytes)
            break;

        short frame[1024];
        memcpy(frame, encoder->samples, 2 * encoder->buffered);
        int remaining = encoder->frameSize - encoder->buffered;
        memcpy(frame + encoder->buffered, input, 2 * remaining);
        count += encoder->buffered - encoder->frameSize;
        input += remaining;
        encoder->buffered = 0;
        if (encoder->codec->Encode(frame, output + written))
            written += encoder->frameBytes;
    }

    int tail = Minimum(count, Minimum(encoder->frameSize - encoder->buffered, encoder->frameSize));
    if (tail)
    {
        memcpy(encoder->samples + encoder->buffered, input + (count - tail), 2 * tail);
        encoder->buffered += tail;
    }
    return written;
}

