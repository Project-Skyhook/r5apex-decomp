// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from fs4_update_animating_batch.cpp ---
namespace src_m0 {
// Server animating batch update and parallel job dispatch.

namespace AnimatingBatch
{
struct Animating
{
    u8 pad[0xb10];
    bool inQueue;
    bool queued;
    u8 pad1[0x1e2];
    bool cf4;
    u8 pad2;
    bool cf6;
    u8 pad3[0x2fd];
    float ff4;
};

struct ConVarInt
{
    u8 pad[0x6c];
    volatile int value;
};

struct Globals
{
    u8 pad[0x10];
    float curtime;
};

struct Job
{
    void* context;
    void (*callback)();
    u8 queue;
    u8 flags;
    u16 reserved;
    u32 count;
    u32 start;
    u32 end;
    u64 state;
    void* next;
    u64 parent;
    u64 refCount;
};

extern "C"
{
    extern Animating** g_QueuePtr_1423A2F20;
    extern u32 g_QueueCount_1423A2F38;
    extern bool g_bUpdating_168590DFF;
    extern int g_nBatchTotal_16951B2A4;
    extern volatile int g_nDeferredCount_16951B2A0;
    extern int g_DeferredList_16951B2C0[];
    extern ConVarInt* g_pThreads_1423A1048;
    extern Globals* g_pGlobals_14D4EC368;
    extern u8 g_QueueId_14D40B3FC;
    extern Job g_Jobs_167EE3E00[];
    extern bool g_bFinished_141721BAA;

    void RunItem_140CCB820(int index);
    void JobEntry_140CCB940();
    u32 AllocateJob_14045CDF0();
    void QueueJob_14045A9D0(u8 queue, u32 index);
    void SignalQueue_14045A700(u8 queue, s64 count);
    void WaitForJob_14045BF20(u32 handle, int flags, s64 timeout);
    void AnimBlend_140C2F830(u8* anim, float curtime, u32 seq);
}

static DECOMP_NOINLINE void ProcessSingle_140CCCE10(Animating* ent)
{
    if (!ent->inQueue)
        return;
    int count = g_QueueCount_1423A2F38;
    int idx = 0;
    Animating** list = g_QueuePtr_1423A2F20;
    while (idx < count)
    {
        if (list[idx] == ent)
            goto rm;
        ++idx;
    }
    idx = -1;
rm:
    if (count > 0)
    {
        if (idx != count - 1)
            list[idx] = list[count - 1];
        --g_QueueCount_1423A2F38;
    }
    ent->inQueue = false;
    ent->queued = false;
}
}
using namespace AnimatingBatch;

// @decomp va=0x140ccbaa0 symbol=UpdateAnimatingBatch_140CCBAA0 status=cleaned name=UpdateAnimatingBatch subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateAnimatingBatch_140CCBAA0()
{
    int count = g_QueueCount_1423A2F38;
    for (int i = count - 1; i >= 0; --i)
    {
        Animating* ent = g_QueuePtr_1423A2F20[i];
        if (ent->ff4 != 0.0f && (!ent->cf4 || ent->cf6))
        {
            ent->queued = false;
        }
        else if (!ent->queued)
        {
            ent->queued = true;
        }
        else
        {
            ProcessSingle_140CCCE10(ent);
        }
    }

    g_bUpdating_168590DFF = true;
    int total = g_QueueCount_1423A2F38;
    g_nBatchTotal_16951B2A4 = total;
    g_nDeferredCount_16951B2A0 = 0;
    int numThreads = g_pThreads_1423A1048->value;
    if (numThreads > 0)
    {
        u8 queue = g_QueueId_14D40B3FC;
        s64 batches = (total + numThreads - 1) / numThreads;
        u32 handle;
        if (batches == 0)
        {
            handle = 0x3000;
        }
        else
        {
            u32 index = AllocateJob_14045CDF0();
            Job& job = g_Jobs_167EE3E00[index];
            job.refCount = 1;
            job.context = nullptr;
            handle = (u32(job.state >> 32) & 0xfffff000) | index | 0x3000;
            job.queue = queue;
            job.flags = 1;
            job.parent = ((u64(handle & 0xffffc000u) << 16) | batches) << 24;
            job.callback = JobEntry_140CCB940;
            job.reserved = 0;
            job.count = 1;
            job.start = 0;
            job.end = 0;
            job.next = nullptr;
            _ReadWriteBarrier();
            QueueJob_14045A9D0(queue, index);
            SignalQueue_14045A700(queue, batches);
        }
        WaitForJob_14045BF20(handle, 0, -1);
    }
    else
    {
        for (int i = 0; i < total; ++i)
            RunItem_140CCB820(i);
    }

    for (int i = 0; i < g_nDeferredCount_16951B2A0; ++i)
    {
        u8* ent = reinterpret_cast<u8*>(g_QueuePtr_1423A2F20[g_DeferredList_16951B2C0[i]]);
        AnimBlend_140C2F830(ent + 0xb60, g_pGlobals_14D4EC368->curtime, *reinterpret_cast<u32*>(ent + 0xda4));
    }

    g_bFinished_141721BAA = true;
}
} // namespace src_m0

