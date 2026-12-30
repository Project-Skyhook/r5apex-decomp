#include "tier0/platform.h"

extern "C" u8 g_OverrideEnabled_14D4EBF4C;
extern "C" u8* g_OverrideMode_1423A0338;
extern "C" void* g_OverrideManager_14238DC98;
extern "C" void Update_140D03560(void*, void*);

// @decomp va=0x140cc48b0 size=199 status=cleaned subsys=server_and_world symbol=SendEntityOverrideValue_140CC48B0
extern "C" void SendEntityOverrideValue_140CC48B0(void* self, void* target, s32 unused, s32* outVal) {
    using GetEntFn = u8* (*)(void*);
    void** vtbl = *reinterpret_cast<void***>(target);
    u8* ent = reinterpret_cast<GetEntFn>(vtbl[0x188 / 8])(target);
    if (ent[0xda1] != 0) {
        *outVal = 0;
        return;
    }
    if (g_OverrideEnabled_14D4EBF4C && *reinterpret_cast<s32*>(g_OverrideMode_1423A0338 + 0x6c) != 0 &&
        ent[0x308] == 3 && (u8(*reinterpret_cast<u32*>(ent + 0x22c) >> 2) & 1) != 0) {
        u8* data;
        if (!g_OverrideManager_14238DC98) {
            data = nullptr;
        } else {
            using GetDataFn = u8* (*)(void*, void*);
            void** mvtbl = *reinterpret_cast<void***>(g_OverrideManager_14238DC98);
            data = reinterpret_cast<GetDataFn>(mvtbl[1])(g_OverrideManager_14238DC98, ent);
        }
        Update_140D03560(ent, data);
        if (data[6] != 0) {
            *outVal = *reinterpret_cast<s32*>(data + 0xf0);
            return;
        }
    }
    *outVal = *reinterpret_cast<s32*>(ent + 0xfe0);
}
