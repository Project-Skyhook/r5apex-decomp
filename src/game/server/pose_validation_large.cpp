// Server animating entity validated pose parameter getter and setter.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ServerOverlay
{
extern "C" void LoadModel_140B4F170(u8*);
struct ModelInfo
{
    virtual void Unknown() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelInfo* g_models_14D4EC360;

static FORCEINLINE u8* Header(u8* entity)
{
    if (!*reinterpret_cast<u64*>(entity + 0xfd8))
    {
        int model = *reinterpret_cast<short*>(entity + 0xde);
        if (g_models_14D4EC360->GetModel(model))
            LoadModel_140B4F170(entity);
    }
    u8* header = *reinterpret_cast<u8**>(entity + 0xfd8);
    return header && *reinterpret_cast<void**>(header + 8) ? header : nullptr;
}

struct Cache;
struct Methods { void* reserved[38]; u8* (*get)(Cache*, u8*, int); };
struct Cache { Methods* methods; };
extern "C" Cache* g_cache_14D40B328;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" u8* InitSequences_14033DA20(u8*, u8*);
extern "C" float GetPose_140CC6D30(u8*, int);
extern "C" float SetPose_140CC6BD0(u8*, u8*, int, float);

static FORCEINLINE u8* RequireModel(u8* entity)
{
    u8* header = Header(entity);
    if (!header)
        Error_1408DDB70("Entity has no model");
    u8* model = *reinterpret_cast<u8**>(header + 8);
    if (*reinterpret_cast<int*>(model + 0x158) && !*reinterpret_cast<void**>(header + 0x10))
    {
        int index = *reinterpret_cast<u16*>(model + 0x160);
        u8* group = g_cache_14D40B328->methods->get(g_cache_14D40B328, model, index);
        if (!InitSequences_14033DA20(header, group))
            Error_1408DDB70("Entity has no sequences");
    }
    return header;
}

static FORCEINLINE int PoseCount(u8* header)
{
    u8* group = *reinterpret_cast<u8**>(header + 0x10);
    if (!group)
    {
        u8* model = *reinterpret_cast<u8**>(header + 8);
        return model ? *reinterpret_cast<int*>(model + 0x134) : 0;
    }
    return *reinterpret_cast<int*>(group + 0x60);
}
}
using namespace ServerOverlay;

// @decomp va=0x140cc87a0 symbol=SetPoseParameterChecked_140CC87A0 status=cleaned name=SetPoseParameterChecked subsys=server_and_world
extern "C" DECOMP_NOINLINE float SetPoseParameterChecked_140CC87A0(u8* entity, int index, float value)
{
    u8* header = RequireModel(entity);
    if (index < 0 || index >= PoseCount(header) || index >= 12)
        Error_1408DDB70("Parameter index invalid.");
    return SetPose_140CC6BD0(entity, Header(entity), index, value);
}

// @decomp va=0x140cc8b50 symbol=GetPoseParameterChecked_140CC8B50 status=cleaned name=GetPoseParameterChecked subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetPoseParameterChecked_140CC8B50(u8* entity, int index)
{
    u8* header = RequireModel(entity);
    if (index < 0 || index >= PoseCount(header))
        Error_1408DDB70("Parameter index invalid.");
    return GetPose_140CC6D30(entity, index);
}
