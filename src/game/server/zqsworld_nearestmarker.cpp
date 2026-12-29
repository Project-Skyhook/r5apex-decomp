// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace FindNearestMarker
{
struct Point { float x, y, z; };
struct Marker { Point location; byte tail[8]; };
struct Entity
{
    void** methods;
    byte pad[0x230 - 8];
    unsigned poseFlags;
    byte beforeOrigin[0x450 - 0x234];
    Point origin;
    byte beforeFlags[0x5bfc - 0x45c];
    unsigned flags;
};
struct Task
{
    void* unknown;
    Entity* entity;
    byte pad[0x4f8 - 16];
    int index;
    byte beforeTime[0x52c - 0x4fc];
    float lastTime;
};
struct Time { byte pad[0x10]; float current; };
struct Candidate { int index; float distance; };
extern "C" Marker markers_1427C4074[];
extern "C" int markerCount_1427C41B0;
extern "C" Time* globals_14D4EC368;
extern "C" void UpdateTransform_140D00790(Entity*);
}
using namespace FindNearestMarker;

// @decomp va=0x140ca2ed0 symbol=RefreshNearestMarker_140CA2ED0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void RefreshNearestMarker_140CA2ED0(Task* task, float distance)
{
    Entity* entity = task->entity;
    if (!(entity->flags & 0x100))
        return;
    float now = globals_14D4EC368->current;
    if (!(now - task->lastTime > 0.55f))
        return;
    int size = 0;
    task->lastTime = now;
    if (static_cast<byte>(entity->poseFlags >> 11) & 1)
        UpdateTransform_140D00790(entity);
    int count = markerCount_1427C41B0;
    Candidate candidates[16];
    int i = 0;
    long long wide;
    if (count > 0)
    {
        float px = entity->origin.x;
        float py = entity->origin.y;
        float pz = entity->origin.z;
        wide = 0;
        const Marker* marker = markers_1427C4074;
        float maxDistance = distance * distance;
        for (; i < count; ++i, ++marker)
        {
            auto& point = static_cast<const volatile Point&>(marker->location);
            float x = point.x;
            float y = point.y;
            x -= px;
            float z = point.z;
            y -= py;
            z -= pz;
            _ReadBarrier();
            float d2 = x * x;
            d2 += y * y;
            d2 += z * z;
            if (d2 > maxDistance)
                continue;
            long long pos = 0;
            const long long n = wide;
            for (; pos < n; ++pos)
            {
                if (candidates[pos].distance > d2)
                    break;
            }
            for (long long dst = n; dst > pos; --dst)
                candidates[dst] = candidates[dst - 1];
            ++size;
            ++wide;
            candidates[pos].distance = d2;
            candidates[pos].index = i;
        }
    }
    for (long long i = 0; i < size; ++i)
    {
        int index = candidates[i].index;
        wide = 0;
        const Marker* marker = &markers_1427C4074[index];
        Entity* owner = task->entity;
        if (!reinterpret_cast<bool (*)(Entity*, const Marker*)>(owner->methods[0x998 / 8])(owner, marker))
            continue;
        owner = task->entity;
        if (reinterpret_cast<bool (*)(Entity*, const Marker*, int, void*)>(owner->methods[0x508 / 8])(owner, marker, 0x84081, nullptr))
        {
            task->index = index;
            return;
        }
    }
}
