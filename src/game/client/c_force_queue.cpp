// @decomp-flags /d2SSAOptimizerCFG-
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/pointer_bits.h"
#include "game/client/entity_handle_lookup.h"
#include "mathlib/vector.h"
#include "tier1/utlvector.h"

namespace PendingForces
{
template<class T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}

static FORCEINLINE byte* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct Force
{
    u32 handle;
    Vector force;
    int hasPoint;
    Vector point;
};

extern "C" CUtlVector<Force> g_Forces_165710440;
extern "C" byte* const g_Physics_1417242E8;
extern "C" void WakeBody_140AA6650(byte*);
extern "C" void UnlinkBody_140AA66A0(byte*);
extern "C" void ForceAtPoint_140AA6450(byte*, float, float, float, float, float, float);

// @decomp va=0x140a86bf0 size=506 symbol=ApplyForces_140A86BF0 status=cleaned name=ApplyForces subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ApplyForces_140A86BF0()
{
    size_t count = g_Forces_165710440.m_Size;
    size_t i = 0;
    if (count != 0)
    {
        byte* physics = PointerOps::ThroughSimd(g_Physics_1417242E8);
        do
        {
            const Force& entry = g_Forces_165710440[int(i)];
            byte* entity = Resolve(entry.handle);
            if (!entity)
                continue;
            byte* object = Field<byte*>(entity, 0x778);
            if (!object)
                continue;
            byte* body = PointerOps::ThroughCarry(Field<byte*>(object, 8));
            byte* world = Field<byte*>(body, 0);
            if (world != Field<byte*>(physics, 0x10))
            {
                byte* owner = Field<byte*>(Field<byte*>(body, 0x270), 0x18);
                if (Resolve(Field<unsigned>(owner, 0x118)))
                    continue;
                WakeBody_140AA6650(body);
            }
            else if (!(Field<int>(body, 0x40) & 4))
            {
                ++Field<int>(world, 0x48);
                UnlinkBody_140AA66A0(body);
                byte* current = PointerOps::ThroughSimd(body);
                --Field<int>(Field<byte*>(current, 0), 0x48);
            }
            const Vector& f = entry.force;
            if (!entry.hasPoint)
            {
                Vector& sum = Field<Vector>(body, 0x1d0);
                float z = f.z;
                float y = f.y;
                float x = sum.x;
                _ReadBarrier();
                x += f.x;
                y += sum.y;
                z += sum.z;
                sum.x = x;
                sum.y = y;
                sum.z = z;
                Field<float>(body, 0xec) = 1.f;
            }
            else
                ForceAtPoint_140AA6450(body, f.x, f.y, f.z, entry.point.x, entry.point.y, entry.point.z);
        } while (++i < count);
    }
    g_Forces_165710440.RemoveAll();
    auto& memory = g_Forces_165710440.m_Memory;
    if (!memory.IsExternallyAllocated())
    {
        if (Force* data = memory.Base())
        {
            MemAlloc_Get()->FreeImpl(data);
            memory.m_pMemory = nullptr;
        }
        memory.m_nAllocationCount = 0;
    }
}
}
