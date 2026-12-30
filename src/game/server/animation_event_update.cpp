// @decomp-ltcg
// @decomp-flags /fp:precise
#include "vscript/script_variant.h"

namespace
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;
extern "C" void* ScriptInstance_140B5EB70(void*);

struct GlobalVars
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct ScriptEnv
{
    u8  pad_00[0x30];
    s32 frame; // +0x30
};

struct AnimEntity
{
    u8    pad_00[0xcf4];
    u8    active;     // +0xcf4
    u8    playing;    // +0xcf5
    u8    blocked;    // +0xcf6
    u8    pad_cf7[0xc5];
    u32   flags;      // +0xdbc
    u8    pad_dc0[0x04];
    u8    started;    // +0xdc4
    u8    pad_dc5[0x03];
    s32   startFrame; // +0xdc8
    u8    pad_dcc[0x214];
    s32   seqId;      // +0xfe0
    float progress;   // +0xfe4
    u8    pad_fe8[0x04];
    float endTime;    // +0xfec
};

extern "C" GlobalVars* g_pGlobals_14d4ec368;
extern "C" void* g_pAnimCb_141725d58;
extern "C" void Anim_Finish_140B468C0(void*);
extern "C" s32 Anim_LookupSeq_140ccb100(AnimEntity* self, s32 id);
extern "C" s32 Anim_FindLayer_140cc53a0(AnimEntity* self, s32 seq);
extern "C" void Anim_StopLayer_140b488b0(AnimEntity* self, s32 layer);
extern "C" void Anim_SetRate_140b4e6c0(AnimEntity* self, float rate);
extern "C" void Anim_Reset_140b4e700(AnimEntity* self);
}

// @decomp va=0x140b466f0 symbol=AnimEntity_Update_140B466F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void AnimEntity_Update_140B466F0(AnimEntity* self)
{
    if (self->active && !self->blocked && !(self->endTime >= g_pGlobals_14d4ec368->curtime) && !(self->flags & 0x2000u))
    {
        if (self->started)
        {
            if (static_cast<ScriptEnv*>(g_ServerVM_14D4EA680)->frame > self->startFrame)
            {
                if (self->flags & 0x10000u || self->progress < 0.0f || self->progress >= 1.0f)
                    Anim_Finish_140B468C0(self);
            }
            return;
        }
        void* cb = g_pAnimCb_141725d58;
        if (cb)
        {
            void* instance = ScriptInstance_140B5EB70(self);
            Variant arg;
            arg.flags = 0;
            arg.kind = 35;
            arg.object = instance;
            ScriptCall_141055BF0(g_ServerVM_14D4EA680, cb, &arg, 1, nullptr, nullptr);
        }
        auto* env = static_cast<ScriptEnv*>(g_ServerVM_14D4EA680);
        self->started = 1;
        self->startFrame = env->frame;
        return;
    }
    if (self->flags & 0x4000u)
    {
        auto wasPlaying = self->playing;
        self->playing = 0;
        if (!wasPlaying)
            return;
        s32 seq = Anim_LookupSeq_140ccb100(self, self->seqId);
        if (seq != -1)
        {
            s32 layer = Anim_FindLayer_140cc53a0(self, seq);
            if (layer >= 0)
                Anim_StopLayer_140b488b0(self, layer);
            Anim_SetRate_140b4e6c0(self, 0.0f);
            Anim_Reset_140b4e700(self);
        }
    }
}
