#pragma once
#include "tier0/platform.h"

namespace
{
struct AnimationEvent
{
    s32 eventId;       // +0x00
    u32 pad04;
    const char* name;  // +0x08
    f32 cycle;         // +0x10
    u32 pad14;
    u32 flags;         // +0x18
    u8 pad1c[0x14];
};

extern "C" s32 BaseAnimating_LookupActivityByName(void* self, const char* seqName);
extern "C" const char* C_BaseEntity_GetEntityOrModelName(void* self);
extern "C" const char* Ent_DebugName_1407DC230(void* self);
extern "C" void DevWarning_8ddb70(const char* fmt, ...);
extern "C" s32 GetAnimationEvent_1407BF7A0(void* seqPtr, s32 seq, AnimationEvent* ev, f32 start, f32 end, s32 idx);
}
