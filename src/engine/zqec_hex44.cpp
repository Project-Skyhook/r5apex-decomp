// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

extern "C" float Floor_141201848(float);

static FORCEINLINE unsigned Noise(u64 key)
{
    unsigned hash = _rotl(unsigned(key) * 0xcc9e2d51u, 15) * 0x1b873593u;
    hash = _rotl(hash, 13) * 5 + 0xe6546b64u;
    hash ^= _rotl(unsigned(key >> 32) * 0xcc9e2d51u, 15) * 0x1b873593u;
    hash = _rotl(hash, 13) * 5 + 0xe6546b64u;
    hash ^= 8;
    hash ^= hash >> 16;
    hash *= 0x85ebca6bu;
    hash ^= hash >> 13;
    hash *= 0xc2b2ae35u;
    return (hash ^ (hash >> 16)) & 1023;
}

namespace
{
struct HexCell { float center[2]; };

static FORCEINLINE float CellEdge(const float* point, float time, HexCell& cell)
{
    float zoom = time * 0.25f + 0.1f;
    float x = (point[0] - 13.f) * zoom + 0.33f;
    float y = ((point[1] - time * 16.f) * zoom - 0.25f) * 1.1547005f;
    x -= y * 0.5f;
    int a = int(Floor_141201848(x));
    int b = int(Floor_141201848(y));
    x -= a;
    y -= b;

    float edge;
    switch (((a - b) % 3 + 3) % 3)
    {
    case 0:
        edge = x + y;
        if (edge > 1.f)
        {
            ++a;
            ++b;
            edge = 2.f - edge;
        }
        break;
    case 1:
        ++b;
        edge = x + y < 1.f ? 1.f - y : x;
        break;
    case 2:
        ++a;
        edge = x + y < 1.f ? 1.f - x : y;
        break;
    default:
        return 0.f;
    }
    cell.center[0] = a + 0.5f * b;
    cell.center[1] = 0.8660254f * b;
    return edge;
}
}

// @decomp va=0x1402b3cb0 symbol=ChromaHex_1402B3CB0 status=cleaned name=sub_1402b3cb0 subsys=engine_core
extern "C" float ChromaHex_1402B3CB0(const float* point, float time)
{
    HexCell cell;
    float edge = CellEdge(point, time, cell);
    u64 key;
    memcpy(&key, cell.center, sizeof(key));
    float progress = time * 1.15f - Noise(key) * (0.15f / 1024.f);
    progress = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(progress), _mm_setzero_ps()), _mm_set_ss(1.f)));
    float size;
    if (progress < 0.15f)
        size = progress / 0.15f;
    else if (progress < 0.65f)
        size = 1.f - ((progress - 0.15f) * 2.f) * 0.25f;
    else
        size = (1.f - progress) * 0.75f / 0.35f;
    return edge < size * 0.85f ? 1.f : 0.f;
}
