// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include <stddef.h>
#include <stdint.h>
#include "tier0/platform.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>

// --- Merged from sh_combat_ops_fpprecise_19.cpp ---
namespace ag_u0 {
// Weapons and combat origin-refresh helpers.


typedef unsigned char u8;
typedef unsigned int u32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace WpnUOrigW3I {

extern "C" {
void __fastcall UpdateOrigin_140D00790_w3iuo(u8* self);
void __fastcall SyncState_140BCE560_w3iuo(u8* self);
}

static __forceinline void EnsureOrigin(u8* self) {
    if ((static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 0xb)) & 1) {
        UpdateOrigin_140D00790_w3iuo(self);
    }
}

} // namespace WpnUOrigW3I

using namespace WpnUOrigW3I;

// @decomp va=0x140faa670 size=91 status=cleaned symbol=Shared_SyncSavedOrigin_w3i
extern "C" DECOMP_NOINLINE void Shared_SyncSavedOrigin_w3i(u8* self) {
    if (self[0x23e6] != 0) {
        return;
    }
    EnsureOrigin(self);
    *reinterpret_cast<u32*>(self + 0x23f4) = *reinterpret_cast<u32*>(self + 0x450);
    *reinterpret_cast<u32*>(self + 0x23f8) = *reinterpret_cast<u32*>(self + 0x454);
    *reinterpret_cast<u32*>(self + 0x23fc) = *reinterpret_cast<u32*>(self + 0x458);
    SyncState_140BCE560_w3iuo(self);
}

// @decomp va=0x140faa6d0 size=144 status=cleaned symbol=Entity_MovedBeyondThreshold_w3i
extern "C" DECOMP_NOINLINE u8 Entity_MovedBeyondThreshold_w3i(u8* self) {
    if (*reinterpret_cast<float*>(self + 0x1204) > 0.0f) {
        EnsureOrigin(self);
        float r = *reinterpret_cast<float*>(self + 0x1204);
        float dx = *reinterpret_cast<float*>(self + 0x450) - *reinterpret_cast<float*>(self + 0x238c);
        float dy = *reinterpret_cast<float*>(self + 0x454) - *reinterpret_cast<float*>(self + 0x2390);
        float dz = *reinterpret_cast<float*>(self + 0x458) - *reinterpret_cast<float*>(self + 0x2394);
        if ((dy * dy + dx * dx + dz * dz) > (r * r)) {
            return 1;
        }
    }
    return 0;
}
} // namespace ag_u0

// --- Merged from sh_combat_ops_fpprecise_2.cpp ---
namespace ag_u1 {
// Source Engine: Weapon custom activity progress lookup.

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime;
};

struct StudioModelHeader
{
    uint8_t pad_0000[0xc0];
    int32_t m_numSeq; // 0xc0
};

struct StudioSeqData
{
    uint8_t pad_0000[0x20];
    int32_t m_numSeq; // 0x20
};

struct StudioHdr
{
    uint8_t pad_0000[0x8];
    StudioModelHeader* m_pStudioHdr; // 0x08
    StudioSeqData* m_pSeqData;       // 0x10
};

struct ModelProvider
{
    void** vtable;
};

struct ClientWeaponAnim
{
    uint8_t pad_0000[0x10];
    ModelProvider m_provider;    // 0x10
    uint8_t pad_0018[0xf1c];
    uint8_t m_poseParams[0x1ac]; // 0xf34
    StudioHdr* m_pStudioHdr;     // 0x10e0
    uint8_t pad_10e8[0x26c];
    int32_t m_customAct;         // 0x1354
    int32_t m_customActSeq;      // 0x1358
    uint8_t pad_135c[0x4];
    float m_customActEndTime;    // 0x1360
};
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" void Msg_Warn_1408DDB70(const char* fmt, ...);
extern "C" void CBaseAnimating_LockStudioHdr_1407CA870(ClientWeaponAnim* self);
extern "C" float Studio_GetSequenceDuration_1401D6100(StudioHdr* hdr, int32_t seq, const void* poseParams);

