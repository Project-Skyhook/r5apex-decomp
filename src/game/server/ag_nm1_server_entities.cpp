// Server entity helpers (body transform application and item array initialization).
#include "tier0/platform.h"

extern "C" u8* GetTransformMat_140B72D70(u8* col, u8* out);
extern "C" void ApplyTransform_140CB6970(u8* self, u16 idx, u8 flag, u8* arg, u8* mat);
extern "C" void InitItem_140C3BD90(void* item);

// @decomp va=0x140cb6f00 symbol=Entity_ApplyBodyTransform_140CB6F00 status=cleaned name=sub_140cb6f00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ApplyBodyTransform_140CB6F00(u8* self, u16 idx, u8 flag, u8* arg)
{
    struct __declspec(align(16)) Mat3x4 { u8 b[0x30]; };
    Mat3x4 mat;
    u8* src = GetTransformMat_140B72D70(self + 0x328, mat.b);
    *reinterpret_cast<__unaligned Mat3x4*>(&mat) = *reinterpret_cast<const __unaligned Mat3x4*>(src);
    ApplyTransform_140CB6970(self, idx, flag, arg, mat.b);
}

// @decomp va=0x140db7d10 symbol=CPlayer_InitItemArray_140DB7D10 status=cleaned name=sub_140db7d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CPlayer_InitItemArray_140DB7D10(u8* self)
{
    u8* p = self;
    for (s64 n = 0x1b0; n; --n, p += 0x1dc)
        InitItem_140C3BD90(p);
    return self;
}
