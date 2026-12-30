#include "game/server/entity_handle_lookup.h"

namespace EntityTrigger
{
struct BaseEntity
{
    void** vtbl;
    byte pad08[0x1680];
    byte m_sub1688[0x54]; // +0x1688
    u32 m_hTarget;        // +0x16dc
};

extern "C" void ClearSlot_140B53FF0(BaseEntity* self, u32 idx);
extern "C" bool CheckTarget_140B51F80(void* sub, BaseEntity* target);
extern "C" bool CanTrigger_140CD75D0(BaseEntity* self, BaseEntity* target);
extern "C" void Finish_140CDADD0(BaseEntity* self);

static __forceinline BaseEntity* LookupEntity(const u32& handle)
{
    if (handle != 0xffffffffu)
    {
        auto* info = &ServerHandles::g_EntInfoList_14241F1A8[handle & 0xffffu];
        if (info->serial == (handle >> 16))
            return reinterpret_cast<BaseEntity*>(info->entity);
    }
    return nullptr;
}
} // namespace EntityTrigger

// @decomp va=0x140cd8070 size=201 symbol=TriggerAndFinish_140CD8070 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerAndFinish_140CD8070(EntityTrigger::BaseEntity* self, void* arg)
{
    using namespace EntityTrigger;
    for (u64 i = 0; i < 3; ++i)
        ClearSlot_140B53FF0(self, static_cast<u32>(i));

    BaseEntity* target = LookupEntity(self->m_hTarget);
    target = CheckTarget_140B51F80(self->m_sub1688, target) ? target : nullptr;
    if (CanTrigger_140CD75D0(self, target))
    {
        using UseFn = void (*)(BaseEntity*, BaseEntity*, void*, void*, void*, void*);
        reinterpret_cast<UseFn>(self->vtbl[0xa00 / 8])(self, target, nullptr, arg, nullptr, nullptr);
    }
    Finish_140CDADD0(self);
}