static FORCEINLINE StudioHdr* GetModelPtr(ClientWeaponAnim* self)
{
    if (!self->m_pStudioHdr)
    {
        if (reinterpret_cast<void*(*)(ModelProvider*)>(self->m_provider.vtable[0x58 / 8])(&self->m_provider))
            CBaseAnimating_LockStudioHdr_1407CA870(self);
    }
    return self->m_pStudioHdr;
}

// @decomp va=0x140a3c320 symbol=Weapon_GetCustomActivityFraction_140A3C320 status=cleaned name=Weapon_GetCustomActivityFraction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetCustomActivityFraction_140A3C320(
    ClientWeaponAnim* self)
{
    if (self->m_customAct == -1)
    {
        Msg_Warn_1408DDB70("Weapon is not in a custom activity");
        return 0.0f;
    }

    float remaining = self->m_customActEndTime - gpGlobals_Client_14171F448->curtime;
    int32_t seq = self->m_customActSeq;
    StudioHdr* hdr = GetModelPtr(self);

    float duration;
    if (hdr && seq < (!hdr->m_pSeqData ? hdr->m_pStudioHdr->m_numSeq : hdr->m_pSeqData->m_numSeq) && seq >= 0)
        duration = Studio_GetSequenceDuration_1401D6100(hdr, seq, self->m_poseParams);
    else
        duration = 0.1f;

    return 1.0f - (remaining / duration);
}
} // namespace ag_u1

// --- Merged from sh_combat_ops_fpprecise_20.cpp ---
namespace ag_u2 {
// Weapons and combat origin-sync and target visibility helpers.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace WpnUOrig2W3I {

struct Vec3 {
    float x, y, z;
};

struct EntSlot48 {
    u8* ent;
    u32 serial;
    u8 pad0c[0x24];
};

struct StateFlag6C {
    u8 pad00[0x6c];
    s32 flag;
};

struct Globals44 {
    u8 pad00[0x44];
    float interval;
};

extern "C" {
extern StateFlag6C* g_pStateA_1423405F8_w3iu2;
extern StateFlag6C* g_pTickInfo_1427B6CF8_w3iu2;
extern Globals44* g_pGlobals_1414EC308_w3iu2;
extern EntSlot48 g_EntList48_14241F1A8_w3iu2[];
extern u8 g_EventQueue_1427C9E70_w3iu2[];
void __fastcall UpdateOrigin_140D00790_w3iu2(u8* self);
u8 __fastcall PlayerCanSync_140DE4B10_w3iu2(u8* player);
void __fastcall EnqueueEvent_1401E97E0_w3iu2(void* q, u8** pEnt);
const Vec3* __fastcall InfoGetPos_140B38600_w3iu2(void* info);
}

static __forceinline void EnsureOrigin(u8* self) {
    if ((static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 0xb)) & 1) {
        UpdateOrigin_140D00790_w3iu2(self);
    }
}

static __forceinline u8* LookupEnt48(u32 h) {
    if (h != 0xffffffffu) {
        u64 idx = static_cast<u16>(h);
        EntSlot48* list = g_EntList48_14241F1A8_w3iu2;
        if (list[idx].serial == (h >> 16)) {
            return list[idx].ent;
        }
    }
    return nullptr;
}

} // namespace WpnUOrig2W3I

using namespace WpnUOrig2W3I;

// @decomp va=0x140faa560 size=270 status=cleaned symbol=Entity_TryQueueOriginSync_w3i
extern "C" DECOMP_NOINLINE void Entity_TryQueueOriginSync_w3i(u8* self) {
    if (!g_pStateA_1423405F8_w3iu2->flag) {
        return;
    }
    u8* owner = LookupEnt48(*reinterpret_cast<u32*>(self + 0x3a0));
    void** vt = *reinterpret_cast<void***>(owner);
    if (!reinterpret_cast<u8 (__fastcall*)(void*)>(vt[0x2e8 / 8])(owner)) {
        return;
    }
    EnsureOrigin(self);
    *reinterpret_cast<u32*>(self + 0x23f4) = *reinterpret_cast<u32*>(self + 0x450);
    *reinterpret_cast<u32*>(self + 0x23f8) = *reinterpret_cast<u32*>(self + 0x454);
    *reinterpret_cast<u32*>(self + 0x23fc) = *reinterpret_cast<u32*>(self + 0x458);
    if (owner[0x6104] && PlayerCanSync_140DE4B10_w3iu2(owner) && self[0x308]) {
        self[0x23e6] = 1;
        u8* p = self;
        EnqueueEvent_1401E97E0_w3iu2(g_EventQueue_1427C9E70_w3iu2, &p);
        float dt = static_cast<float>(g_pTickInfo_1427B6CF8_w3iu2->flag) * g_pGlobals_1414EC308_w3iu2->interval;
        float base = *reinterpret_cast<float*>(*reinterpret_cast<u8**>(owner + 0x6578) + 8);
        *reinterpret_cast<float*>(self + 0x23e8) = dt + base;
    }
}

