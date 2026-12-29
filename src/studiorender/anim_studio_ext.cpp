// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from anim1_beam_init_large.cpp ---
namespace src_u0 {
// Client beam entity initialization routine

namespace
{
struct Beam
{
    void* vtable;
    void* reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* model;
    byte pad[0x8de - 0x30];
    u16 index;
    byte pad2[0xa04 - 0x8e0];
    float width;
    byte pad3[0x10];
    int flags;
    byte pad4[12];
    int handles[10];
    byte pad5[0xaa8 - 0xa50];
    int endEntity;
};
struct BeamList
{
    byte pad[0xc0018];
    long count;
    Beam* beams[1];
};
extern "C" byte g_EntityUpdateLists_167F60940[];
extern "C" void InitBase_1406161B0(Beam*);
extern "C" byte vtable_141445290[], vtable_14144A8C0[], vtable_14144C8B8[], vtable_14144A550[], vtable_14144A588[];
}

// @decomp va=0x1407eb130 symbol=InitBeam_1407EB130 status=cleaned name=InitBeam subsys=animation
extern "C" DECOMP_NOINLINE Beam* InitBeam_1407EB130(Beam* self)
{
    InitBase_1406161B0(self);
    self->vtable = vtable_141445290;
    self->renderable = vtable_14144A8C0;
    self->networkable = vtable_14144C8B8;
    self->thinkable = vtable_14144A550;
    self->model = vtable_14144A588;
    for (int i = 0; i < 10; ++i)
        self->handles[i] = -1;
    self->endEntity = -1;
    self->width = 1.0f;
    self->flags = 0;
    if (self->index == 0xffff)
    {
        auto& lists = *reinterpret_cast<BeamList*>(g_EntityUpdateLists_167F60940);
        int index = _InterlockedExchangeAdd(&lists.count, 1);
        lists.beams[_mm_cvtsi128_si32(_mm_cvtsi32_si128(index))] = self;
        self->index = u16(index);
    }
    return self;
}
} // namespace src_u0

// --- Merged from anim1_physics_init_large.cpp ---
namespace src_u1 {
// Animated entity normal VPhysics initialization routine

namespace
{
struct Collision
{
    byte pad[0x28];
    int flags;
    byte solid;
};
struct PhysicsObject
{
    struct Methods
    {
        void* slots[23];
        void (*Wake)(PhysicsObject*);
        void (*Sleep)(PhysicsObject*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[8];
        const void* (*GetOrigin)(Entity*);
        const void* (*GetAngles)(Entity*);
        void* pad[54];
        void (*DestroyPhysics)(Entity*);
        void* pad2[17];
        int (*GetSolidFlags)(Entity*);
    }* methods;
    byte pad[0xa8 - 8];
    s16 model;
    byte pad2[0x452 - 0xaa];
    byte moveType, moveCollide;
    byte pad3[4];
    Collision collision;
    byte pad4[0x778 - 0x458 - sizeof(Collision)];
    PhysicsObject* physics;
};
extern "C" void SolidChanged_1407F12F0(Collision*);
extern "C" PhysicsObject* CreatePhysics_140852EC0(Entity*, int, const void*, const void*, const void*);

static FORCEINLINE void SetSolid(Collision& c, byte type, int flags)
{
    if (c.solid != type)
    {
        SolidChanged_1407F12F0(&c);
        c.solid = type;
    }
    if (flags != c.flags)
    {
        int changed = c.flags ^ flags;
        c.flags = flags;
        if (changed & 0x80)
            SolidChanged_1407F12F0(&c);
    }
}
}

// @decomp va=0x1407d7750 symbol=VPhysicsInitNormal_1407D7750 status=cleaned name=VPhysicsInitNormal subsys=animation
extern "C" DECOMP_NOINLINE PhysicsObject* VPhysicsInitNormal_1407D7750(Entity* self, int, int flags, bool asleep, const void* solid)
{
    self->methods->DestroyPhysics(self);
    byte oldSolid = self->collision.solid;
    int oldFlags = self->methods->GetSolidFlags(self);
    SetSolid(self->collision, 6, flags);
    int model = self->model;
    PhysicsObject* obj = CreatePhysics_140852EC0(self, model, self->methods->GetOrigin(self), self->methods->GetAngles(self), solid);
    if (obj)
    {
        self->physics = obj;
        self->moveType = 7;
        self->moveCollide = 0;
        if (asleep)
            obj->methods->Sleep(obj);
        else
            obj->methods->Wake(obj);
    }
    else
        SetSolid(self->collision, oldSolid, oldFlags);
    return obj;
}
} // namespace src_u1

// --- Merged from anim1_remove_sync_large.cpp ---
namespace src_u2 {
// Prop animation synchronization removal helper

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
    byte pad[0x8e6 - 12];
    u16 index;
    byte pad1[0xf2c - 0x8e8];
    int sequence;
    byte pad2[0x1148 - 0xf30];
    int eventCount;
    byte pad3[0x12a8 - 0x114c];
    CycleSync* sync[8];
    int syncCount;
};
struct List
{
    byte pad[0x1c003c];
    long removed;
    Entity* entries[1];
};
extern "C" byte g_EntityUpdateLists_167F60940[];
extern "C" void Free_14117FCF0(void*, size_t);
}

