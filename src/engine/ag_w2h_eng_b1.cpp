// Engine core policy check helper.
typedef int s32;

extern "C" {
    extern void** g_pObj_14b37c3c0; // 0x14b37c3c0

    // @decomp va=0x1402424f0 size=69 status=cleaned symbol=sub_1402424f0
    bool __fastcall sub_1402424f0(const s32* p) {
        s32 type = p[0];
        if (type == 0xca || type == 0xcb)
            return false;
        void** obj = g_pObj_14b37c3c0;
        if (obj) {
            if (reinterpret_cast<s32(__fastcall*)(void**, bool, s32)>(
                    reinterpret_cast<void**>(*obj)[0xb8 / 8])(obj, type != 1, p[2]) != 0)
                return false;
        }
        return true;
    }
}
