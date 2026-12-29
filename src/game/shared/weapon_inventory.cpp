// Source Engine: Client and server weapon ownership checks against an inventory owner.
#include "tier0/platform.h"

namespace
{
template<typename T>
static FORCEINLINE T& Field(u8* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
}

extern "C" bool Contains_1407CF1D0(u8*, u8*);
extern "C" u8* GetWeapon_140867C00(u8*, int);
extern "C" bool Contains_140B52D20(u8*, u8*);
extern "C" u8* GetWeapon_140BF25C0(u8*, int);

// @decomp va=0x140a59a50 symbol=WeaponInventory_ClientOwns status=cleaned name=WeaponInventory_ClientOwns subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponInventory_ClientOwns(u8* self, u8* owner)
{
    if (Contains_1407CF1D0(owner + 0x16b0, self) && Field<int>(self, 0x133c))
    {
        int type = Field<int>(self, 0x27e0);
        if (type >= 1 && type <= 5 && GetWeapon_140867C00(owner, Field<int>(self, 0x29c0)) == self)
            return true;
    }
    return false;
}

// @decomp va=0x14101cdd0 symbol=WeaponInventory_ServerOwns status=cleaned name=WeaponInventory_ServerOwns subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponInventory_ServerOwns(u8* self, u8* owner)
{
    if (Contains_140B52D20(owner + 0x1688, self) && Field<int>(self, 0x122c))
    {
        int type = Field<int>(self, 0x2750);
        if (type >= 1 && type <= 5 && GetWeapon_140BF25C0(owner, Field<int>(self, 0x2930)) == self)
            return true;
    }
    return false;
}
