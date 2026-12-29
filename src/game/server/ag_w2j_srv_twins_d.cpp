// Server entity child query and tracked-entity destructor unlink twins.
#include <intrin.h>
#include "tier0/platform.h"

namespace AgW2jSrvTwinsD
{

struct EntHandleEntry
{
    void* entity;
    u32 serial;
    byte reserved[36];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");
extern "C" EntHandleEntry g_Entities_14241F1A8[];

struct ChildEnt;
struct ChildHandle
{
    unsigned value;

    ChildEnt* Get() const
    {
        if (value == ~0u)
            return nullptr;
        EntHandleEntry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        ChildEnt* e = entry.serial == (value >> 16) ? static_cast<ChildEnt*>(entry.entity) : nullptr;
        _ReadWriteBarrier();
        return e;
    }
};

struct ChildEnt
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(ChildEnt*);
    }* methods;
    byte pad[0x314 - 8];
    ChildHandle child, sibling;
};

struct TrackedEnt
{
    void** vtbl;
};

extern "C" void* g_Vtbl_14154AB40[];
extern "C" TrackedEnt** g_Tracked_165D2CC10;
extern "C" int g_TrackedCount_165D2CC28;
extern "C" void BaseEntDtor_140CE49C0(TrackedEnt*);

struct Vec3 { float x, y, z; };
extern "C" void Warning_1408DDB70(const char*);
extern "C" Vec3* TransformPos_140C1C060(Vec3*, void*, Vec3*, void*);

} // namespace AgW2jSrvTwinsD

using namespace AgW2jSrvTwinsD;

// @decomp va=0x140d04300 symbol=HasPlayerChild_140D04300 status=cleaned name=HasPlayerChild_140D04300 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasPlayerChild_140D04300(ChildEnt* entity)
{
    if (entity->methods->IsPlayer(entity))
        return true;
    for (ChildEnt* child = entity->child.Get(); child; child = child->sibling.Get())
    {
        if (HasPlayerChild_140D04300(child))
            return true;
    }
    return false;
}

// @decomp va=0x140e0ddb0 symbol=UnlinkEntDtor_140E0DDB0 status=cleaned name=UnlinkEntDtor_140E0DDB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkEntDtor_140E0DDB0(TrackedEnt* self)
{
    self->vtbl = g_Vtbl_14154AB40;
    int index = -1;
    for (int i = 0; i < g_TrackedCount_165D2CC28; ++i)
    {
        if (g_Tracked_165D2CC10[i] == self)
        {
            index = i;
            break;
        }
    }
    if (index != -1 && g_TrackedCount_165D2CC28 > 0)
    {
        if (index != g_TrackedCount_165D2CC28 - 1)
            g_Tracked_165D2CC10[index] = g_Tracked_165D2CC10[g_TrackedCount_165D2CC28 - 1];
        --g_TrackedCount_165D2CC28;
    }
    BaseEntDtor_140CE49C0(self);
}

// @decomp va=0x140c1f8e0 symbol=ScriptMover_GetPos_140C1F8E0 status=cleaned name=ScriptMover_GetPos_140C1F8E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vec3* ScriptMover_GetPos_140C1F8E0(u8* self, Vec3* outPos)
{
    if (!self[0x15CC])
        Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    u32 h = *reinterpret_cast<u32*>(self + 0x13C4);
    auto resolve = [](u32 handle) -> void* {
        if (handle != 0xFFFFFFFFu)
        {
            EntHandleEntry& e = g_Entities_14241F1A8[static_cast<u16>(handle)];
            if (e.serial == (handle >> 16))
                return e.entity;
        }
        return nullptr;
    };
    if (resolve(h))
    {
        TransformPos_140C1C060(outPos, resolve(h), reinterpret_cast<Vec3*>(self + 0x13C8), nullptr);
        return outPos;
    }
    *outPos = *reinterpret_cast<Vec3*>(self + 0x13C8);
    return outPos;
}
