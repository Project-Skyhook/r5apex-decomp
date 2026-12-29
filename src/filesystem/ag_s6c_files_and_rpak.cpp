// Source Engine: Voice codec frame initializer.
#include "tier0/platform.h"

struct VoiceCodecObj
{
    u8 pad00[0x810];
    void* frameCodec; // +0x810
    s32 frameBytes;   // +0x818
    s32 halfBytes;    // +0x81c
    s32 quality;      // +0x820
};

// @decomp va=0x140364180 symbol=VoiceCodec_Frame_Init status=cleaned name=VoiceCodec_Frame::Init subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool VoiceCodec_Frame_Init(VoiceCodecObj* self, s32 sampleRate, s32 quality)
{
    void* codec = self->frameCodec;
    if (codec && ((bool (*)(void*, s32, s32, s32*, s32*))(*(void***)codec)[0x08 / 8])(
            codec, sampleRate, quality, &self->frameBytes, &self->quality))
    {
        self->halfBytes = self->frameBytes >> 1;
        return true;
    }
    if (self->frameCodec)
        ((void (*)(void*))(*(void***)self->frameCodec)[0x10 / 8])(self->frameCodec);
    self->frameCodec = nullptr;
    return false;
}