// --- Merged from sr12_ai_behavior_ca1b10.cpp ---
namespace src_m1 {
struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void* g_AIParam_1423A3978;

extern "C" void sub_140CA26D0(void* self, s32 a2);
extern "C" void sub_140CA2B10(void* self, s32 a2);
extern "C" void sub_140CA2ED0(void* self, float a2);
extern "C" void sub_140E88480(void* ent);

// @decomp va=0x140ca1b10 symbol=Func_140CA1B10 status=cleaned name=Func_140CA1B10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Func_140CA1B10(u8* self, s32 val)
{
    float fVal = static_cast<float>(val);
    if (*reinterpret_cast<float*>(self + 0x24) != gpGlobals_14D4EC368->m_flCurTime ||
        *reinterpret_cast<float*>(self + 0x20) != fVal)
    {
        volatile s32* pCount = reinterpret_cast<volatile s32*>(self + 0x4F0);
        *pCount = 0;
        using Fn = void (*)(u8*);
        (*reinterpret_cast<Fn**>(self))[0x18 / 8](self);
        sub_140CA26D0(self, val);
        sub_140CA2B10(self, val);
        sub_140CA2ED0(self, *reinterpret_cast<float*>(static_cast<u8*>(g_AIParam_1423A3978) + 0x68));
        *reinterpret_cast<float*>(self + 0x20) = fVal;
        *reinterpret_cast<float*>(self + 0x24) = gpGlobals_14D4EC368->m_flCurTime;
    }
    sub_140E88480(*reinterpret_cast<void**>(self + 0x08));
}
} // namespace src_m1

// --- Merged from sr12_ai_vfunc_ec5770.cpp ---
namespace src_m2 {
// @decomp va=0x140ec5770 symbol=shared_vfunc_ec5770_140EC5770 status=cleaned name=shared_vfunc_ec5770 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float shared_vfunc_ec5770_140EC5770(const u8* self)
{
    float v2 = *reinterpret_cast<const float*>(self + 0xB14);
    float v1 = *reinterpret_cast<const float*>(self + 0x65C8);
    if (v1 > 0.0f && v1 > v2)
        return v1;
    return v2;
}
} // namespace src_m2

// --- Merged from sr12_bullseye_vfunc_62.cpp ---
namespace src_m3 {
struct CEntInfo
{
    void* m_pEntity;
    s32 m_SerialNumber;
    s32 pad_0C;
    u8 pad_10[0x20];
};

extern "C" CEntInfo g_pEntityList_14241F1A8[];

struct CBaseHandle
{
    u32 m_Index;

    void* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfo* info = &g_pEntityList_14241F1A8[m_Index & 0xFFFFu];
        return (info->m_SerialNumber == static_cast<s32>(m_Index >> 16)) ? info->m_pEntity : nullptr;
    }
};

extern "C" void sub_140E87580(void* self, void* dmgInfo, void* a3, void* a4);

// @decomp va=0x140f51510 symbol=CNPC_Bullseye_vfunc_62_140F51510 status=cleaned name=CNPC_Bullseye::vfunc_62 subsys=particles
extern "C" DECOMP_NOINLINE void CNPC_Bullseye_vfunc_62_140F51510(u8* self, u8* dmgInfo, void* a3, void* a4)
{
    if (*reinterpret_cast<const u32*>(self + 0x5B4) & 0x40000u)
    {
        u8* attacker = static_cast<u8*>(reinterpret_cast<CBaseHandle*>(dmgInfo + 0x2C)->Get());
        using IsFn = bool (*)(u8*);
        using ParentFn = u8* (*)(u8*);
        if (!(*reinterpret_cast<IsFn**>(attacker))[0x230 / 8](attacker) ||
            (*reinterpret_cast<ParentFn**>(attacker))[0x3F8 / 8](attacker) != self)
            return;
    }
    sub_140E87580(self, dmgInfo, a3, a4);
}
} // namespace src_m3

// --- Merged from sr12_func_f98610.cpp ---
namespace src_m4 {
struct CEntInfo
{
    void* m_pEntity;
    s32 m_SerialNumber;
    s32 pad_0C;
    u8 pad_10[0x20];
};

extern "C" CEntInfo g_pEntityList_14241F1A8[];

struct CBaseHandle
{
    u32 m_Index;

    void* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfo* info = &g_pEntityList_14241F1A8[m_Index & 0xFFFFu];
        return (info->m_SerialNumber == static_cast<s32>(m_Index >> 16)) ? info->m_pEntity : nullptr;
    }
};

extern "C" void sub_14103F630(void* a1, void* a2);
extern "C" void sub_14103F8F0(void* a1, void* a2, void* a3);

