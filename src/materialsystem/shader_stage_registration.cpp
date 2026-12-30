#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct alignas(16) State
{
    __m128 data[2];
};
struct Source
{
    State state;
    u32 flags;
    u16 slot, index;
    byte reserved[16];
    u64 key;
    void* shaders[6];
    u32 sizes[6];
};
struct Record
{
    u64 key;
    u16 state;
    u16 flags;
    u16 shaders[6];
    u32 sizes[6];
};
struct Registry
{
    byte reserved[0x3400];
    u64 dirty[256];
    byte pad[0xd4d40 - 0x3c00];
    void* slots[65536];
};
extern "C" Registry g_Registry_163F153C0;
extern "C" byte g_Lock_163FE9040[];
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" u16 FindState_140400F90(Source*, bool*);
extern "C" void CreateState_14041A230(const State*, bool);
extern "C" void CreateStage_14041A7B0(u16, bool);
extern "C" void* CreateSlot_14041A870(u64);
extern "C" u16 LoadShader_140417B30(void*, int, u32);
extern "C" short RegisterRecord_1404013A0(const Record*);
}

// @decomp va=0x14041a990 symbol=RegisterShaderStages status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE short RegisterShaderStages(Source* source, int mode)
{
    union { State desc; Record record; };
    bool create;
    u16 state = FindState_140400F90(source, &create);
    if (create)
    {
        desc = source->state;
        CreateState_14041A230(&desc, true);
        CreateStage_14041A7B0(source->index, true);
        if (!g_Registry_163F153C0.slots[source->slot])
            g_Registry_163F153C0.slots[source->slot] = CreateSlot_14041A870(source->slot);
        ReleaseSRWLockExclusive(g_Lock_163FE9040);
    }
    record.key = source->key;
    record.state = state;
    record.flags = 0;
    for (u32 i = 0; i < 6; ++i)
    {
        void* shader = source->shaders[i];
        u32 size = source->sizes[i];
        record.sizes[i] = size;
        record.shaders[i] = 0xffff;
        if (shader)
            record.shaders[i] = LoadShader_140417B30(shader, i, size);
    }
    short index = RegisterRecord_1404013A0(&record);
    if (mode == 1)
    {
        const u32 bit = u32(index);
        g_Registry_163F153C0.dirty[bit >> 6] |= 1ull << (bit & 63);
    }
    return index;
}