// @decomp va=0x14102f100 size=388 status=cleaned symbol=CNPC_Titan_vfunc430_w3i
extern "C" DECOMP_NOINLINE u8 CNPC_Titan_vfunc430_w3i(u8* self) {
    u8* target = LookupEnt48(*reinterpret_cast<u32*>(self + 0x5b98));
    void** vt = *reinterpret_cast<void***>(self);
    void* info = reinterpret_cast<void* (__fastcall*)(void*)>(vt[0x3f8 / 8])(self);
    if (!info) {
        return 0;
    }
    EnsureOrigin(self);
    EnsureOrigin(target);
    float dx = *reinterpret_cast<float*>(target + 0x450) - *reinterpret_cast<float*>(self + 0x450);
    float dy = *reinterpret_cast<float*>(target + 0x454) - *reinterpret_cast<float*>(self + 0x454);
    float dz = *reinterpret_cast<float*>(target + 0x458) - *reinterpret_cast<float*>(self + 0x458);
    float distSq = dy * dy + dx * dx + dz * dz;
    float maxR = *reinterpret_cast<float*>(self + 0x5ba0);
    if (distSq < 90000.0f || distSq > maxR * maxR * 1.4f) {
        return 0;
    }
    const Vec3* p = InfoGetPos_140B38600_w3iu2(info);
    float px = p->x - *reinterpret_cast<float*>(self + 0x450);
    float py = p->y - *reinterpret_cast<float*>(self + 0x454);
    float pz = p->z - *reinterpret_cast<float*>(self + 0x458);
    if ((px * dx + py * dy + pz * dz) < 0.0f) {
        return 0;
    }
    return 1;
}
} // namespace ag_u2

// --- Merged from sh_combat_ops_fpprecise_21.cpp ---
namespace ag_u3 {
// Weapons and combat server player origin query helper.

namespace WpnUOrigW3J {

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern Vec3 g_VecZero_1427215060_w3juo;
void __cdecl Warn_1408DDB70_w3juo(const char* fmt, ...);
void __fastcall UpdateOrigin_140D00790_w3juo(u8* self);
}

static FORCEINLINE void EnsureOrigin(u8* self) {
    if ((static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 0xb)) & 1) {
        UpdateOrigin_140D00790_w3juo(self);
    }
}

} // namespace WpnUOrigW3J

using namespace WpnUOrigW3J;

// @decomp va=0x141012ee0 size=121 status=cleaned symbol=Wpn_GetPlayerOrigin_w3j
extern "C" DECOMP_NOINLINE Vec3* Wpn_GetPlayerOrigin_w3j(void*, Vec3* out, u8* player) {
    Vec3 res;
    if (player && (*reinterpret_cast<bool (__fastcall**)(void*)>(*reinterpret_cast<u8**>(player) + 0x2e8))(player)) {
        EnsureOrigin(player);
        res = *reinterpret_cast<Vec3*>(player + 0x450);
    } else {
        Warn_1408DDB70_w3juo("No player given");
        res = g_VecZero_1427215060_w3juo;
    }
    *out = res;
    return out;
}
} // namespace ag_u3

