#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<typename T>
static FORCEINLINE T* NotifyReceiver(T* source)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(source))));
}

struct CBaseEntity { void** vftable; };
struct ToggleEnt
{
    void** vftable;             // +0x00
    u8 pad08[0x3b0];
    CBaseEntity* m_pSub;        // +0x3b8
    u8 pad3c0[0x750];
    u8 m_bOn;                   // +0xb10
};
using NotifyFn = void (*)(ToggleEnt*, u8*);
using ToggleFn = void (*)(CBaseEntity*, s32);
}

// @decomp va=0x140e31640 size=76 symbol=EnableToggleEnt_140E31640 status=cleaned name=sub_140e31640 subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnableToggleEnt_140E31640(ToggleEnt* self)
{
    ToggleEnt* receiver = NotifyReceiver(self);
    if (receiver->m_bOn != 0)
        return;
    u8* on = &receiver->m_bOn;
    reinterpret_cast<NotifyFn>(receiver->vftable[0x8a0 / 8])(receiver, on);
    *on = 1;
    auto* child = self->m_pSub;
    if (child)
        reinterpret_cast<ToggleFn>(child->vftable[0x48 / 8])(child, 0);
}
