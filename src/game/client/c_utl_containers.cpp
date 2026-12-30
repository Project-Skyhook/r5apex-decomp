#include "tier1/utl_tree_ops.h"

// ---------------------------------------------------------------------------
// Source Engine client CUtlRBTree template instantiations (client_entities)
// ---------------------------------------------------------------------------

using RBNode32_20_CL     = UtlTree::RBNode<s32, 0x20>;
using CUtlRBTree32_20_CL = UtlTree::CUtlRBTree<s32, 0x20>;
using RBNode32_38_CL     = UtlTree::RBNode<s32, 0x38>;
using CUtlRBTree32_38_CL = UtlTree::CUtlRBTree<s32, 0x38>;

extern "C" {
RBNode32_38_CL* TreeLinks_1406BA860_W8(CUtlRBTree32_38_CL*, s32);
void RotateLeft_1406BCEE0(CUtlRBTree32_38_CL*, s32);
void RotateRight_1406BCFF0(CUtlRBTree32_38_CL*, s32);

RBNode32_20_CL* TreeLinks_14070FD20_W8(CUtlRBTree32_20_CL*, s32);
void RotateLeft_140713920(CUtlRBTree32_20_CL*, s32);
void RotateRight_140713A40(CUtlRBTree32_20_CL*, s32);

RBNode32_20_CL* TreeLinks_140711BF0_W8(CUtlRBTree32_20_CL*, s32);
void RotateLeft_140714540(CUtlRBTree32_20_CL*, s32);
void RotateRight_140714660(CUtlRBTree32_20_CL*, s32);

RBNode32_20_CL* TreeLinks_140711EC0_W8(CUtlRBTree32_20_CL*, s32);
void RotateLeft_1407149C0(CUtlRBTree32_20_CL*, s32);
void RotateRight_140714AE0(CUtlRBTree32_20_CL*, s32);

RBNode32_20_CL* TreeLinks_140711F50_W8(CUtlRBTree32_20_CL*, s32);
void RotateLeft_140714C00(CUtlRBTree32_20_CL*, s32);
void RotateRight_140714D20(CUtlRBTree32_20_CL*, s32);

RBNode32_20_CL* TreeLinks_1407122B0_W8(CUtlRBTree32_20_CL*, s32);
void RotateLeft_140715080(CUtlRBTree32_20_CL*, s32);
void RotateRight_1407151A0(CUtlRBTree32_20_CL*, s32);

RBNode32_20_CL* TreeLinks_1407127A0_W8(CUtlRBTree32_20_CL*, s32);
void RotateLeft_1407152C0(CUtlRBTree32_20_CL*, s32);
void RotateRight_1407153E0(CUtlRBTree32_20_CL*, s32);

extern u8 g_ColorVar_1422da020[];
extern u8 g_ColorVar_1422e3140[];
extern u8 g_ColorVar_1422e0810[];
extern u8 g_ColorVar_1422e0fe0[];
extern u8 g_ColorVar_1422e3db0[];
extern u8 g_ColorVar_1422dfab0[];
extern u8 g_ColorVar_1422df130[];
extern u8 g_ColorVar_1422d8950[];
extern u8 g_ColorVar_1422da4f0[];
extern u8 g_ColorVar_1422e2c00[];
extern u8 g_ColorVar_1422d8560[];
extern u8 g_ColorVar_1422dd4e0[];
extern float g_Color_1647b5028[3];
extern float g_Color_1647b5034[3];
extern float g_Color_1647b5040[3];
extern float g_Color_1647b504c[3];
extern float g_Color_16447f8c0[3];
extern float g_Color_16447f8cc[3];
extern float g_Color_16447f8d8[3];
extern float g_Color_16447f8e4[3];
extern float g_Color_1647bede0[3];
extern float g_Color_1647b57a8[3];
extern float g_Color_16453b168[3];
extern float g_Color_16447f7d0[3];
void ReadColorVar_14073B6C0(const void* variable, float* color);
}

