// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/quaternion_multiply.h"
#include "tier0/pointer_bits.h"

namespace
{
static DECOMP_NOINLINE void QuaternionMultiply_14042E2F0(const Quaternion& p, const Quaternion& q, Quaternion& qt)
{
    if (&p == &qt)
    {
        Quaternion tmp = p;
        QuaternionMultiply_14042E2F0(tmp, q, qt);
        return;
    }
    QuaternionMath::MultiplyDistinct(p, q, qt);
}

struct Entity
{
    byte reserved[0x741];
    byte hasEdict;
    u16 edict;
    byte reserved744[0x19a];
    u16 queueIndex;
    byte reserved8E0[0x538];
    float finish;
    Vector offset;
    Vector angularDrift;
    Quaternion rotation;
    byte reservedE44[0x50];
    int frame;
};
static_assert(offsetof(Entity, frame) == 0xe94, "Frame offset");

struct EdictState
{
    byte reserved[4];
    unsigned flags;
    byte reserved08[8];
};
struct Globals
{
    byte reserved[0x10];
    float time;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" int g_ClientFrame_14D4138D4;
extern "C" volatile long g_DirtyEdictCount_16447ABE8;
extern "C" volatile long g_PendingCameraCount_168020958;
extern "C" byte g_ModuleBase_140000000[];

constexpr size_t kEdictStates = 0x24352b60;
constexpr size_t kDirtyEdictQueue = 0x24476be8;
constexpr size_t kPendingCameraQueue = 0x28020960;

static FORCEINLINE void AddComponents(Vector& out, const Vector& delta)
{
    out.x = out.x + delta.x;
    out.y = delta.y + out.y;
    out.z = delta.z + out.z;
}
}

// @decomp va=0x1405f9190 symbol=AddClientEntityOffset_1405F9190 status=cleaned name=AddClientEntityOffset subsys=client_entities
extern "C" DECOMP_NOINLINE void AddClientEntityOffset_1405F9190(
    Entity* self, const Vector* delta, const Quaternion* quaternion, const Vector* drift, float duration)
{
    AddComponents(self->offset, *delta);
    QuaternionMultiply_14042E2F0(self->rotation, *quaternion, self->rotation);

    AddComponents(self->angularDrift, *drift);

    const Globals* globals = g_Globals_14171F448;
    float finish = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(self->finish), _mm_load_ss(&globals->time)));
    self->frame = g_ClientFrame_14D4138D4 - 1;
    self->finish = finish + duration;

    if (self->hasEdict)
    {
        const u16 index = self->edict;
        auto* edicts = reinterpret_cast<EdictState*>(g_ModuleBase_140000000 + kEdictStates);
        const auto flags = edicts[index].flags;
        if (!(flags & 0x200000u))
        {
            edicts[index].flags = flags | 0x200000u;
            const long slot = _InterlockedExchangeAdd(&g_DirtyEdictCount_16447ABE8, 1);
            auto* queue = reinterpret_cast<u16*>(g_ModuleBase_140000000 + kDirtyEdictQueue);
            queue[slot] = index;
        }
    }
    if (self->queueIndex == 0xffffu)
    {
        const long slot = _InterlockedExchangeAdd(&g_PendingCameraCount_168020958, 1);
        u64 index;
        _addcarry_u64(0, static_cast<s64>(slot), 0, &index);
        auto* queue = reinterpret_cast<Entity**>(g_ModuleBase_140000000 + kPendingCameraQueue);
        queue[index] = PointerOps::ThroughSimd(self);
        self->queueIndex = static_cast<u16>(slot);
    }
}
