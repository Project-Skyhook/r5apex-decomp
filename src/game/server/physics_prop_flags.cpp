#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PhysicalObject;
struct Methods
{
    void* pad[17];
    void (*SetFlags)(PhysicalObject*, u16 flags);
    u16 (*GetFlags)(PhysicalObject*);
};
struct PhysicalObject { Methods* methods; };
struct Entity
{
    u8 base[0x98];
    u8* fields;
    u8 pad[0x3b8 - 0xa0];
    PhysicalObject* physics;
};
struct EntityRef { Entity* value; };
}

extern "C" s32 FindDataField_140B5CCB0(Entity* self, const char* name);
extern "C" s32 AddDataField_140B5CD50(Entity* self, const char* name);

// @decomp va=0x140dff640 symbol=PhysicsProp_ClearPhysFlags_140DFF640 status=cleaned name=sub_140dff640 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PhysicsProp_ClearPhysFlags_140DFF640(EntityRef input)
{
    Entity* self = input.value;
    PhysicalObject* phys = self->physics;
    if (!phys)
        return;
    const u16 initial = phys->methods->GetFlags(phys);
    unsigned bits;
    _addcarry_u32(0, initial, 0, &bits);
    const u16 flags = static_cast<u16>(bits);
    PhysicalObject* target = phys;
    const u16 next = static_cast<u16>(flags & 0xfeffu);
    static_cast<volatile PhysicalObject*>(target)->methods->SetFlags(target, next);
    s32 idx = FindDataField_140B5CCB0(self, "PROP_CLEARFLAGS");
    if (idx == -1)
        idx = AddDataField_140B5CD50(self, "PROP_CLEARFLAGS");
    *reinterpret_cast<u64*>(self->fields + static_cast<s64>(idx) * 0x20) = 0;
}
