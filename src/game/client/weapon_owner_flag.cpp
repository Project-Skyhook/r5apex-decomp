#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Owner
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        bool (*Check)(Owner*);
    }* methods;
    byte reserved[0x3a92 - 8];
    bool flag;
};
struct Entry
{
    Owner* owner;
    u32 serial;
    byte pad[20];
};
static_assert(sizeof(Entry) == 0x20, "Client entity slot size");
extern "C" Entry g_ClientEntries_141F33F58[];

static FORCEINLINE Owner* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& slot = g_ClientEntries_141F33F58[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.owner : nullptr;
}
}

// @decomp va=0x140a3a8f0 size=98 symbol=WeaponOwnerFlag_140A3A8F0 status=cleaned name=WeaponOwnerFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponOwnerFlag_140A3A8F0(byte* weapon)
{
    u32 handle = *reinterpret_cast<u32*>(weapon + 0x1300);
    if (Resolve(handle))
    {
        Owner* owner = Resolve(handle);
        if (owner)
        {
            auto* methods = owner->methods;
            if (methods->Check(owner))
                return PointerOps::ThroughCarry(owner)->flag;
        }
    }
    return false;
}