// @decomp va=0x1407ce100 symbol=RemovePropAnimSync_1407CE100 status=cleaned name=RemovePropAnimSync subsys=animation
extern "C" DECOMP_NOINLINE void RemovePropAnimSync_1407CE100(Entity* self, int index)
{
    Free_14117FCF0(self->sync[index], sizeof(CycleSync));
    self->sync[index] = self->sync[--self->syncCount];
    self->sync[self->syncCount] = nullptr;
    if (self->syncCount <= 0 && self->eventCount <= 0 && self->index != 0xffff)
    {
        auto& lists = *reinterpret_cast<List*>(g_EntityUpdateLists_167F60940);
        lists.entries[self->index] = nullptr;
        _InterlockedIncrement(&lists.removed);
        self->index = 0xffff;
    }
}
} // namespace src_u2

// --- Merged from anim1_secondary_slot_large.cpp ---
namespace src_u3 {
// Secondary animation slot update routine

namespace
{
struct Weapon
{
    byte pad[0x1344];
    int type;
    byte pad2[0x19f5 - 0x1348];
    bool active;
    byte pad3[0x27e0 - 0x19f6];
    unsigned category;
};
struct Inventory
{
    void* methods;
    u32 weapons[9];
    u32 reserve[6];
    u32 slots[2];
};
struct Owner
{
    struct Methods
    {
        void* slots[259];
        bool (*SetSlot)(Owner*, unsigned, Weapon*);
        bool (*CanEquip)(Owner*, Weapon*, bool);
        void* more[4];
        Inventory* (*GetInventory)(Owner*);
    }* methods;
    byte pad[0x1701 - 8];
    byte slot;
};
struct Entry { Weapon* entity; u32 serial; byte pad[20]; };
extern "C" Entry g_Entries_141F33F58[];

static FORCEINLINE Weapon* Resolve(u32 h)
{
    if (h != ~0u)
    {
        Entry& entry = g_Entries_141F33F58[u16(h)];
        if (entry.serial == h >> 16)
            return entry.entity;
    }
    return nullptr;
}
}

extern "C" int FindSlot_1407D0740(Inventory*, Weapon*);

// @decomp va=0x1407ce760 symbol=UpdateSecondary_1407CE760 status=cleaned name=UpdateSecondary subsys=animation
extern "C" DECOMP_NOINLINE void UpdateSecondary_1407CE760(Owner* self, Weapon* weapon)
{
    Inventory* inventory = self->methods->GetInventory(self);
    if (byte(self->slot - 5) <= 3)
        self->slot = 0xfd;
    else
    {
        Weapon* other = Resolve(inventory->slots[1]);
        if (other && other->category - 1 > 4 && byte(FindSlot_1407D0740(inventory, other) - 5) <= 3)
            self->slot = 0xfd;
    }
    int slot;
    for (intptr_t i = 0; i < 9; ++i)
    {
        Weapon* item = unsigned(i) < 9 ? Resolve(inventory->weapons[int(i)]) : nullptr;
        if (weapon == item)
        {
            slot = int(i);
            goto found;
        }
    }
    slot = -1;
found:
    if (byte(slot) < 4 && unsigned(slot + 5) < 9)
    {
        Weapon* paired = Resolve(inventory->weapons[intptr_t(slot) + 5]);
        if (paired)
            self->methods->SetSlot(self, 1, paired);
    }
}
} // namespace src_u3

// --- Merged from anim1_skin_index_large.cpp ---
namespace src_u4 {
// Model skin index lookup by name helper

namespace
{
struct Header
{
    byte pad[0xe0];
    int numSkinRefs, numSkinFamilies, skinOffset;