// --- Merged from sh_combat_ops_fpprecise_3.cpp ---
namespace ag_u4 {
// Source Engine: Triangle barycentric boundary hit test with edge flags.

namespace
{
struct EdgeTestNode
{
    uint8_t pad_0000[0x30];
    uint32_t m_edgeFlags;
};

static FORCEINLINE bool AbsLE(float v, float eps)
{
    return static_cast<float>(fabs(static_cast<double>(v))) <= eps;
}
} // namespace

// @decomp va=0x140a709f0 symbol=Combat_BarycentricEdgeTest_140A709F0 status=cleaned name=Combat_BarycentricEdgeTest subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Combat_BarycentricEdgeTest_140A709F0(
    const EdgeTestNode* node,
    float u,
    float v)
{
    const float eps = FLT_EPSILON;
    const uint32_t edgeFlags = node->m_edgeFlags;

    if (!(edgeFlags & 0x04) && AbsLE(u, eps))
    {
        if ((edgeFlags & 0x08) && AbsLE(v, eps))
            return true;
        if ((edgeFlags & 0x20) && AbsLE(v - 1.0f, eps))
            return true;
        return false;
    }

    if (!(edgeFlags & 0x01) && AbsLE(v, eps))
    {
        if ((edgeFlags & 0x08) && AbsLE(u, eps))
            return true;
        if ((edgeFlags & 0x10) && AbsLE(u - 1.0f, eps))
            return true;
        return false;
    }

    if (!(edgeFlags & 0x02) && AbsLE((u + v) - 1.0f, eps))
    {
        if ((edgeFlags & 0x10) && AbsLE(v, eps))
            return true;
        if ((edgeFlags & 0x20) && AbsLE(u, eps))
            return true;
        return false;
    }

    return true;
}
} // namespace ag_u4

// --- Merged from sh_combat_ops_fpprecise_4.cpp ---
namespace ag_u5 {
// Source Engine: Weapon burst/magazine clip count calculation (client and server).

namespace
{
struct ClientClipTarget
{
    void** vtable;
    uint8_t pad_0008[0x508];
    int32_t m_shotsRemaining; // 0x510
};

struct ServerClipTarget
{
    void** vtable;
    uint8_t pad_0008[0x480];
    int32_t m_shotsRemaining; // 0x488
};

struct ClientWeaponClipState
{
    uint8_t pad_0000[0x1bf0];
    int32_t m_clipSizeMode0; // 0x1bf0
    int32_t m_clipSizeMode1; // 0x1bf4
    uint8_t pad_1bf8[0x7e8];
    float m_costMode0;       // 0x23e0
    float m_costMode1;       // 0x23e4
    float m_altScale;        // 0x23e8
    uint8_t pad_23ec[0x4];
    int32_t m_maxCountBase;  // 0x23f0
    int32_t m_maxCountAlt;   // 0x23f4
    uint8_t pad_23f8[0x68];
    float m_extraTimer;      // 0x2460
    uint8_t pad_2464[0x4];
    float m_extraScale;      // 0x2468
};

struct ServerWeaponClipState
{
    uint8_t pad_0000[0x1b60];
    int32_t m_clipSizeMode0; // 0x1b60
    int32_t m_clipSizeMode1; // 0x1b64
    uint8_t pad_1b68[0x7e8];
    float m_costMode0;       // 0x2350
    float m_costMode1;       // 0x2354
    float m_altScale;        // 0x2358
    uint8_t pad_235c[0x4];
    int32_t m_maxCountBase;  // 0x2360
    int32_t m_maxCountAlt;   // 0x2364
    uint8_t pad_2368[0x68];
    float m_extraTimer;      // 0x23d0
    uint8_t pad_23d4[0x4];
    float m_extraScale;      // 0x23d8
};

typedef bool (*UseAltScaleFn)(void* target);
typedef int (*GetModeFn)(void* target);

static FORCEINLINE float FloatMax(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float FloatMin(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float ClampClipCount(float val, int maxCount)
{
    float lo = FloatMax(val, 1.0f);
    float hi = static_cast<float>(maxCount < 1 ? 1 : maxCount);
    return FloatMin(lo, hi);
}
} // namespace

// @decomp va=0x1409f5f60 symbol=Weapon_ComputeClipCount_Client_1409F5F60 status=cleaned name=Weapon_ComputeClipCount_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_ComputeClipCount_Client_1409F5F60(
    const ClientWeaponClipState* self,
    ClientClipTarget* target)
{
    float scale = 1.0f;
    if (reinterpret_cast<UseAltScaleFn>(target->vtable[0x598 / 8])(target))
        scale = self->m_altScale;

    if (self->m_extraTimer > 0.0f)
        scale *= self->m_extraScale;

    float result = 0.0f;
    int mode = reinterpret_cast<GetModeFn>(target->vtable[0xb0 / 8])(target);
    switch (mode)
    {
    case 0:
        result = self->m_costMode0;
        if (result < 0.0f)
            result = ceilf(static_cast<float>(target->m_shotsRemaining) / (static_cast<float>(self->m_clipSizeMode0) * scale));
        break;
    case 1:
        result = self->m_costMode1;
        if (result < 0.0f)
            result = ceilf(static_cast<float>(target->m_shotsRemaining) / (static_cast<float>(self->m_clipSizeMode1) * scale));
        break;
    default:
        break;
    }

    int maxCount = self->m_maxCountAlt > 0 ? self->m_maxCountAlt : self->m_maxCountBase;
    return ClampClipCount(result, maxCount);
}

// @decomp va=0x140fb88e0 symbol=Weapon_ComputeClipCount_Server_140FB88E0 status=cleaned name=Weapon_ComputeClipCount_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_ComputeClipCount_Server_140FB88E0(
    const ServerWeaponClipState* self,
    ServerClipTarget* target)
{
    float scale = 1.0f;
    if (reinterpret_cast<UseAltScaleFn>(target->vtable[0x230 / 8])(target))
        scale = self->m_altScale;

    if (self->m_extraTimer > 0.0f)
        scale *= self->m_extraScale;

    float result = 0.0f;
    int mode = reinterpret_cast<GetModeFn>(target->vtable[0x470 / 8])(target);
    switch (mode)
    {
    case 0:
        result = self->m_costMode0;
        if (result < 0.0f)
            result = ceilf(static_cast<float>(target->m_shotsRemaining) / (static_cast<float>(self->m_clipSizeMode0) * scale));
        break;
    case 1:
        result = self->m_costMode1;
        if (result < 0.0f)
            result = ceilf(static_cast<float>(target->m_shotsRemaining) / (static_cast<float>(self->m_clipSizeMode1) * scale));
        break;
    default:
        break;
    }

    int maxCount = self->m_maxCountAlt > 0 ? self->m_maxCountAlt : self->m_maxCountBase;
    return ClampClipCount(result, maxCount);
}
} // namespace ag_u5

