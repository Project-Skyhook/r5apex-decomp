// @decomp-flags /fp:precise
// Client weapon cooldown query helper.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define DECOMP_NOINLINE __declspec(noinline)

struct ClientEntInfo_w3e_pr {
    void* pEntity;
    s32 serial;
    u8 pad0c[0x14];
};

struct ClientWepCooldown_w3e_pr {
    u8 pad00[0x1300];
    u32 m_hOwner;       // +0x1300
    u8 pad1304[0x8e0];
    f32 m_f1be4;        // +0x1be4
    f32 m_f1be8;        // +0x1be8
    u8 pad1bec[0x704];
    f32 m_f22f0;        // +0x22f0
    f32 m_f22f4;        // +0x22f4
};

extern "C" {
    extern ClientEntInfo_w3e_pr g_ClientEntList_w3e_pr[];
}

static __forceinline void* ClientLookup_w3e_pr(u32 h) {
    if (h == 0xFFFFFFFFu) {
        return nullptr;
    }
    ClientEntInfo_w3e_pr* p = &g_ClientEntList_w3e_pr[static_cast<u16>(h)];
    if (p->serial != static_cast<s32>(h >> 16)) {
        return nullptr;
    }
    return p->pEntity;
}

// @decomp va=0x140a57080 size=145 status=cleaned symbol=ClientWep_GetCooldown_w3e
extern "C" DECOMP_NOINLINE f32 ClientWep_GetCooldown_w3e(ClientWepCooldown_w3e_pr* self) {
    void* owner = ClientLookup_w3e_pr(self->m_hOwner);
    if (owner && reinterpret_cast<bool(*)(void*)>((*reinterpret_cast<void***>(owner))[0x598 / 8])(owner) &&
        self->m_f22f0 >= 0.0f) {
        return (self->m_f22f4 > 0.0f) ? self->m_f22f4 : self->m_f22f0;
    }
    return (self->m_f1be8 > 0.0f) ? self->m_f1be8 : self->m_f1be4;
}
