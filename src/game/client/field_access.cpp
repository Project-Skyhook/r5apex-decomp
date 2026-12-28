#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1405d6970 symbol=CClientThinkList_vfunc_1_5D6970 status=matched name=CClientThinkList::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CClientThinkList_vfunc_1_5D6970(u8* p)
{
    *reinterpret_cast<int*>(p + 0x58) = 0;
    p[0x5c] = 0;
    return true;
}

// @decomp va=0x140647e20 symbol=C_PhysBox_vfunc_91_647E20 status=matched name=C_PhysBox::vfunc_91 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_PhysBox_vfunc_91_647E20(u8* p)
{
    return !(p[0x3ec] & 0x30);
}

// @decomp va=0x14067b4a0 symbol=FieldOp_67B4A0 status=matched name=sub_14067b4a0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 FieldOp_67B4A0(u32* p)
{
    return ~(p[0x2cac/4] >> 9) & 1;
}

// @decomp va=0x1406e43a0 symbol=C_VGuiScreen_vfunc_4_6E43A0 status=matched name=C_VGuiScreen::vfunc_4 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 C_VGuiScreen_vfunc_4_6E43A0(u32* p)
{
    return ~(p[0x3dc/4] >> 5) & 1;
}

// @decomp va=0x14071b560 symbol=FieldOp_71B560 status=matched name=sub_14071b560 subsys=client_entities
extern "C" DECOMP_NOINLINE int FieldOp_71B560(u16* a, u16* b)
{
    return *a - *b;
}

// @decomp va=0x140728d80 symbol=FieldOp_728D80 status=matched name=sub_140728d80 subsys=client_entities
extern "C" DECOMP_NOINLINE bool FieldOp_728D80(u64* a, u64* b)
{
    return a[3] < b[3];
}

// @decomp va=0x140738880 symbol=C_PhysPropClientside_vfunc_22_738880 status=matched name=C_PhysPropClientside::vfunc_22 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 C_PhysPropClientside_vfunc_22_738880(u32* p, int index)
{
    return p[28] |= 1u << index;
}

// @decomp va=0x140738890 symbol=C_PhysPropClientside_vfunc_23_738890 status=matched name=C_PhysPropClientside::vfunc_23 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_PhysPropClientside_vfunc_23_738890(u32* p, int index)
{
    return (p[28] & (1u << index)) != 0;
}

// @decomp va=0x140738a60 symbol=C_PhysPropClientside_vfunc_24_738A60 status=matched name=C_PhysPropClientside::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PhysPropClientside_vfunc_24_738A60(int* p, int value)
{
    if (!p[4]) p[4] = value;
}

// @decomp va=0x14075fcb0 symbol=FieldOp_75FCB0 status=matched name=sub_14075fcb0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool FieldOp_75FCB0(u16* p)
{
    return *p != 0xffff;
}

// @decomp va=0x140853d70 symbol=C_PlayerDecoy_vfunc_205_853D70 status=matched name=C_PlayerDecoy::vfunc_205 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_PlayerDecoy_vfunc_205_853D70(void*, void*, int kind)
{
    return kind != 16;
}

// @decomp va=0x1405c5f10 symbol=CClientEntityList_vfunc_6_5C5F10 status=matched name=CClientEntityList::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE int CClientEntityList_vfunc_6_5C5F10(int* p, u8 kind)
{
    if (kind == 1) return p[12] + p[10];
    return p[10];
}

// @decomp va=0x1405f9f00 symbol=FieldOp_5F9F00 status=matched name=sub_1405f9f00 subsys=client_entities
extern "C" DECOMP_NOINLINE void FieldOp_5F9F00(u8* p, u8 value)
{
    p[0x1042] &= ~32;
    p[0x1042] |= value << 5;
}

// @decomp va=0x1406bde00 symbol=FieldOp_6BDE00 status=matched name=sub_1406bde00 subsys=client_entities
extern "C" DECOMP_NOINLINE bool FieldOp_6BDE00(u32* p)
{
    return p[0x27e0/4] - 1 <= 4;
}

// @decomp va=0x14083fd80 symbol=C_ParticleSystemQuery_vfunc_29_83FD80 status=matched name=C_ParticleSystemQuery::vfunc_29 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* C_ParticleSystemQuery_vfunc_29_83FD80(u8* p, s8 index)
{
    return p + (16 + 64 * ptrdiff_t(index));
}

// @decomp va=0x1406e44b0 symbol=C_VGuiScreen_vfunc_5_6E44B0 status=matched name=C_VGuiScreen::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE int C_VGuiScreen_vfunc_5_6E44B0(int* p)
{
    return p[0xa24/4] & 256 ? 9 : 0;
}

// @decomp va=0x140867c70 symbol=FieldOp_867C70 status=matched name=sub_140867c70 subsys=client_entities
extern "C" DECOMP_NOINLINE u64* FieldOp_867C70(u8* p, u64* out)
{
    *out = (*reinterpret_cast<u64**>(p + 0x2248))[2];
    return out;
}

// @decomp va=0x1408683a0 symbol=FieldOp_8683A0 status=matched name=sub_1408683a0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 FieldOp_8683A0(u8* p)
{
    if (!p[0x2c7c]) return 0;
    return p[0x2c7e];
}

// @decomp va=0x1408710b0 symbol=FieldOp_8710B0 status=matched name=sub_1408710b0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 FieldOp_8710B0(u8* p)
{
    if (!*reinterpret_cast<int*>(p + 0x4098)) return 0;
    return p[0x40d8];
}
