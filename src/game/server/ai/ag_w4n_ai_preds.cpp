// Source Engine server AI: entity handle and state predicate helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW4nAiPreds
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
    u8 pad00[0xDC0];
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
} // namespace AgW4nAiPreds

using namespace AgW4nAiPreds;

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

// @decomp va=0x140ed66e0 size=101 status=cleaned symbol=AI_CanEnterState_140ED66E0 name=sub_140ed66e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CanEnterState_140ED66E0(NPC* self)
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