// --- Merged from sh_combat_ops_fpprecise_5.cpp ---
namespace ag_u6 {
// Source Engine: Recursive physics constraint graph mass accumulation.

namespace
{
struct ConstraintDef
{
    uint8_t pad_0000[0x28];
    void* m_pType; // 0x28
};

struct GraphEdge
{
    ConstraintDef* m_pDef; // 0x00
    struct GraphNode* m_pNode; // 0x08
    GraphEdge* m_pNext;    // 0x10
};

struct GraphNode
{
    uint8_t pad_0000[0x48];
    GraphEdge* m_pEdges;   // 0x48
    uint8_t pad_0050[0xb0];
    float m_mass;          // 0x100
};
} // namespace

extern "C" uint8_t g_ConstraintTypeA_14172C168[];
extern "C" uint8_t g_ConstraintTypeB_14172C048[];

// @decomp va=0x140a84880 symbol=Phys_AccumulateConnectedMass_140A84880 status=cleaned name=Phys_AccumulateConnectedMass subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Phys_AccumulateConnectedMass_140A84880(
    int32_t maxDepth,
    const GraphNode* targetNode,
    const GraphNode* curNode,
    const GraphNode* prevNode)
{
    if (--maxDepth < 0)
        return -1.0f;

    float totalMass = curNode->m_mass;
    for (GraphEdge* edge = curNode->m_pEdges; edge != nullptr; edge = edge->m_pNext)
    {
        GraphNode* nextNode = edge->m_pNode;
        if (nextNode == prevNode)
            continue;
        if (nextNode == targetNode)
            return -1.0f;

        void* type = edge->m_pDef->m_pType;
        if (!type || type == g_ConstraintTypeA_14172C168 || type == g_ConstraintTypeB_14172C048)
            continue;

        if (!nextNode)
            return 3.402823466e+38f;

        float subMass = Phys_AccumulateConnectedMass_140A84880(maxDepth, targetNode, nextNode, curNode);
        if (subMass == 3.402823466e+38f || subMass <= 0.0f)
            return subMass;

        totalMass += subMass;
    }

    return totalMass;
}
} // namespace ag_u6

