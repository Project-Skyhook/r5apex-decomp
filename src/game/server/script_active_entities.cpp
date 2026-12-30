// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_instance.h"

namespace ServerEntityCollection
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" EntityList g_active_165C4D0C0;
extern "C" void PushObject_141065150(VM*, Value*);

struct Slot
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Slot g_slots_14241F1A8[];

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

}
using namespace ServerEntityCollection;

// @decomp va=0x140c7f9d0 symbol=ScriptCollectActiveEntities_140C7F9D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptCollectActiveEntities_140C7F9D0(VM* vm)
{
    NewArray_141062040(vm, 0);
    for (int i = 0; i < g_active_165C4D0C0.count; ++i)
    {
        u8* item = g_active_165C4D0C0.items[i];
        if (!item)
            continue;
        u32 handle = _mm_cvtsi128_si32(_mm_cvtsi32_si128(*reinterpret_cast<u32*>(item + 8)));
        u8* entity = Resolve(handle);
        _ReadWriteBarrier();
        if (!entity || (entity[0x230] & 1) || entity[0x499])
            continue;
        if (Value* value = GetInstance_140B5EB70(entity))
        {
            alignas(16) Value copy = *value;
            PushObject_141065150(vm, &copy);
            Append_1410621F0(vm, -2);
        }
    }
    return Finish(vm, 1);
}
