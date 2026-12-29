// Server CBaseAnimating sequence event, pose parameter, and movement queries.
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

struct Vector { float x, y, z; };
struct AnimEvent
{
    int id;
    u8 reserved[12];
    float cycle;
    int reserved2;
    int flags;
    u8 reserved3[12];
};
extern "C" int GetEvent_140B41750(u8*, int, AnimEvent*, float, float, int);
extern "C" bool SequencesAvailable_14033D9C0(u8*);
extern "C" float GetPoseValue_1401D4920(u8*, int, float);
extern "C" Vector g_zero_167215060;
extern "C" void GetMovement_1401D6C80(u8*, int, float, float, float*, Vector*, Vector*);
}
using namespace ServerOverlay;

// @decomp va=0x140cc5a90 symbol=FindSequenceEventCycle_140CC5A90 status=cleaned name=FindSequenceEventCycle subsys=server_and_world
extern "C" DECOMP_NOINLINE float FindSequenceEventCycle_140CC5A90(u8* entity, int sequence, int event, float fallback)
{
    u8* header = Header(entity);
    if (header)
    {
        AnimEvent current;
        int cursor = 0;
        int id;
        do
        {
            cursor = GetEvent_140B41750(header, sequence, &current, 0.0f, 1.0f, cursor);
            if (!cursor)
                return fallback;
            id = current.flags & 0x400 ? *reinterpret_cast<u16*>(reinterpret_cast<u8*>(&current) + 2) : current.id;
        } while (id != event);
        return current.cycle;
    }
    return fallback;
}

// @decomp va=0x140cc6d30 symbol=GetPoseParameter_140CC6D30 status=cleaned name=GetPoseParameter subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetPoseParameter_140CC6D30(u8* entity, int index)
{
    u8* header = Header(entity);
    if (header && SequencesAvailable_14033D9C0(header) && index >= 0)
        return GetPoseValue_1401D4920(header, index, reinterpret_cast<float*>(entity + 0xd08)[index]);
    return 0.0f;
}

// @decomp va=0x140cc7f40 symbol=GetSequenceMovement_140CC7F40 status=cleaned name=GetSequenceMovement subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* GetSequenceMovement_140CC7F40(u8* entity, Vector* result, int sequence, float start, float end)
{
    *result = g_zero_167215060;
    u8* header = Header(entity);
    if (header)
    {
        Vector angles;
        GetMovement_1401D6C80(header, sequence, start, end, reinterpret_cast<float*>(entity + 0xd08), result, &angles);
    }
    return result;
}
