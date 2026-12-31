// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace AssaultAI
{
namespace Conditions
{
struct EntInfo48
{
    u8* entity;
    u32 serial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct OwnerVtbl
{
    u8 pad00[0x3F0];
    u8* (*GetTarget)(void* self);
    u8 pad3F8[0xA60 - 0x3F8];
    u8* (*GetInventory)(void* self);
};

struct TargetVtbl
{
    u8 pad00[0x470];
    s32 (*GetState)(void* self);
};

struct TaskData
{
    u8 pad00[0xF8];
    s32 fieldF8;
};

struct TaskObj
{
    u8 pad00[0x18];
    s32 type18;
    u8 pad1C[0x24];
    TaskData* data;
};

struct NPC
{
    struct CommitTable
    {
        void* prefix[0xcf0 / 8];
        bool (*CommitRequest)(NPC*, void*, bool);
    }* methods;
    u8 pad00[0xDC0 - 8];
    u8 flagDC0;        // +0xDC0
    u8 padDC1[0x5A4E - 0xDC1];
    u8 flag5A4E;       // +0x5A4E
    u8 pad5A4F[0x5C28 - 0x5A4F];
    TaskObj* task5C28; // +0x5C28
    u8 pad5C30[0x5D7C - 0x5C30];
    u32 handle5D7C;    // +0x5D7C
};

extern "C" EntInfo48 g_EntList_14241F1A8[];

static FORCEINLINE u8* ResolveHandleCheck(u32 handle)
{
    u32 tmp;
    _addcarry_u32(0, handle, 0, &tmp);
    if (handle != 0xFFFFFFFFu)
    {
        EntInfo48& s = g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (s.serial == (handle >> 16))
            return s.entity;
    }
    return nullptr;
}
} // namespace Conditions
using namespace Conditions;

// @decomp va=0x140edb700 size=122 status=cleaned symbol=AI_HasFlaggedSlot0_140EDB700 name=sub_140edb700 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_HasFlaggedSlot0_140EDB700(u8* self)
{
    u8* target = (*reinterpret_cast<OwnerVtbl**>(self))->GetTarget(self);
    if (target && (*reinterpret_cast<TargetVtbl**>(target))->GetState(target) == 1)
    {
        u8* inv = (*reinterpret_cast<OwnerVtbl**>(self))->GetInventory(self);
        u8* ent = ResolveHandleCheck(*reinterpret_cast<u32*>(inv + 0x44));
        if (ent && ent[0x2215])
            return true;
    }
    return false;
}

// @decomp va=0x140ed66e0 symbol=AI_CanEnterState_140ED66E0 linkage=internal caller=CAI_AssaultBehavior_vfunc_9 status=cleaned subsys=ai_and_nav
static DECOMP_NOINLINE bool AI_CanEnterState_140ED66E0(NPC* self)
{
    if (!self->flag5A4E)
        return false;
    TaskObj* task = self->task5C28;
    if (task->data->fieldF8)
    {
        switch (task->type18)
        {
        case 5:
        case 6:
        case 7:
            return false;
        default:
            break;
        }
    }
    if (self->flagDC0 && ResolveHandleCheck(self->handle5D7C))
        return false;
    return true;
}

}
using namespace AssaultAI::Conditions;

namespace
{
struct Operation
{
    byte prefix[8];
    NPC* owner;
};

struct Assault
{
    void* methods;
    NPC* owner;
    byte reserved[0x39];
    byte active;
};
extern "C" void AI_FireOwnerOutput_140EE02B0(Assault*);

template<typename T>
static FORCEINLINE T& Field(NPC* self, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}

static FORCEINLINE void ResetTask(NPC* owner)
{
    Field<u64>(owner, 0x5998) = 0;
    const u32 flags = 0x1000000;
    auto* packed = reinterpret_cast<byte*>(owner) + 0x59b6;
    for (u32 i = 0; i < sizeof(flags); ++i)
        packed[i] = reinterpret_cast<const byte*>(&flags)[i];
    _ReadWriteBarrier();
    Field<u64>(owner, 0x5978) = Field<u64>(owner, 0x5980);
    Field<u64>(owner, 0x5990) = 0;
    Field<u64>(owner, 0x5980) = 0;
    Field<u32>(owner, 0x59b0) = 0;
    Field<u16>(owner, 0x59b4) = 0;
    Field<u8>(owner, 0x59ba) = 0;
    Field<u8>(owner, 0x63fe) = 0;
}
}

// @decomp va=0x140ee0170 symbol=CAI_AssaultBehavior_vfunc_9 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_AssaultBehavior_vfunc_9(Assault* state)
{
    AI_FireOwnerOutput_140EE02B0(state);
    auto* owner = state->owner;
    state->active = 0;

    auto* task = Field<const int*>(owner, 0x5980);
    if (!task || static_cast<u32>(*task) - 126 > 1)
        return true;
    if ((Field<u32>(owner, 0x5bfc) & 0xc00) != 0)
        return true;
    if (!AssaultAI::AI_CanEnterState_140ED66E0(owner))
        return true;

    ResetTask(owner);
    return true;
}

// @decomp va=0x140edec90 symbol=CAI_Task_CommitAndReset status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_Task_CommitAndReset(Operation* self, bool flag)
{
    auto* initialOwner = self->owner;
    const bool committed = initialOwner->methods->CommitRequest(initialOwner, self, flag);
    auto* owner = self->owner;
    const auto flags = Field<u32>(owner, 0x5bfc);
    const u32 firstFlags = _mm_cvtsi128_si32(_mm_cvtsi32_si128(flags));
    if ((firstFlags & 0xc00) != 0 || !AssaultAI::AI_CanEnterState_140ED66E0(owner))
        return false;
    if (!committed || (flags & 0xc00) != 0 || !AssaultAI::AI_CanEnterState_140ED66E0(owner))
        return committed;
    ResetTask(owner);

    return committed;
}
