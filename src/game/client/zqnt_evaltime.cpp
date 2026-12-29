// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Timeline
{
    byte pad0[0x370];
    float start, middle, end, cycle;
    int low;
    byte pad1[4];
    int mid;
    byte pad2[4];
    int high;
    byte pad3[0xa7c-0x394];
    float altStart, altMiddle, altEnd;
    int altLow;
    int pad4;
    int altMid;
    byte pad5[0xf80-0xa94];
    int wraps;
};
struct Player
{
    byte pad[0x12e8];
    Timeline timeline;
};
}

// @decomp va=0x1408a2fe0 symbol=EvaluateTimeline_1408A2FE0 status=cleaned name=EvaluateTimeline subsys=client_entities
extern "C" float EvaluateTimeline_1408A2FE0(int mode, void*, Player* player, const Timeline* timeline, float position)
{
    if (!player)
        return 1.0f;
    if (!timeline)
        timeline = &player->timeline;

    int low = -1, mid = -1, high = -1;
    float start = -1.0f;
    float middle = start;
    float end = start;
    if (mode == 2)
    {
        low = timeline->altLow;
        end = timeline->altEnd;
        mid = timeline->altMid;
        start = timeline->altStart;
        middle = timeline->altMiddle;
        high = static_cast<int>(end);
    }
    if (low < 0)
        low = timeline->low;
    if (mid < 0)
        mid = timeline->mid;
    if (high < 0)
        high = timeline->high;
    if (start < 0.0f)
        start = timeline->start;
    if (middle < 0.0f)
        middle = timeline->middle;
    if (end < 0.0f)
        end = timeline->end;

    const float cycle = timeline->cycle;
    if (!timeline->wraps)
    {
        if (position <= start)
            goto finish;
        if (position >= middle)
        {
            if (high >= 0 && !(end < 0.0f))
            {
                if (position >= end)
                    low = high;
                else
                    low = static_cast<int>((position - middle) / (end - middle) * (high - mid) + mid);
            }
            else
                low = mid;
        }
        else
            low = static_cast<int>((position - start) / (middle - start) * (mid - low) + low);
        goto finish;
    }

    if (position <= start)
        goto finish;
    if (position >= middle)
    {
        if (end < 0.0f)
            low = mid;
        else if (position > end)
            low = high;
        else
            low = static_cast<int>((mid - high) * cycle / (position - middle + cycle)) + high;
    }
    else
        low = static_cast<int>((low - mid) * cycle / (position - start + cycle)) + mid;
finish:
    return static_cast<float>(low);
}
