#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Key
{
    float time;
    u8 pad[0x28];
    int index;
    u8 rest[0x14];
};
struct Sample
{
    float data[9];
};
struct Track
{
    u8 reserved[0x308];
    Key* keys;
    Sample* samples;
    int count;
};
}

// @decomp va=0x140cbf000 size=390 symbol=FindNearestKey_140CBF000 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Key* FindNearestKey_140CBF000(Track* self, float time, int& current, Sample*& sample, Key*& other, float& blend)
{
    if (self->count == 1)
    {
        Key* first = self->keys;
        sample = self->samples + first->index;
        other = first;
        blend = 0;
        return first;
    }

    int index = current;
    time += self->keys[0].time + 0.001f;
    while (index > 0 && time < self->keys[index].time)
        --index;
    while (index < self->count - 2 && time >= self->keys[index + 1].time)
        ++index;
    current = index;

    Key* leftInput = self->keys + index;
    const u64 leftBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(leftInput)));
    Key* left = reinterpret_cast<Key*>(leftBits);
    Key* right = self->keys + (index + 1);
    float before = time - left->time;
    float after = right->time - time;
    if (after > before)
    {
        sample = self->samples + left->index;
        other = right;
        blend = before / (after + before);
        return left;
    }
    sample = self->samples + right->index;
    other = left;
    blend = after / (after + before);
    return right;
}