    const int* SkinNames() const
    {
        const byte* data = reinterpret_cast<const byte*>(this) + skinOffset;
        size_t count = size_t(numSkinRefs) * numSkinFamilies;
        return reinterpret_cast<const int*>((uintptr_t(data) + 2 * count + 3) & ~uintptr_t(3));
    }
};
struct Studio
{
    void* reserved;
    Header* header;
};
struct Renderable
{
    struct Methods
    {
        void* slots[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};
struct Entity
{
    byte pad[0x10];
    Renderable render;
    byte pad2[0x10e0 - 0x18];
    Studio* studio;
};
extern "C" void LockHeader_1407CA870(Entity*);
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE Studio* GetStudio(Entity* self)
{
    if (!self->studio && self->render.methods->GetModel(&self->render))
        LockHeader_1407CA870(self);
    return self->studio;
}
}

// @decomp va=0x1407ce3f0 symbol=LookupSkin_1407CE3F0 status=cleaned name=LookupSkin subsys=animation
extern "C" DECOMP_NOINLINE int LookupSkin_1407CE3F0(Entity* self, const char* name)
{
    Studio* studio = GetStudio(self);
    if (!studio)
        return -1;
    Header* h = studio->header;
    if (!*name)
        return 0;
    const int* names = h->SkinNames();
    for (int i = 1; i < h->numSkinFamilies; ++i)
    {
        if (!strcmp(reinterpret_cast<const char*>(h) + names[i - 1], name))
            return i;
    }
    return -1;
}
} // namespace src_u4

// --- Merged from anim1_skin_name_large.cpp ---
namespace src_u5 {
// Model skin name retrieval helper

namespace
{
struct Header
{
    byte pad[0xe0];
    int numSkinRefs, numSkinFamilies, skinOffset;

    const int* SkinNames() const
    {
        const byte* data = reinterpret_cast<const byte*>(this) + skinOffset;
        size_t count = size_t(numSkinRefs) * numSkinFamilies;
        return reinterpret_cast<const int*>((uintptr_t(data) + 2 * count + 3) & ~uintptr_t(3));
    }
};
struct Studio
{
    void* reserved;
    Header* header;
};
struct Renderable
{
    struct Methods
    {
        void* slots[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};
struct Entity
{
    byte pad[0x10];
    Renderable render;
    byte pad2[0x10e0 - 0x18];
    Studio* studio;
};
extern "C" void LockHeader_1407CA870(Entity*);
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE Studio* GetStudio(Entity* self)
{
    if (!self->studio && self->render.methods->GetModel(&self->render))
        LockHeader_1407CA870(self);
    return self->studio;
}
}

// @decomp va=0x1407ce310 symbol=GetSkinName_1407CE310 status=cleaned name=GetSkinName subsys=animation
extern "C" DECOMP_NOINLINE const char* GetSkinName_1407CE310(Entity* self, int index)
{
    Studio* studio = GetStudio(self);
    if (!studio)
    {
        ScriptError_1408DDB70("Invalid skin index %i (total 0)\n", index);
        return "";
    }
    if (index < 0 || index > studio->header->numSkinFamilies)
    {
        ScriptError_1408DDB70("Invalid skin index %i (total %i)\n", index, studio->header->numSkinFamilies);
        return "";
    }
    if (!index)
        return "";
    Header* h = studio->header;
    return reinterpret_cast<const char*>(h) + h->SkinNames()[intptr_t(index) - 1];
}
} // namespace src_u5

// --- Merged from anim1_sync_prop_large.cpp ---
namespace src_u6 {
// Prop animation cycle synchronization routine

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
} // namespace src_u6

// --- Merged from anim1_world_aabb_large.cpp ---
namespace src_u7 {
// Collision property world-space AABB calculation

namespace
{
struct Vec { float x, y, z; Vec& operator=(const Vec& a) { x = a.x; y = a.y; z = a.z; return *this; } };
struct Entity;
struct Collision
{
    void* methods;
    Entity* owner;
    Vec mins, maxs;
};
struct Entity
{
    struct Methods
    {
        void* slots[8];
        const Vec& (*Origin)(Entity*);
    }* methods;
    byte pad[0x450];
    Collision bounds;
    byte pad2[0x870 - 0x458 - sizeof(Collision)];
    float transform[3][4];
};
extern "C" bool IsRotated_1407F16F0(Collision*);
extern "C" void UpdateTransform_14061F810(Entity*);
extern "C" void TransformBounds_14042F4C0(const float (*)[4], const Vec&, const Vec&, Vec&, Vec&);
}

// @decomp va=0x1407eff80 symbol=WorldSpaceAABB_1407EFF80 status=cleaned name=C_CollisionProperty::vfunc_4 subsys=animation
extern "C" DECOMP_NOINLINE void WorldSpaceAABB_1407EFF80(Collision* c, Vec& mins, Vec& maxs)
{
    const Vec& lo = c->mins;
    const Vec& hi = c->maxs;
    if (IsRotated_1407F16F0(c))
    {
        Entity* owner = c->owner;
        UpdateTransform_14061F810(owner);
        TransformBounds_14042F4C0(owner->transform, lo, hi, mins, maxs);
    }
    else
    {
        const Vec& origin = c->owner->methods->Origin(c->owner);
        mins = {lo.x + origin.x, lo.y + origin.y, lo.z + origin.z};
        maxs = {hi.x + origin.x, hi.y + origin.y, hi.z + origin.z};
    }
}
} // namespace src_u7