extern "C" {

// @decomp va=0x1406bc330 symbol=CUtlRBTree32_38_InsertRebalance_6bc330 status=cleaned name=sub_1406bc330 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_38_InsertRebalance_6bc330(CUtlRBTree32_38_CL* self, s32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_38_CL, RBNode32_38_CL, s32,
        TreeLinks_1406BA860_W8, RotateLeft_1406BCEE0, RotateRight_1406BCFF0>(self, elem);
}

// @decomp va=0x140712340 symbol=CUtlRBTree32_20_InsertRebalance_712340 status=cleaned name=sub_140712340 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_712340(CUtlRBTree32_20_CL* self, s32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_CL, RBNode32_20_CL, s32,
        TreeLinks_14070FD20_W8, RotateLeft_140713920, RotateRight_140713A40>(self, elem);
}

// @decomp va=0x140712cc0 symbol=CUtlRBTree32_20_InsertRebalance_712cc0 status=cleaned name=sub_140712cc0 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_712cc0(CUtlRBTree32_20_CL* self, s32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_CL, RBNode32_20_CL, s32,
        TreeLinks_140711BF0_W8, RotateLeft_140714540, RotateRight_140714660>(self, elem);
}

// @decomp va=0x1407130d0 symbol=CUtlRBTree32_20_InsertRebalance_7130d0 status=cleaned name=sub_1407130d0 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_7130d0(CUtlRBTree32_20_CL* self, s32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_CL, RBNode32_20_CL, s32,
        TreeLinks_140711EC0_W8, RotateLeft_1407149C0, RotateRight_140714AE0>(self, elem);
}

// @decomp va=0x1407132f0 symbol=CUtlRBTree32_20_InsertRebalance_7132f0 status=cleaned name=sub_1407132f0 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_7132f0(CUtlRBTree32_20_CL* self, s32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_CL, RBNode32_20_CL, s32,
        TreeLinks_140711F50_W8, RotateLeft_140714C00, RotateRight_140714D20>(self, elem);
}

// @decomp va=0x140713700 symbol=CUtlRBTree32_20_InsertRebalance_713700 status=cleaned name=sub_140713700 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_713700(CUtlRBTree32_20_CL* self, s32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_CL, RBNode32_20_CL, s32,
        TreeLinks_1407122B0_W8, RotateLeft_140715080, RotateRight_1407151A0>(self, elem);
}

// @decomp va=0x140713b60 symbol=CUtlRBTree32_20_InsertRebalance_713b60 status=cleaned name=sub_140713b60 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_713b60(CUtlRBTree32_20_CL* self, s32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_CL, RBNode32_20_CL, s32,
        TreeLinks_1407127A0_W8, RotateLeft_1407152C0, RotateRight_1407153E0>(self, elem);
}

// @decomp va=0x14073b5d0 symbol=ClientTable_RegisterAll_73b5d0 status=cleaned name=sub_14073b5d0 subsys=client_entities
DECOMP_NOINLINE void ClientTable_RegisterAll_73b5d0()
{
    ReadColorVar_14073B6C0(g_ColorVar_1422da020, g_Color_1647b5028);
    ReadColorVar_14073B6C0(g_ColorVar_1422e3140, g_Color_1647b5034);
    ReadColorVar_14073B6C0(g_ColorVar_1422e0810, g_Color_1647b5040);
    ReadColorVar_14073B6C0(g_ColorVar_1422e0fe0, g_Color_1647b504c);
    ReadColorVar_14073B6C0(g_ColorVar_1422e3db0, g_Color_16447f8c0);
    ReadColorVar_14073B6C0(g_ColorVar_1422dfab0, g_Color_16447f8cc);
    ReadColorVar_14073B6C0(g_ColorVar_1422df130, g_Color_16447f8d8);
    ReadColorVar_14073B6C0(g_ColorVar_1422d8950, g_Color_16447f8e4);
    ReadColorVar_14073B6C0(g_ColorVar_1422da4f0, g_Color_1647bede0);
    ReadColorVar_14073B6C0(g_ColorVar_1422e2c00, g_Color_1647b57a8);
    ReadColorVar_14073B6C0(g_ColorVar_1422d8560, g_Color_16453b168);
    ReadColorVar_14073B6C0(g_ColorVar_1422dd4e0, g_Color_16447f7d0);
}

}
