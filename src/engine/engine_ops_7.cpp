// Engine core model info query method.
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct ModelInfo {
    u8 pad00[0x110];
    s32 m_type;      // 0x110
    u32 m_flags;     // 0x114
    u8 pad118[0x28];
    u16 m_studio;    // 0x140
    u8 pad142[0x10];
    u8 m_b152;       // 0x152
};

extern "C" {
    s32 __fastcall sub_1402545e0(u16 studio, s32 a, u16 b, s32 c, s32 d); // 0x1402545e0

// @decomp va=0x140258490 size=153 status=cleaned symbol=CModelInfoClient_vfunc19
s32 __fastcall CModelInfoClient_vfunc19(void* /*self*/, ModelInfo* model, s32 a, u16 b, s32 c, s32 d) {
    s32 ret;
    if (model) {
        switch (model->m_type) {
        case 1: {
            u32 r = model->m_flags & 3;
            if (model->m_b152 & 1)
                r |= 1;
            ret = (s32)r;
            break;
        }
        case 2:
            ret = 2;
            break;
        case 3:
            ret = sub_1402545e0(model->m_studio, a, b, c, d);
            break;
        default:
            ret = 1;
            break;
        }
        return ret;
    }
    return 1;
}

} // extern "C"
