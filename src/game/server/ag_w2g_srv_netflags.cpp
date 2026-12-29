// Server entity networked flag setters using CNetworkVarBase-style subobjects.
#include <intrin.h>
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef short s16;

struct CGlobalVarsBase {
    u8 pad00[0x78];
    u8* m_pEdicts; // 0x78
};

extern "C" {
    extern CGlobalVarsBase* g_pGlobals_14d4ec368;     // 0x14d4ec368
    void __cdecl sub_1408ddb70(const char* fmt, ...); // 0x1408ddb70
}

template<size_t Offset, size_t VfuncOff>
struct CNetFlagField {
    u32 m_val;

    __forceinline void Set(const u32& v) {
        if (m_val != v) {
            u8* outer = reinterpret_cast<u8*>(this) - Offset;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
            m_val = v;
        }
    }

    __forceinline void operator|=(u32 bit) { Set(m_val | bit); }
    __forceinline void operator&=(u32 mask) { Set(m_val & mask); }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x50];
    s16 m_edict58;                             // 0x58
    u8 pad5a[0x1e];
    const char* m_name78;                      // 0x78
    u8 pad80[0x80];
    CNetFlagField<0x100, 0x620> m_visFlags100; // 0x100
    u8 pad104[0x130];
    CNetFlagField<0x234, 0x6f8> m_flags234;    // 0x234
};

static __forceinline void SetNameVisibleFlag(CBaseEntity* self, bool enable, u32 bit) {
    if (!reinterpret_cast<bool(__fastcall*)(CBaseEntity*)>(self->vtable[0x630 / 8])(self)) {
        const char* name = self->m_name78;
        sub_1408ddb70("NameVisible network flags not implemented for this entity type: %s", name ? name : "");
        return;
    }
    if (enable)
        self->m_visFlags100 |= bit;
    else
        self->m_visFlags100 &= ~bit;
}

static __forceinline void MarkEdictBit(CBaseEntity* self, short bit, bool set) {
    s16 idx = self->m_edict58;
    if (idx != -1) {
        short* flags = reinterpret_cast<short*>(g_pGlobals_14d4ec368->m_pEdicts + 0x40);
        if (set)
            _InterlockedOr16(&flags[idx], bit);
        else
            _InterlockedAnd16(&flags[idx], static_cast<short>(~bit));
    }
}

extern "C" {

// @decomp va=0x140d098d0 size=127 status=cleaned symbol=SetNameVisibleToOwner
void __fastcall SetNameVisibleToOwner(CBaseEntity* self, bool enable) {
    SetNameVisibleFlag(self, enable, 1u);
}

// @decomp va=0x140d09950 size=127 status=cleaned symbol=SetNameVisibleToFriendly
void __fastcall SetNameVisibleToFriendly(CBaseEntity* self, bool enable) {
    SetNameVisibleFlag(self, enable, 2u);
}

// @decomp va=0x140d099d0 size=127 status=cleaned symbol=SetNameVisibleToEnemy
void __fastcall SetNameVisibleToEnemy(CBaseEntity* self, bool enable) {
    SetNameVisibleFlag(self, enable, 4u);
}

// @decomp va=0x140d09a50 size=127 status=cleaned symbol=SetNameVisibleToNeutral
void __fastcall SetNameVisibleToNeutral(CBaseEntity* self, bool enable) {
    SetNameVisibleFlag(self, enable, 8u);
}

// @decomp va=0x140d641b0 size=116 status=cleaned symbol=sub_140d641b0
void __fastcall sub_140d641b0(CBaseEntity* self) {
    u32 v = self->m_flags234.m_val;
    if (!(v & 0x08000000u)) {
        self->m_flags234.Set(v | 0x08000000u);
        MarkEdictBit(self, 0x400, true);
    }
}

// @decomp va=0x140d64230 size=116 status=cleaned symbol=sub_140d64230
void __fastcall sub_140d64230(CBaseEntity* self) {
    if (self->m_flags234.m_val & 0x08000000u) {
        self->m_flags234.Set(self->m_flags234.m_val & ~0x08000000u);
        MarkEdictBit(self, 0x400, false);
    }
}

} // extern "C"
