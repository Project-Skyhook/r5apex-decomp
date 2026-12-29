// Server and world CNetworkVarBase-style handle and integer field setters.
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

struct CBaseEntity;

struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
}

template<size_t Off>
struct CNetHandleField {
    u32 m_Index;

    __forceinline CBaseEntity* Get() const {
        if (m_Index == 0xffffffffu)
            return nullptr;
        CEntInfo& e = g_entInfoList[static_cast<u16>(m_Index)];
        return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
    }

    __forceinline void Notify() {
        u8* outer = reinterpret_cast<u8*>(this) - Off;
        reinterpret_cast<void(__fastcall*)(void*, void*)>(
            (*reinterpret_cast<void***>(outer))[0])(outer, this);
    }

    __forceinline void Set(CBaseEntity* val) {
        if (Get() != val) {
            Notify();
            if (val)
                m_Index = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(val) + 8);
            else
                m_Index = 0xffffffffu;
        }
    }
};

template<typename T, size_t Offset, size_t VfuncOff>
struct CNetVarField {
    T m_val;

    __forceinline void operator=(const T& v) {
        if (m_val != v) {
            u8* outer = reinterpret_cast<u8*>(this) - Offset;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
            m_val = v;
        }
    }

    __forceinline void operator+=(T d) { *this = m_val + d; }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x50];
    s16 m_edict58;                             // 0x58
    u8 pad5a[0x42e];
    s32 m_maxHealth488;                        // 0x488
    CNetVarField<s32, 0x48c, 0x7b8> m_health;  // 0x48c
    u8 pad490[0x14];
    u8 m_lifeState4a4;                         // 0x4a4
    u8 pad4a5[0x03];
    u32 m_flags4a8;                            // 0x4a8
};

extern "C" {

// @decomp va=0x140dd5640 size=119 status=cleaned symbol=sub_140dd5640
void __fastcall sub_140dd5640(u8* self, CBaseEntity* val) {
    reinterpret_cast<CNetHandleField<0x21c>*>(self + 0x5cac)->Set(val);
}

// @decomp va=0x140e5b030 size=119 status=cleaned symbol=sub_140e5b030
CBaseEntity* __fastcall sub_140e5b030(CNetHandleField<0x0c>* field, CBaseEntity* val) {
    field->Set(val);
    return val;
}

// @decomp va=0x140ce7400 size=198 status=cleaned symbol=shared_vfunc_ce7400
s32 __fastcall shared_vfunc_ce7400(CBaseEntity* self, float amount) {
    if (self->m_edict58 == -1 || self->m_flags4a8 > 0 || self->m_lifeState4a4 != 2)
        return 0;
    s32 maxH = self->m_maxHealth488;
    s32 cur = self->m_health.m_val;
    if (cur >= maxH)
        return 0;
    s32 old = cur;
    self->m_health += static_cast<s32>(amount);
    if (self->m_health.m_val > maxH)
        self->m_health = maxH;
    return self->m_health.m_val - old;
}

} // extern "C"
