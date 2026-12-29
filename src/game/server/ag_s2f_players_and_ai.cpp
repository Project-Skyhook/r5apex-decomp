// @decomp-flags /fp:precise
// Server player timers/observation/overrides, squad creation, animation control, and NPC/combat helpers.

#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <string.h>

namespace AgS2FBatch1
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x20];
    s32 m_nMaxClients;  // +0x34
    u8 pad38[0x0c];
    float m_flFrameTime; // +0x44
    u8 pad48[0x30];
    u8* m_pEdicts;      // +0x78
};


struct NetVarFloat_5C48
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x1b8;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarFloat_5C98
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x208;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarFloat_5C9C
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x20c;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

extern "C"
{
    CGlobalVarsBase* gpGlobals_14D4EC368;
    u8 g_SquadName_165C4EEF0[];
    u8 g_SquadTable_1657893A8[];
    u8 g_AnimTable_14D4EB700[];
    void LogError_1408DDB70(const char* fmt, ...);
    void AnimBlend_140C2F830(u8* anim, float curTime, u32 seq);
    void AnimFinish_140C2F740(u8* anim);
    void EntClearFlag_140B59DB0(u8* ent, s32 flag);
    void FormatBuf_14047CBE0(char* buf, size_t size, const char* fmt, ...);
    const char* LookupString_14047BDA0(u8* table, const char* key);
    u8* FindOrCreateSquad_140CA35C0(u8* mgr, const char* name);
    void StopAnimRecord_140CBEA40(u8* recorder, u8* recData);
    void ReleaseAnimRecorder_140CBE870(u8* recData);
}


// @decomp va=0x140cc93b0 symbol=Entity_StopDisperseAnim_140CC93B0 status=cleaned name=sub_140cc93b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_StopDisperseAnim_140CC93B0(u8* self)
{
    if (!self[0xdc0])
    {
        LogError_1408DDB70("Anim_DisableSequenceTransition(): can only be called during a scripted animation sequence\n");
        return;
    }
    AnimBlend_140C2F830(self + 0xb60, gpGlobals_14D4EC368->m_flCurTime, *reinterpret_cast<u32*>(self + 0xda4));
    AnimFinish_140C2F740(self + 0xb60);
    EntClearFlag_140B59DB0(self, 8);
}

// @decomp va=0x140ca36b0 symbol=Squad_CreateAutoSquad_140CA36B0 status=cleaned name=sub_140ca36b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Squad_CreateAutoSquad_140CA36B0()
{
    char name[32];
    FormatBuf_14047CBE0(name, sizeof(name), "%s%d", "AutoSquad_", *reinterpret_cast<s32*>(g_SquadName_165C4EEF0));
    const char* found;
    const char* resolved = (name[0] != '\0' && (found = LookupString_14047BDA0(g_SquadTable_1657893A8, name)) != nullptr && found[0] != '\0') ? found : nullptr;
    u8* squad = FindOrCreateSquad_140CA35C0(g_SquadName_165C4EEF0, resolved);
    *reinterpret_cast<u32*>(squad + 0x114) |= 1;
}

// @decomp va=0x140dd99e0 symbol=Player_StopAnimRecording_140DD99E0 status=cleaned name=sub_140dd99e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Player_StopAnimRecording_140DD99E0(u8* self, u8* recorder)
{
    u8* rec = *reinterpret_cast<u8**>(self + 0x78d8);
    if (!rec)
    {
        LogError_1408DDB70("Player is not recording animation; nothing to stop");
        return false;
    }
    StopAnimRecord_140CBEA40(recorder, rec);
    u8* cur = *reinterpret_cast<u8**>(self + 0x78d8);
    if (!cur[0x32c])
    {
        s16 refCount = *reinterpret_cast<s16*>(cur + 0x32e) - 1;
        *reinterpret_cast<s16*>(cur + 0x32e) = refCount;
        s64 animIdx = *reinterpret_cast<s32*>(cur + 0x320);
        if (*reinterpret_cast<u32*>(g_AnimTable_14D4EB700 + animIdx * 16) != 0xa000080u && refCount <= 0)
        {
            ReleaseAnimRecorder_140CBE870(cur);
        }
    }
    *reinterpret_cast<u8**>(self + 0x78d8) = nullptr;
    return true;
}

// @decomp va=0x140dd6470 symbol=Player_SetAnimNearZ_140DD6470 status=cleaned name=sub_140dd6470 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetAnimNearZ_140DD6470(u8* self, float val)
{
    if (val < 0.0f || val > 16.0f)
    {
        LogError_1408DDB70("Anim near Z of %g out of range [0,16]", val);
        return;
    }
    reinterpret_cast<NetVarFloat_5C48*>(self + 0x5c48)->Set(val);
}

// @decomp va=0x140dd5340 symbol=Player_SetTimerA_140DD5340 status=cleaned name=sub_140dd5340 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetTimerA_140DD5340(u8* self)
{
    CGlobalVarsBase* globals = gpGlobals_14D4EC368;
    reinterpret_cast<NetVarFloat_5C9C*>(self + 0x5c9c)->Set(globals->m_flCurTime);
    static const float kZero = 0.0f;
    reinterpret_cast<NetVarFloat_5C98*>(self + 0x5c98)->Set(kZero);
}

