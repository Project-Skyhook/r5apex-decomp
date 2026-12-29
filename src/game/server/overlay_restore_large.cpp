// Server CBaseAnimatingOverlay save-restore helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerOverlay
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}



struct Layer
{
    u8 active;
    int state;
    int layerIndex, sequence;
    float value;
    int flags;
    int index;
    int low, high;
    int reserved;
    u8* owner;
};
static_assert(sizeof(Layer) == 0x30, "Layer layout");
extern "C" void InitLayer_140B424B0(Layer*, int, u8*);
extern "C" void SetOrder_140B43B40(u8*, int, int);
extern "C" u8* g_debug_1423A56B8;
extern "C" void RemoveLayer_140CCEE70(u8*, int);
extern "C" void BaseRestore_140CC5200(u8*);
extern "C" void LoadModel_140B4F170(u8*);
struct ModelInfo
{
    virtual void Unknown() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelInfo* g_models_14D4EC360;

static FORCEINLINE bool ValidSequence(u8* header, int sequence)
{
    if (sequence < 0)
        return false;
    u8* model = *reinterpret_cast<u8**>(header + 8);
    u8* group = *reinterpret_cast<u8**>(header + 0x10);
    if (!group)
        return sequence < *reinterpret_cast<int*>(model + 0xc0);
    if (sequence >= *reinterpret_cast<int*>(group + 0x20))
        return false;
    u8* records = *reinterpret_cast<u8**>(group + 8);
    return *reinterpret_cast<void**>(records + size_t(sequence) * 24 + 8) != nullptr;
}
}
using namespace ServerOverlay;

// @decomp va=0x140ccdf50 symbol=BaseAnimatingOverlay_Restore_140CCDF50 status=cleaned name=BaseAnimatingOverlay_Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void BaseAnimatingOverlay_Restore_140CCDF50(u8* entity)
{
    if (*reinterpret_cast<int*>(g_debug_1423A56B8 + 0x6c))
    {
        using Update = void (*)(u8*);
        (*reinterpret_cast<Update**>(entity))[0x230 / 8](entity);
    }
    int& count = *reinterpret_cast<int*>(entity + 0x11f0);
    for (int i = 0; i < count; ++i)
    {
        Layer* layers = reinterpret_cast<Layer*>(entity + 0x11f8);
        int index = i != -1 ? i : 0;
        NetworkStateChanged(reinterpret_cast<u8*>(layers) - 0x11f8);
        InitLayer_140B424B0(&layers[index], i, entity);
        if (!entity[0x13b5 + i] || reinterpret_cast<int*>(entity + 0x13e4)[i] <= 0)
            SetOrder_140B43B40(entity, i, 9);
    }
    int i = 0;
    if (count > 0)
    {
        for (s64 k = 0; i < count; ++i, ++k)
        {
            Layer* layers = reinterpret_cast<Layer*>(entity + 0x11f8);
            if (entity[0x13b5 + k] && (layers[k != -1 ? k : 0].state & 8))
            {
                RemoveLayer_140CCEE70(entity, i);
                continue;
            }
            if (!*reinterpret_cast<u64*>(entity + 0xfd8) &&
                g_models_14D4EC360->GetModel(*reinterpret_cast<short*>(entity + 0xde)))
                LoadModel_140B4F170(entity);
            u8* header = *reinterpret_cast<u8**>(entity + 0xfd8);
            if (header && *reinterpret_cast<void**>(header + 8) && !ValidSequence(header, reinterpret_cast<int*>(entity + 0x13e4)[k]))
                RemoveLayer_140CCEE70(entity, i);
        }
    }
    BaseRestore_140CC5200(entity);
}