// --- Merged from sh_combat_ops_fpprecise_6.cpp ---
namespace ag_u7 {
// Source Engine: Server weapon charge-timer reset mutator with edict dirty flag.

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x78];
    int16_t* edictFlags; // 0x78
};

struct ServerWeaponChargeTimer
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x14ee];
    float m_chargeTimer;  // 0x1548
    uint8_t pad_154c[0x5c4];
    float m_chargeRate;   // 0x1b10
};
} // namespace

extern "C" ServerGlobals* g_Globals_14D4EC368;

// @decomp va=0x14101d9c0 symbol=Weapon_ResetChargeTimer_Server_14101D9C0 status=cleaned name=Weapon_ResetChargeTimer_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ResetChargeTimer_Server_14101D9C0(ServerWeaponChargeTimer* self)
{
    if (self->m_chargeRate <= 0.0f)
        return;

    if (self->m_chargeTimer != -2.0f)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
        self->m_chargeTimer = -2.0f;
    }
}
} // namespace ag_u7

// --- Merged from sh_combat_ops_fpprecise_7.cpp ---
namespace ag_u8 {
// Source Engine: Weapon smoothstep ramp curve evaluation (client and server).

namespace
{
struct ClientWeaponCurve
{
    uint8_t pad_0000[0x1420];
    float m_duration; // 0x1420
    float m_endTime;  // 0x1424
};

struct ServerWeaponCurve
{
    uint8_t pad_0000[0x1310];
    float m_duration; // 0x1310
    float m_endTime;  // 0x1314
};

static FORCEINLINE float FloatMax(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float FloatMin(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float Clamp(float val, float lo, float hi)
{
    return FloatMin(FloatMax(val, lo), hi);
}

static FORCEINLINE float EvalSmoothstep(float time, float endTime, float duration)
{
    if (duration <= 0.0f)
        return 1.0f;
    float t = Clamp((time - (endTime - duration)) / duration, 0.0f, 1.0f);
    return (t * t) * (3.0f - (2.0f * t));
}
} // namespace

// @decomp va=0x140a5b3c0 symbol=Weapon_EvalSmoothstep_Client_140A5B3C0 status=cleaned name=Weapon_EvalSmoothstep_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_EvalSmoothstep_Client_140A5B3C0(
    const ClientWeaponCurve* self,
    float time)
{
    return EvalSmoothstep(time, self->m_endTime, self->m_duration);
}

// @decomp va=0x14101ef30 symbol=Weapon_EvalSmoothstep_Server_14101EF30 status=cleaned name=Weapon_EvalSmoothstep_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_EvalSmoothstep_Server_14101EF30(
    const ServerWeaponCurve* self,
    float time)
{
    return EvalSmoothstep(time, self->m_endTime, self->m_duration);
}
} // namespace ag_u8

// --- Merged from sh_combat_ops_fpprecise_8.cpp ---
namespace ag_u9 {
// Source Engine: Client weapon active timing window predicate.

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime; // 0x28
};

struct ClientWeaponWindow
{
    uint8_t pad_0000[0x1304];
    float m_startTime;  // 0x1304
    uint8_t pad_1308[0x594];
    float m_duration;   // 0x189c
    uint8_t pad_18a0[0x2e7];
    uint8_t m_bEnabled; // 0x1b87
};
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;

// @decomp va=0x140a504b0 symbol=Weapon_IsInActiveWindow_Client_140A504B0 status=cleaned name=Weapon_IsInActiveWindow_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsInActiveWindow_Client_140A504B0(
    const ClientWeaponWindow* self)
{
    if (!self->m_bEnabled)
        return false;
    float start = self->m_startTime;
    return (start + self->m_duration) > gpGlobals_Client_14171F448->curtime && start != 0.0f;
}
} // namespace ag_u9