// @decomp va=0x140dd53d0 symbol=Player_SetTimerB_140DD53D0 status=cleaned name=sub_140dd53d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetTimerB_140DD53D0(u8* self)
{
    static const float kZero = 0.0f;
    reinterpret_cast<NetVarFloat_5C9C*>(self + 0x5c9c)->Set(kZero);
    CGlobalVarsBase* globals = gpGlobals_14D4EC368;
    reinterpret_cast<NetVarFloat_5C98*>(self + 0x5c98)->Set(globals->m_flCurTime);
}
} // namespace AgS2FBatch1

namespace AgS2FBatch3
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x2c];
    s32 m_nTickCount;   // +0x40
    u8 pad44[0x34];
    u8* m_pEdicts;      // +0x78
};


struct NetVarFloat_5C94
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x204;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarFloat_5C98
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x208;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarFloat_5C9C
{
    float val;
    void Set(const float& v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x20c;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};

using AgS2FBatch1::gpGlobals_14D4EC368;
using AgS2FBatch1::LogError_1408DDB70;

extern "C"
{
    void PlayerPreCheckA_140BFA0D0(u8* player);
    void PlayerPreCheckB_140BE1E40(u8* player);
    bool PlayerApplyAction_140C6FF30(u8* player, u8* a2, u8* a3, u8* a4, u8* a5);
}


// @decomp va=0x140c71010 symbol=Player_CheckAndApply_140C71010 status=cleaned name=sub_140c71010 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Player_CheckAndApply_140C71010(u8* player, u8* a2, u8* a3, u8* a4, u8* a5)
{
    if (!player || !(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(player) + 0x2e8))(player))
    {
        LogError_1408DDB70("No player given");
        return false;
    }
    PlayerPreCheckA_140BFA0D0(player);
    PlayerPreCheckB_140BE1E40(player);
    return PlayerApplyAction_140C6FF30(player, a2, a3, a4, a5);
}

// @decomp va=0x140dd5460 symbol=Player_ResetAndStampTimers_140DD5460 status=cleaned name=sub_140dd5460 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_ResetAndStampTimers_140DD5460(u8* self)
{
    static const float kZero = 0.0f;
    reinterpret_cast<NetVarFloat_5C9C*>(self + 0x5c9c)->Set(kZero);
    reinterpret_cast<NetVarFloat_5C98*>(self + 0x5c98)->Set(kZero);
    auto* globals = gpGlobals_14D4EC368;
    reinterpret_cast<NetVarFloat_5C94*>(self + 0x5c94)->Set(globals->m_flCurTime);
}
} // namespace AgS2FBatch3

namespace AgS2FBatch4
{
struct Vector
{
    float x;
    float y;
    float z;
};

using AgS2FBatch1::LogError_1408DDB70;

extern "C"
{
    u8* g_pConVarRange_1423A2088;
    void ObserveTargetSet_140DBCDD0(u8* self, u8* target);
    void SetObserverMode_140DBCB00(u8* self, s32 mode);
    s32 FindAttachment_140CC53A0(u8* self, s32 id);
    bool CheckBoneFlag_140B4C790(u8* self, s32 idx, s32 flag);
}


// @decomp va=0x140dbca30 symbol=Player_StartFirstPersonObserve_140DBCA30 status=cleaned name=sub_140dbca30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_StartFirstPersonObserve_140DBCA30(u8* self, u8* target)
{
    if (!target)
    {
        LogError_1408DDB70("Target isn't valid.\n");
        ObserveTargetSet_140DBCDD0(self, nullptr);
        return;
    }
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(target) + 0x2e8))(target))
    {
        LogError_1408DDB70("You can only observe players in first person.\n");
        return;
    }
    if (target == self)
    {
        LogError_1408DDB70("You can't observe your own player.\n");
        return;
    }
    if (*reinterpret_cast<s32*>(target + 0x6280) != 0)
    {
        LogError_1408DDB70("You can't observe a player that is observing another player.\n");
        return;
    }
    ObserveTargetSet_140DBCDD0(self, target);
    SetObserverMode_140DBCB00(self, 5);
}

// @decomp va=0x140cd6c40 symbol=CBaseCombatCharacter_CheckDamageImpulse_140CD6C40 status=cleaned name=CBaseCombatCharacter::vfunc_358 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBaseCombatCharacter_CheckDamageImpulse_140CD6C40(u8* self, const Vector* vec)
{
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    float mass = phys ? (*reinterpret_cast<float (**)(u8*)>(*reinterpret_cast<u8**>(phys) + 0xd0))(phys) : 1.0f;
    float thresh = mass * *reinterpret_cast<float*>(g_pConVarRange_1423A2088 + 0x68);
    float lenSq = vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
    if (lenSq > thresh * thresh)
        return true;
    s32 att = FindAttachment_140CC53A0(self, 0x93);
    if (att != -1 && CheckBoneFlag_140B4C790(self, att, 0x40))
        return false;
    return true;
}
} // namespace AgS2FBatch4

