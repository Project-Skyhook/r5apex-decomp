// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <float.h>
#include <xmmintrin.h>

namespace
{
struct Decoder
{
    struct Methods
    {
        void* reserved[5];
        void (*reset)(Decoder*);
    }* methods;
};
struct VoiceVar
{
    struct Methods
    {
        void* pad[15];
        void (*set)(VoiceVar*, float);
    }* methods;
    u8 reserved[0x60];
    float value;
};
struct VoiceChannel
{
    int channel;
    int queued;
    u64 cursor;
    u8 pad[0xac58];
    bool active;
    double lastPacket;
    float scale;
    Decoder* decoder;
    int samples;
    float target, rate;
    int state[3];
    float gain, left, right;
    int block, offset;
    u8 data[0x35d60];
    int sequence;
    u8 tail[0x18];
};
static_assert(sizeof(VoiceChannel) == 0x40a30, "Voice channel stride");
}
extern "C" VoiceChannel g_channels_16069FD40[2];
extern "C" bool g_Disabled_14B383396;
extern "C" CRITICAL_SECTION g_ChannelLock_16069FCF0;
extern "C" VoiceVar* g_gain_141745BD8;
extern "C" VoiceVar* g_rate_141745A98;
extern "C" VoiceVar* g_target_1417468B8;

// @decomp va=0x1402a2d90 symbol=AssignVoiceChannel status=cleaned name=AssignVoiceChannel subsys=engine_core
extern "C" DECOMP_NOINLINE int AssignVoiceChannel(int channel, float scale)
{
    if (g_Disabled_14B383396)
        return -2;

    int i = 0;
    int index = -1;
    for (VoiceChannel* p = g_channels_16069FD40; reinterpret_cast<ptrdiff_t>(p) < reinterpret_cast<ptrdiff_t>(g_channels_16069FD40 + 2); ++i, ++p)
    {
        if (p->channel == channel)
            return i;
        if (p->channel == -1 && p->decoder)
        {
            p->decoder->methods->reset(p->decoder);
            index = i;
            break;
        }
    }
    if (index == -1)
    {
        index = 0;
        if (g_channels_16069FD40[1].lastPacket < g_channels_16069FD40[0].lastPacket)
            index = 1;
    }

    VoiceChannel& voice = g_channels_16069FD40[index];
    voice.channel = channel;
    voice.active = false;
    voice.lastPacket = 0;
    voice.sequence = 0;
    EnterCriticalSection(&g_ChannelLock_16069FCF0);
    voice.cursor = 0;
    voice.queued = 0;
    LeaveCriticalSection(&g_ChannelLock_16069FCF0);

    voice.scale = scale;
    if (0.0f >= scale)
        voice.scale = FLT_EPSILON;

    float gain = _mm_cvtss_f32(_mm_move_ss(_mm_setzero_ps(), _mm_load_ss(&g_gain_141745BD8->value)));
    float rate = _mm_cvtss_f32(_mm_move_ss(_mm_setzero_ps(), _mm_load_ss(&g_rate_141745A98->value)));
    __m128 target = _mm_load_ss(&g_target_1417468B8->value);
    _mm_store_ss(&voice.target, target);
    voice.rate = rate;
    voice.gain = gain;
    voice.samples = 128;
    voice.state[0] = 0;
    voice.state[1] = 0;
    voice.state[2] = 0;
    voice.left = 1.0f;
    voice.right = 1.0f;
    voice.block = 128;
    voice.offset = 0;
    return index;
}
