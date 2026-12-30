#include "tier0/platform.h"

namespace
{
struct Model
{
    byte pad[0x134];
    int poseCount;
};

struct VirtualModel
{
    byte pad[0x60];
    int poseCount;
};

struct Studio
{
    void* methods;
    Model* model;
    VirtualModel* group;
};

struct Pose
{
    int nameOffset;
    int flags;
    float start, end;
};
extern "C" Pose* ModelData_ResolveEntry(Studio*, int);
}

// @decomp va=0x1401d4920 symbol=SamplePose_1401D4920 status=cleaned name=SamplePose subsys=engine_core
extern "C" DECOMP_NOINLINE float SamplePose_1401D4920(Studio* studio, int index, float value)
{
    if (index < 0)
        goto invalid;

    int count;
    if (!studio->group)
        count = studio->model ? studio->model->poseCount : 0;
    else
        count = studio->group->poseCount;
    if (index >= count)
        goto invalid;

    {
        Pose* pose = ModelData_ResolveEntry(studio, index);
        return (pose->end - pose->start) * value + pose->start;
    }

invalid:
    return 0.f;
}
