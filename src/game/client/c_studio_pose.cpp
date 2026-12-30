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
    const char* Name() const
    {
        return reinterpret_cast<const char*>(this) + nameOffset;
    }
};
extern "C" Pose* ModelData_ResolveEntry(Studio*, int);
extern "C" int Compare_140466D30(const char*, const char*);
}

// @decomp va=0x1405fa2b0 symbol=LookupPose_1405FA2B0 status=cleaned name=LookupPoseParameter subsys=client_entities
extern "C" DECOMP_NOINLINE int LookupPose_1405FA2B0(void*, Studio* studio, const char* name)
{
    if (!studio)
        return -1;
    int count;
    if (!studio->group)
    {
        if (!studio->model)
            goto missing;
        count = studio->model->poseCount;
    }
    else
        count = studio->group->poseCount;
    for (int i = 0; i < count; ++i)
    {
        Pose* pose = ModelData_ResolveEntry(studio, i);
        if (!Compare_140466D30(pose->Name(), name))
            return i;
    }
missing:
    return -1;
}
