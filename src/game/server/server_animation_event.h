#pragma once
#include "tier0/platform.h"

namespace
{
struct AnimationEvent
{
    union
    {
        s32 eventId;
        struct { u16 low; u16 high; };
    };
    u32 pad04;
    const char* name;  // +0x08
    f32 cycle;         // +0x10
    u32 pad14;
    u32 flags;         // +0x18
    u8 pad1c[0x14];
};

struct AnimationEntity
{
    byte pad[0x68];
    const char* modelName;
};

extern "C" s32 CBaseAnimating_LookupSeqChecked(void* self, const char* seqName);
extern "C" void* CBaseEntity_EnsureObjFD8_140B38A40(void* self);
extern "C" const char* Ent_DebugName_140B61E30(void* self);
extern "C" void DevWarning_8ddb70(const char* fmt, ...);
extern "C" s32 GetAnimationEvent_140B41750(void* seqPtr, s32 seq, AnimationEvent* ev, f32 start, f32 end, s32 idx);
}
