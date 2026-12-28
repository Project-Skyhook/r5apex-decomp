#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD and RUI pure leaf helpers (zero internal calls)
// ---------------------------------------------------------------------------

struct HudWavHeader
{
    u32 riff;        // +0x00 'RIFF'
    u32 fileSize;    // +0x04
    u32 wave;        // +0x08 'WAVE'
    u32 fmt;         // +0x0c 'fmt '
    u32 fmtSize;     // +0x10 16
    u16 audioFormat; // +0x14 1
    u16 numChannels; // +0x16 2
    u32 sampleRate;  // +0x18
    u32 byteRate;    // +0x1c
    u16 blockAlign;  // +0x20 4
    u16 bitsPerSamp; // +0x22 16
    u32 data;        // +0x24 'data'
    u32 dataSize;    // +0x28
};

struct HudRateCVar
{
    u8  pad_00[0x6c];
    u32 m_nValue; // +0x6c
};

struct HudParamArr
{
    u8    pad_0000[0x14a4];
    float m_flA[5];  // +0x14a4
    u8    m_bA[5];   // +0x14b8
    u8    pad_14bd[3];
    float m_flB[5];  // +0x14c0
    u8    m_bB[5];   // +0x14d4
};

extern "C"
{
    extern HudRateCVar* g_pHudSampleRate;
    extern const char g_szHudBoundsErrA[];
    extern const char g_szHudBoundsErrB[];
    void HudLeaf_Warn(const char* fmt, ...);
}

extern "C" {

// @decomp va=0x140952c90 symbol=HudWav_InitHeader status=cleaned name=HudWav_InitHeader subsys=hud_and_rui
void HudWav_InitHeader(HudWavHeader* pHdr, u32 unused, u32 dataSize)
{
    pHdr->riff = 0x46464952u;
    pHdr->fmtSize = 16;
    pHdr->wave = 0x45564157u;
    pHdr->fmt = 0x20746d66u;
    pHdr->audioFormat = 1;
    pHdr->numChannels = 2;
    u32 rate = g_pHudSampleRate->m_nValue;
    pHdr->blockAlign = 4;
    pHdr->bitsPerSamp = 16;
    if (rate == 0)
        rate = 44100;
    pHdr->data = 0x61746164u;
    pHdr->sampleRate = rate;
    pHdr->byteRate = (rate * 32) / 8;
    pHdr->dataSize = dataSize;
}

} // extern "C"
