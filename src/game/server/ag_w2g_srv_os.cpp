// @decomp-remove-flag /fp:fast
// @decomp-flags /Os /fp:precise
// Server entity networked flag setter using CNetworkVarBase-style subobject.
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned int u32;

template<size_t Offset, size_t VfuncOff>
struct CNetFlagField {
    u32 m_val;

    __forceinline void NotifyChanged() {
        u8* outer = reinterpret_cast<u8*>(this) - Offset;
        reinterpret_cast<void(__fastcall*)(void*, void*)>(
            (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
    }

    __forceinline void Set(const u32& v) {
        if (m_val != v) {
            NotifyChanged();
            m_val = v;
        }
    }

    __forceinline void SetBit(u32 bit, bool on) {
        u32 v = m_val;
        if (on)
            Set(v | bit);
        else
            Set(v & ~bit);
    }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x22c];
    CNetFlagField<0x234, 0x6f8> m_flags234; // 0x234
};

extern "C" {

// @decomp va=0x140cfc700 size=69 status=cleaned symbol=sub_140cfc700
void __fastcall sub_140cfc700(CBaseEntity* self, bool enable) {
    self->m_flags234.SetBit(0x8000u, enable);
}

} // extern "C"
