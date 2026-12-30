// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct ClientGlobals
{
    uint8_t pad_0000[0x10];
    union
    {
        float curtime;
        int32_t tickcount;
    };              // 0x10
    uint8_t pad_0014[0x1c];
    float interval; // 0x30
};

struct ClientTimer
{
    uint8_t pad_0000[0x25d0];
    float m_limit;       // 0x25d0
    uint8_t pad_25d4[0x19c];
    void (*m_fn)(void*, void*); // 0x2770
    int32_t m_off;       // 0x2778
    uint8_t pad_277c[0xc];
    float m_time;        // 0x2788
};

struct TimerUpdate
{
    uint8_t pad_0000[0x30];
    float m_frac; // 0x30
};
}

extern "C" ClientGlobals* gpGlobals_Client_14171F448;
extern "C" float g_Threshold_1693EDBF8;

// @decomp va=0x1409ebf10 size=104 symbol=Client_UpdateTimer_1409EBF10 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_UpdateTimer_1409EBF10(ClientTimer* __restrict self, void* context, const TimerUpdate* __restrict arg)
{
    float t = gpGlobals_Client_14171F448->curtime - (1.0f - arg->m_frac) * gpGlobals_Client_14171F448->interval;
    if (t <= g_Threshold_1693EDBF8)
    {
        self->m_time = -1.0f;
        self->m_fn(reinterpret_cast<uint8_t*>(self) + self->m_off, context);
    }
    else if (self->m_limit > self->m_time)
    {
        self->m_time = t;
    }
}
