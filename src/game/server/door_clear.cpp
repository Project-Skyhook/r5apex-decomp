// @decomp-ltcg
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"

namespace {
struct CBaseEntity;

struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct CBaseHandle {
    u32 m_Index;
    __forceinline bool IsValid() const;
    __forceinline CBaseEntity* GetNoInvalid() const;
};

struct HandlePair {
    u32 m_key;
    CBaseHandle m_h;
};

struct HandleVecD7 {
    s32 m_count;       // 0x00
    u32 m_pad04;
    HandlePair* m_data;// 0x08
    u64 m_cap;         // 0x10
    s64 m_grow;        // 0x18
    s32 m_size20;      // 0x20
};

struct ServerList {
    void* methods;
    CEntInfo entries[65536];
};
static_assert(offsetof(ServerList, entries) == 8, "Server entity list header");

extern "C" ServerList g_ServerList_14241F1A0;
extern "C" void UTIL_Remove_140e37010(void* entity);

__forceinline bool CBaseHandle::IsValid() const {
    if (m_Index == 0xffffffffu)
        return false;
    CEntInfo* e = &g_ServerList_14241F1A0.entries[static_cast<u16>(m_Index)];
    return e->m_serialNumber == (m_Index >> 16) && e->m_pEntity != nullptr;
}

__forceinline CBaseEntity* CBaseHandle::GetNoInvalid() const {
    CEntInfo* e = &g_ServerList_14241F1A0.entries[static_cast<u16>(m_Index)];
    return (e->m_serialNumber != (m_Index >> 16)) ? nullptr : e->m_pEntity;
}

} // namespace

// @decomp va=0x140d7ad70 size=233 status=cleaned symbol=DoorClear_140d7ad70
extern "C" void __fastcall DoorClear_140d7ad70(HandleVecD7* self) {
    for (s32 i = 0; i < self->m_count; ++i) {
        CBaseHandle h = self->m_data[i].m_h;
        if (h.IsValid()) {
            CBaseEntity* ent = PointerOps::ThroughCarry(h.GetNoInvalid());
            if (ent)
                UTIL_Remove_140e37010(reinterpret_cast<u8*>(ent) + 0x40);
            self->m_data[i].m_h.m_Index = 0xffffffffu;
        }
    }
    self->m_size20 = 0;
    if (self->m_grow >= 0) {
        if (self->m_data) {
            MemAlloc_Get()->FreeImpl(self->m_data);
            self->m_data = nullptr;
        }
        self->m_cap = 0;
    }
    self->m_count = 0;
}
