// Source Engine: Samples a studio animation sequence into pose position and rotation buffers.
#include "tier0/platform.h"

namespace
{
struct Sequence
{
    u8 data[0xd0];
};
struct Header
{
    u8 pad[0xc0];
    int count;
    int offset;
};
struct Record
{
    u64 id;
    Sequence* sequence;
    u64 reserved;
};
struct Groups
{
    void* methods;
    Record* records;
};
struct Studio
{
    void* methods;
    Header* header;
    Groups* groups;
};
}

extern "C" __declspec(noalias) int Select_1401D44B0(Studio*, const float*, Sequence*, int, int, float*);
extern "C" void* GetAnimation_1401C8AD0(Studio*, int, int, int);
extern "C" bool Sample_1401D6180(void*, float, void*, void*);

// @decomp va=0x1401d6410 symbol=Studio_SampleSequence status=cleaned name=Studio_SampleSequence subsys=engine_core
extern "C" DECOMP_NOINLINE bool Studio_SampleSequence(Studio* studio, int index, float cycle, const float* pose, void* position, void* rotation)
{
    float x = 0.0f;
    float y = 0.0f;
    Sequence* sequence;
    if (!studio->groups)
    {
        Header* header = studio->header;
        int valid = u32(index) < u32(header->count) ? index : 0;
        u8* base = reinterpret_cast<u8*>(header);
        sequence = reinterpret_cast<Sequence*>(base + header->offset) + valid;
    }
    else
        sequence = studio->groups->records[index].sequence;
    int a = Select_1401D44B0(studio, pose, sequence, index, 0, &x);
    int b = Select_1401D44B0(studio, pose, sequence, index, 1, &y);
    void* anim = GetAnimation_1401C8AD0(studio, index, a, b);
    return Sample_1401D6180(anim, cycle, position, rotation);
}