namespace AgS2FBatch5
{
using AgS2FBatch1::LogError_1408DDB70;

extern "C"
{
    u8* g_pModelInfo_14D4EC360;
    const char* GetEntityDebugName_140B61E30(u8* self);
    u16 PrecacheModel_140CFDCC0(const char* name);
    void PlayerModelChanged_140DBBAF0(u8* self);
}


// @decomp va=0x140dddaf0 symbol=Player_SetOverrideModel_140DDDAF0 status=cleaned name=sub_140dddaf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetOverrideModel_140DDDAF0(u8* self, const char* modelName)
{
    if (!modelName)
    {
        LogError_1408DDB70("Provided model name is not valid. Trying to set arms model override for player %d.", GetEntityDebugName_140B61E30(self));
        return;
    }
    if (strlen(modelName) > 0x100)
    {
        LogError_1408DDB70("Model name exceeds max len %d. Trying to set body model override for player %s", 0x100, GetEntityDebugName_140B61E30(self));
        return;
    }
    if (modelName[0] != '\0')
    {
        s32 idx = (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(g_pModelInfo_14D4EC360) + 0x10))(
            g_pModelInfo_14D4EC360, modelName);
        if (idx <= 0)
            PrecacheModel_140CFDCC0(modelName);
    }
    strcpy(reinterpret_cast<char*>(self + 0x7de5), modelName);
    PlayerModelChanged_140DBBAF0(self);
}
} // namespace AgS2FBatch5

namespace AgS2FSmall1
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x20];
    s32 m_nMaxClients;      // +0x34
    u8 pad38[0x40];
    u8* m_pEdicts;          // +0x78
};


struct NetVarF32_5CA0
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, &val);
            val = v;
        }
    }
};

using AgS2FBatch1::gpGlobals_14D4EC368;


// @decomp va=0x140dd5520 symbol=Player_SetTimer5CA0_140DD5520 status=cleaned name=sub_140dd5520 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetTimer5CA0_140DD5520(u8* self, float delay)
{
    float target = gpGlobals_14D4EC368->m_flCurTime + delay;
    reinterpret_cast<NetVarF32_5CA0*>(self + 0x5ca0)->Set(target);
}
} // namespace AgS2FSmall1

namespace AgS2FSmall2
{

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;          // +0x78
};

using AgS2FBatch1::gpGlobals_14D4EC368;

extern "C"
{
    void ClientGetMask_140C61490(s32 idx, u32* outMask);
    bool CheckNPCState_140E90AB0(u8* self, u8 flag);
    void ClearNPCSub_140CA31C0(u8* sub);
}




static inline void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}


// @decomp va=0x140dd7910 symbol=Player_RefreshClientMask_140DD7910 status=cleaned name=sub_140dd7910 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_RefreshClientMask_140DD7910(u8* self)
{
    u32 mask;
    ClientGetMask_140C61490(*reinterpret_cast<s16*>(self + 0x58) - 1, &mask);
    if (*reinterpret_cast<u32*>(self + 0x634c) != mask)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<u32*>(self + 0x634c) = mask;
    }
}

// @decomp va=0x140d823d0 symbol=NPC_TryClearSub_140D823D0 status=cleaned name=sub_140d823d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void NPC_TryClearSub_140D823D0(u8** ppEnt)
{
    u8* ent = *ppEnt;
    s32 st = *reinterpret_cast<s32*>(ent + 0x5a6c);
    if (st == 0 || st == 7 || ent[0x5975] != 0)
        return;
    if (!CheckNPCState_140E90AB0(ent, ent[0x5a4c]))
        return;
    if ((*reinterpret_cast<u32*>(ent + 0x230) & 1u) != 0)
        return;
    if ((*reinterpret_cast<u32*>(ent + 0x5bfc) & 0x600000u) != 0)
        return;
    ClearNPCSub_140CA31C0(*reinterpret_cast<u8**>(ent + 0x5b48));
}
} // namespace AgS2FSmall2

namespace AgS2FSmall5
{
extern "C"
{
    void BumpAttachSeq_140DC5410(u8* self);
}


// @decomp va=0x140dda650 symbol=Player_SetDualAttachFloat_140DDA650 status=cleaned name=sub_140dda650 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetDualAttachFloat_140DDA650(u8* self, float val)
{
    float* pA = reinterpret_cast<float*>(self + 0x6894);
    if (*pA != val)
    {
        u8* owner = self + 0x6888;
        (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, pA);
        *pA = val;
        BumpAttachSeq_140DC5410(self);
    }
    float* pB = reinterpret_cast<float*>(self + 0x6898);
    if (*pB != val)
    {
        u8* owner = self + 0x6888;
        (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, pB);
        *pB = val;
        BumpAttachSeq_140DC5410(self);
    }
}
} // namespace AgS2FSmall5
