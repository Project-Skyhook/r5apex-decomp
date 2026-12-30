#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Animating;
struct Entity
{
    struct Methods
    {
        void* slots[0x188 / 8];
        Animating* (*GetAnimating)(Entity*);
    }* methods;
};
struct CycleSync
{
    unsigned handle;
    byte pad[0x4c];
};
struct Animating : Entity
{
    byte pad[0xfe0 - 8];
    int sequence;
    byte gap[0x11a0 - 0xfe4];
    CycleSync* records[8];
    int count;
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[0x24];
};
extern "C" Entry g_EntityList_14241F1A8[];
extern "C" void DeleteSized_14117FCF0(void*, size_t);
extern "C" const char* Entity_GetDebugName_140B61E30(Entity*);
extern "C" const char* StudioHdr_GetSeqName_ag(Animating*, int);
extern "C" void DevWarning_8ddb70(const char*, ...);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_EntityList_14241F1A8[static_cast<u16>(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x140b51a30 symbol=RemoveAnimationSync_140B51A30 status=cleaned name=RemoveAnimationSync subsys=particles
extern "C" DECOMP_NOINLINE void RemoveAnimationSync_140B51A30(Animating* self, Entity* child)
{
    if (child && child->methods->GetAnimating(child))
    {
        for (int i = 0; i < self->count; ++i)
        {
            CycleSync* record = self->records[i];
            if (Resolve(record->handle) == child)
            {
                DeleteSized_14117FCF0(record, sizeof(CycleSync));
                --self->count;
                self->records[i] = self->records[self->count];
                self->records[self->count] = nullptr;
                return;
            }
        }
    }
    else
    {
        const char* name = child ? Entity_GetDebugName_140B61E30(child) : "null";
        DevWarning_8ddb70("\nInitiating anim cycle sync for prop. The prop entity should be a valid animating entity. Entity: %s; PropEntity: %s; Sequence: %s\n",
                          Entity_GetDebugName_140B61E30(self), name, StudioHdr_GetSeqName_ag(self, self->sequence));
    }
}
