#include "mathlib/vector.h"
extern "C" Vector g_SavedVec_167215070;
extern "C" bool sub_140CC9310(void*);
extern "C" void SetMovement_140CFA4A0(void*, int, int);
extern "C" void SetPlayerLinkFlags(void*, bool);
extern "C" void sub_140BF0BA0(void*);
extern "C" void sub_140F7B650(void*, int);

// @decomp va=0x140dbf590 size=197 status=cleaned subsys=server_and_world symbol=CPlayer_vfunc_293
extern "C" void CPlayer_vfunc_293(u8* self) {
    if (sub_140CC9310(self)) {
        SetMovement_140CFA4A0(self, 9, 0);
    }
    if ((u8(*reinterpret_cast<u32*>(self + 0xdbc) >> 4) & 1) != 0) {
        if (self[0x6d44] == 0 || self[0x6d54] == 0) {
            SetPlayerLinkFlags(self, true);
            Vector& first = *reinterpret_cast<Vector*>(self + 0x6d64);
            Vector& second = *reinterpret_cast<Vector*>(self + 0x6d70);
            first.x = g_SavedVec_167215070.x;
            first.y = g_SavedVec_167215070.y;
            first.z = g_SavedVec_167215070.z;
            second.x = g_SavedVec_167215070.x;
            second.y = g_SavedVec_167215070.y;
            second.z = g_SavedVec_167215070.z;
        }
    }
    sub_140BF0BA0(self);
    sub_140F7B650(*reinterpret_cast<void**>(self + 0x7238), 0);
}
