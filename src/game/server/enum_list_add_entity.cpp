#include "game/server/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "tier1/utlvector.h"

extern "C" void GrowVec_1401E9C50(CUtlVector<u32>*, s64);

namespace
{
struct CBaseEntity;
struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const {
        if (m_Index != 0xffffffffu) {
            u32 i = m_Index;
            if (ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(i)].serial == (i >> 16))
                return reinterpret_cast<CBaseEntity*>(ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(i)].entity);
        }
        return nullptr;
    }
};

struct CBaseEntity {
    void** vtable;
    u32 m_handle; // 0x08
};

struct EntHandleArg {
    u8 pad0[0x08];
    CBaseHandle m_h;
};

struct EnumList {
    u8 pad0[0x08];
    CBaseEntity* m_pIgnore; // 0x08
    CUtlVector<u32> handles; // 0x10
};

}

// @decomp va=0x140e28190 size=158 status=cleaned symbol=EnumList_AddEntity_140E28190 name=sub_140e28190 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 __fastcall EnumList_AddEntity_140E28190(EnumList* self, EntHandleArg* arg) {
    auto saved = PointerOps::ThroughSimd(self);
    auto ent = arg->m_h.Get();
    _ReadWriteBarrier();
    if (!ent || ent == self->m_pIgnore)
        return 0;
    if (reinterpret_cast<bool(__fastcall*)(CBaseEntity*)>(ent->vtable[0x2b8 / 8])(ent))
        return 0;
    u32 h = ent->m_handle;
    s32 idx = saved->handles.m_Size;
    s64 grow = static_cast<s64>(idx + 1) - saved->handles.m_Memory.NumAllocated();
    if (grow > 0) {
        GrowVec_1401E9C50(&saved->handles, grow);
    }
    ++saved->handles.m_Size;
    saved->handles.Base()[idx] = IndexOps::ThroughCarry(h);
    return 0;
}
