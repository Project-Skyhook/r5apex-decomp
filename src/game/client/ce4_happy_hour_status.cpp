// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: GetHappyHourStatus.
// ---------------------------------------------------------------------------

namespace
{
struct Engine
{
    struct Methods
    {
        void* reservedBeforeLocalize[0xa18 / 8];
        bool (*Localize)(Engine*, const char*, const char* const*, int, char*, int, void*);
        void* reservedBeforeTimes[(0xcc8 - 0xa20) / 8];
        float (*GetHappyHourStart)(Engine*);
        float (*GetHappyHourEnd)(Engine*);
    }* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" char g_HappyHourStatus_16A2CAD20[256];
extern "C" const char g_EmptyString_141324120[];
extern "C" double Plat_FloatTime_140466C00();
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);

FORCEINLINE int RoundToInt(float value)
{
    return _mm_cvtss_si32(_mm_set_ss(value));
}
}

// @decomp va=0x14078c480 symbol=GetHappyHourStatus_14078C480 status=cleaned name=GetHappyHourStatus subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetHappyHourStatus_14078C480()
{
    auto* engine = g_Engine_14D415040;
    const int startSeconds = static_cast<int>(engine->methods->GetHappyHourStart(engine));
    engine = g_Engine_14D415040;
    const int endSeconds = static_cast<int>(engine->methods->GetHappyHourEnd(engine));
    const float startTime = static_cast<float>(startSeconds);
    const float now = static_cast<float>(Plat_FloatTime_140466C00());
    const char* key;
    int units;
    if (now > startTime)
    {
        const float remaining = static_cast<float>(endSeconds) - now;
        const int minutes = RoundToInt(remaining / 60.0f);
        const int hours = RoundToInt(remaining / 3600.0f);
        if (hours > 1)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_ENDINGIN_HOURS";
            units = hours;
        }
        else if (minutes > 90)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_ENDINGIN_HOURS";
            units = 2;
        }
        else if (remaining > 90.0f)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_ENDINGIN_MINS";
            units = minutes;
        }
        else
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_ENDINGIN_SECS";
            units = RoundToInt(remaining);
        }
    }
    else
    {
        const float remaining = startTime - now;
        const int minutes = RoundToInt(remaining / 60.0f);
        const int hours = RoundToInt(remaining / 3600.0f);
        if (hours > 1)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_STARTINGIN_HOURS";
            units = hours;
        }
        else if (minutes > 90)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_STARTINGIN_HOURS";
            units = 2;
        }
        else if (remaining > 90.0f)
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_STARTINGIN_MINS";
            units = minutes;
        }
        else
        {
            key = "#COMMUNITY_HAPPYHOUR_STATUS_STARTINGIN_SECS";
            units = RoundToInt(remaining);
        }
    }

    if (units < 0)
        return g_EmptyString_141324120;

    char amount[32];
    Format_14047CBE0(amount, sizeof(amount), "%i", units);
    const char* argument = amount;
    engine = g_Engine_14D415040;
    if (engine->methods->Localize(engine, key, &argument, 1,
        g_HappyHourStatus_16A2CAD20, sizeof(g_HappyHourStatus_16A2CAD20), nullptr))
    {
        return g_HappyHourStatus_16A2CAD20;
    }
    return g_EmptyString_141324120;
}