// @decomp va=0x140f98610 symbol=Func_140F98610 status=cleaned name=Func_140F98610 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_140F98610(void* unused, u8* ent, void* a3, void* a4)
{
    if (ent)
    {
        if (!ent[0x6106])
            sub_14103F630(reinterpret_cast<CBaseHandle*>(ent + 0x6340)->Get(), a3);
        sub_14103F8F0(ent, ent, a4);
    }
    else
    {
        sub_14103F630(unused, a4);
    }
}
} // namespace src_m4

// --- Merged from sr12_pack_handle_7db520.cpp ---
namespace src_m5 {
struct CPackedHandle
{
    u32 m_Index;

    int GetEntryIndex() const
    {
        return (m_Index == 0xFFFFFFFFu) ? 0xFFFF : static_cast<int>(m_Index & 0xFFFFu);
    }

    int GetSerialNumber() const
    {
        return static_cast<int>(m_Index >> 16);
    }
};

// @decomp va=0x1407db520 symbol=PackEntityHandle_1407DB520 status=cleaned name=PackEntityHandle subsys=animation
extern "C" DECOMP_NOINLINE u32 PackEntityHandle_1407DB520(const u8* ent)
{
    CPackedHandle h = { ent ? *reinterpret_cast<const u32*>(ent + 8) : 0xFFFFFFFFu };
    return h.GetEntryIndex() | ((h.GetSerialNumber() & 0x3FF) << 14);
}
} // namespace src_m5

// --- Merged from sr12_player_anim_stop_gesture.cpp ---
namespace src_m6 {
struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
    u8 pad_14[0x78 - 0x14];
    u16* m_pEdictFlags;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void sub_140BFBF50(void* self, s32 slot);

// @decomp va=0x140bfb7a0 symbol=CPlayer_Anim_StopGesture_140BFB7A0 status=cleaned name=CPlayer::Anim_StopGesture subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_Anim_StopGesture_140BFB7A0(u8* self, s32 slot, float val)
{
    if (val <= 0.0f)
    {
        sub_140BFBF50(self, slot);
        return;
    }
    s16 idx = *reinterpret_cast<const s16*>(self + 0x58);
    if (idx != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->m_pEdictFlags + idx + 0x20), 0x200);
    *reinterpret_cast<float*>(self + 0x61B4 + static_cast<s64>(slot) * 4) = gpGlobals_14D4EC368->m_flCurTime;
    s16 idx2 = *reinterpret_cast<const s16*>(self + 0x58);
    if (idx2 != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->m_pEdictFlags + idx2 + 0x20), 0x200);
    *reinterpret_cast<float*>(self + 0x61D4 + static_cast<s64>(slot) * 4) = val;
}
} // namespace src_m6

// --- Merged from sr12_weaponx_attack_dir_1010110.cpp ---
namespace src_m7 {
struct Vec3
{
    float x;
    float y;
    float z;
};

struct CEntInfo
{
    void* m_pEntity;
    s32 m_SerialNumber;
    s32 pad_0C;
    u8 pad_10[0x20];
};

struct CBaseHandle
{
    u32 m_Index;

    bool IsValid() const { return m_Index != 0xFFFFFFFFu; }
    u32 GetEntryIndex() const { return m_Index & 0xFFFFu; }
    s32 GetSerialNumber() const { return static_cast<s32>(m_Index >> 16); }

    void* Get() const;
};

extern "C" CEntInfo g_pEntityList_14241F1A8[];
extern "C" Vec3 g_VecZero_167215060;

extern "C" void sub_140BF4FC0(void* player, Vec3* outAngles);
extern "C" void sub_14042C150(const Vec3* angles, Vec3* outFwd);
extern "C" void sub_1408DDB70(const char* fmt, ...);

inline void* CBaseHandle::Get() const
{
    if (!IsValid())
        return nullptr;
    CEntInfo* info = &g_pEntityList_14241F1A8[GetEntryIndex()];
    if (info->m_SerialNumber != GetSerialNumber())
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x141010110 symbol=CWeaponX_GetAttackDirection_141010110 status=cleaned name=CWeaponX::GetAttackDirection subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* CWeaponX_GetAttackDirection_141010110(u8* self, Vec3* out)
{
    using IsPlayerFn = bool (*)(u8*);
    u8* owner = static_cast<u8*>(reinterpret_cast<CBaseHandle*>(self + 0x11F0)->Get());
    if (owner && (*reinterpret_cast<IsPlayerFn**>(owner))[0x2E8 / 8](owner))
    {
        Vec3 ang, fwd;
        sub_140BF4FC0(owner, &ang);
        sub_14042C150(&ang, &fwd);
        *out = fwd;
    }
    else
    {
        sub_1408DDB70("This only works on player owned weapons");
        *out = g_VecZero_167215060;
    }
    return out;
}
} // namespace src_m7
