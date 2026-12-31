// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/pointer_bits.h"

namespace
{
struct Body;
struct BodyMethods
{
    void* reserved[9];
    void (*Enable)(Body*, bool);
    void* slots[7];
    void (*SetFlags)(Body*, u16);
    u16 (*GetFlags)(Body*);
    void* slots2[4];
    void (*Update)(Body*);
};
struct Body { BodyMethods* methods; };
struct Entry { Body* object; byte reserved[32]; };
extern "C" void BuildCollisionRules_14090B030(byte*, const u16*, int);
}

// @decomp va=0x14090b1c0 symbol=ActivateClientGroup_14090B1C0 status=cleaned name=ActivateClientGroup subsys=client_entities
extern "C" DECOMP_NOINLINE void ActivateClientGroup_14090B1C0(byte* group, const u16* rules, int groupId)
{
    auto* state = PointerOps::ThroughCarry(group);
    BuildCollisionRules_14090B030(group, rules, groupId);
    for (int i = 0; i < *reinterpret_cast<const int*>(state); ++i)
    {
        auto* entry = reinterpret_cast<Entry*>(state + 0x18) + i;
        Body* object = PointerOps::ThroughCarry(entry->object);
        u16 flags = object->methods->GetFlags(object);
        flags |= 0x10;
        object->methods->SetFlags(object, flags);
        entry->object->methods->Enable(entry->object, true);
        entry->object->methods->Update(entry->object);
    }
}
