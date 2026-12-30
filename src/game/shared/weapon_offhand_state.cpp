// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" bool GraceWindow_140A25F50(void* weapon);
extern "C" f32 GetTime_140A43E70(void* weapon);

// @decomp va=0x140a3ddb0 symbol=ClientOffhand_CanResume status=cleaned name=ClientOffhand_CanResume subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientOffhand_CanResume(u8* weapon)
{
    if (*reinterpret_cast<s32*>(weapon + 0x27e0) == 3)
    {
        s32 state = *reinterpret_cast<s32*>(weapon + 0x1344);
        if (state == 0)
            return true;
        if (state == 8)
            return true;
        if ((*reinterpret_cast<u8**>(weapon + 0x16b8))[631] || !weapon[0x1b00] || weapon[0x1b01])
        {
            if (state == 3)
                return true;
        }
        if (state == 14 && GetTime_140A43E70(weapon) <= 0.0f)
            return true;
    }
    else if (weapon[0x1b07])
    {
        if (static_cast<u32>(*reinterpret_cast<s32*>(weapon + 0x1344) - 15) <= 3)
            return true;
    }
    else if (GraceWindow_140A25F50(weapon))
    {
        return true;
    }
    return false;
}
