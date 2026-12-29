// game/shared: weapon owner SendProxy fallback routine.
#include "tier0/platform.h"

namespace WcProxiesW3L {

struct Entity;
struct Methods {
    u8 pad[0x2e8];
    bool (*IsPlayer)(Entity*);
};

struct Entity {
    Methods* methods;
};

struct Entry {
    Entity* entity;
    u32 serial;
    u32 pad;
    u8 rest[0x20];
};
static_assert(sizeof(Entry) == 0x30, "Entry size");

struct ConVar {
    u8 pad[0x6c];
    s32 m_nValue;
};

extern "C" {
extern Entry g_entList_14241F1A8_w3lp[];
extern bool g_SendAll_14D4EBF4D_w3lp;
extern ConVar* g_cv_142345CA8_w3lp;
extern ConVar* g_cv_1427D46F8_w3lp;
}

static FORCEINLINE Entity* Resolve(u32 handle) {
    if (handle == 0xFFFFFFFFu) {
        return nullptr;
    }
    const Entry& e = g_entList_14241F1A8_w3lp[static_cast<u16>(handle)];
    return (e.serial == (handle >> 16)) ? e.entity : nullptr;
}

} // namespace WcProxiesW3L

using namespace WcProxiesW3L;

// @decomp va=0x140fed7a0 size=200 status=cleaned symbol=SendWeaponOwnerData_Fallback_w3l
extern "C" DECOMP_NOINLINE const u8* SendWeaponOwnerData_Fallback_w3l(void*, const u8* weapon, const u8* data, s32* recipient) {
    if (g_SendAll_14D4EBF4D_w3lp) {
        return data;
    }
    Entity* owner = Resolve(*reinterpret_cast<const u32*>(weapon + 0x11f0));
    if (g_cv_142345CA8_w3lp->m_nValue >= 2 && g_cv_1427D46F8_w3lp->m_nValue != 0) {
        if (owner) {
            if (!owner->methods->IsPlayer(owner)) {
                return nullptr;
            }
            *recipient = *reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(owner) + 0x58);
        }
        return data;
    }
    if (owner && owner->methods->IsPlayer(owner)) {
        return data;
    }
    return nullptr;
}
