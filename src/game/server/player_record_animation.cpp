#include "tier0/memalloc.h"
#include <intrin.h>
#include <cstring>

namespace
{
static FORCEINLINE void* AllocGlobal(size_t size)
{
    IMemAlloc* mem = g_pMemAlloc_14D40B538;
    if (!mem)
    {
        mem = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = mem;
    }
    return mem->AllocImpl(size);
}

struct Range
{
    float start;
    float span;
};

struct AnimRecord
{
    byte* names[12];
    byte reserved[0x18];
    Range ranges[12];
    byte data[0x218];
    u32 vecA[3];
    u32 vecB[3];
    void* bufA;
    void* bufB;
    byte pad318[0x10];
    int id;
    u8 active;
    byte pad32D;
    short refCount;
};
static_assert(sizeof(AnimRecord) == 0x330, "Animation record size");

struct Parameter
{
    int nameOffset;
    int flags;
    float start;
    float end;
};

struct Player
{
    byte pad[0x78d8];
    AnimRecord* recording;
    byte gap[8];
    int frame;
};

extern "C" int ParameterCount_14033DD60(void*);
extern "C" Parameter* GetParameter_14033DD80(void*, int);
extern "C" void* GetModel_140B38A40(Player*);
extern "C" bool InitializeRecording_140CBE4F0(AnimRecord*);
extern "C" void FreeRecording_14117FCF0(AnimRecord*, size_t);
extern "C" int g_NextRecordingId_14D4EBF1C;
}

// @decomp va=0x140dd91e0 size=504 symbol=CPlayer_StartRecordingAnimation status=cleaned name=CPlayer::StartRecordingAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_StartRecordingAnimation(Player* self, const u32* vecA, const u32* vecB)
{
    AnimRecord* anim = reinterpret_cast<AnimRecord*>(AllocGlobal(0x330));
    std::memset(anim, 0, sizeof(AnimRecord));
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(anim), 0, &address);
    anim = reinterpret_cast<AnimRecord*>(address);
    anim->id = g_NextRecordingId_14D4EBF1C++;

    if (!InitializeRecording_140CBE4F0(anim))
    {
        FreeRecording_14117FCF0(anim, sizeof(AnimRecord));
        anim = nullptr;
    }
    else
    {
        IMemAlloc* allocator = g_pMemAlloc_14D40B538;
        anim->refCount = 0;
        anim->active = 0;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538 = allocator;
        }
        anim->bufA = allocator->AllocImpl(0x31CE0);
        anim->bufB = AllocGlobal(0x1A5E0);
    }

    u64 selfValue;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &selfValue);
    self = reinterpret_cast<Player*>(selfValue);
    self->recording = anim;
    if (anim)
    {
        if (!anim->active)
        {
            ++anim->refCount;
            anim = self->recording;
        }
        anim->vecA[0] = vecA[0];
        anim->vecA[1] = vecA[1];
        anim->vecA[2] = vecA[2];

        AnimRecord* rec = self->recording;
        rec->vecB[0] = vecB[0];
        rec->vecB[1] = vecB[1];
        rec->vecB[2] = vecB[2];

        void* hdr = GetModel_140B38A40(self);
        for (int i = 0; i < ParameterCount_14033DD60(hdr) && i < 12; ++i)
        {
            Parameter* seq = GetParameter_14033DD80(hdr, i);
            u8* ptr = reinterpret_cast<u8*>(seq) + seq->nameOffset;
            AnimRecord* r = self->recording;
            r->names[i] = ptr;
            self->recording->ranges[i].start = seq->start;
            self->recording->ranges[i].span = seq->end - seq->start;
        }

        self->frame = 0;
    }
}
