// Prop animation cycle synchronization routine
#include "tier0/platform.h"

namespace
{
struct CycleSync
{
    unsigned handle;
    char name[64];
    int sequence;
    float start, end;
};
struct Entity
{
    struct Methods
    {
        void* slots[34];
        Entity* (*GetAnimating)(Entity*);
    }* methods;
    unsigned handle;
    byte pad[0xf2c - 12];
    int sequence;
    byte pad2[0x1148 - 0xf30];
    int eventCount;
    byte pad3[0x12a8 - 0x114c];
    CycleSync* sync[8];
    int syncCount;
};
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void SetUpdate_140623900(Entity*, int);
extern "C" void CopyName_1401F9C10(char*, const char*, size_t);
extern "C" const char* GetSequence_1407C87B0(Entity*, int);
extern "C" const char* GetName_1407DC230(Entity*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x1407cdfa0 symbol=SyncPropAnimCycle_1407CDFA0 status=cleaned name=SyncPropAnimCycle subsys=animation
extern "C" DECOMP_NOINLINE void SyncPropAnimCycle_1407CDFA0(Entity* self, Entity* prop, float start, float end, const char* name)
{
    if (!prop || !prop->methods->GetAnimating(prop))
    {
        const char* propName = prop ? GetName_1407DC230(prop) : "null";
        ScriptError_1408DDB70("\nInitiating anim cycle sync for prop. The prop entity should be a valid animating entity. Entity: %s; PropEntity: %s; Sequence: %s\n",
            GetName_1407DC230(self), propName, GetSequence_1407C87B0(self, self->sequence));
        return;
    }
    if (self->syncCount <= 0 && self->eventCount <= 0)
        SetUpdate_140623900(self, 7);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* entry = static_cast<CycleSync*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, sizeof(CycleSync)));
    if (entry)
        entry->handle = ~0u;
    else
        entry = nullptr;
    Entity* target = prop->methods->GetAnimating(prop);
    entry->handle = target ? target->handle : ~0u;
    CopyName_1401F9C10(entry->name, name, sizeof(entry->name));
    entry->start = start;
    entry->end = end;
    entry->sequence = self->sequence;
    self->sync[self->syncCount] = entry;
    ++self->syncCount;
}
