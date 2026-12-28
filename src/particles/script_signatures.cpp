// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

struct UtlVecIntSh4 {
    s32* pData;
    s64 nAlloc;
    s64 nGrow;
    s32 nCount;
    s32 pad;
};

extern "C" {
void UtlVec_EnsureCapSh4(UtlVecIntSh4* v, s32 nCap);
void UtlVec_GrowSh4(UtlVecIntSh4* v, s64 nDelta);
}

static __forceinline void UtlVecInt_PushBackSh4(UtlVecIntSh4* v, s32 val) {
    s32 idx = v->nCount;
    s64 delta = (s64)(s32)((s64)idx + 1) - v->nAlloc;
    s32 cur = (s32)idx;
    if (delta > 0) {
        UtlVec_GrowSh4(v, delta);
        cur = v->nCount;
    }
    v->nCount = cur + 1;
    v->pData[idx] = val;
}

// @decomp va=0x140bc39a0 symbol=ScriptSig_Init1_23 status=cleaned name=sub_140bc39a0 subsys=particles
extern "C" void ScriptSig_Init1_23(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 0xd;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 1);
    UtlVecInt_PushBackSh4(v, 0x23);
}

// @decomp va=0x140bc3710 symbol=ScriptSig_Init2_5_5 status=cleaned name=sub_140bc3710 subsys=particles
extern "C" void ScriptSig_Init2_5_5(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 5;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 2);
    UtlVecInt_PushBackSh4(v, 5);
    UtlVecInt_PushBackSh4(v, 5);
}

// @decomp va=0x140bc3860 symbol=ScriptSig_Init2_22_D status=cleaned name=sub_140bc3860 subsys=particles
extern "C" void ScriptSig_Init2_22_D(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 0;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 2);
    UtlVecInt_PushBackSh4(v, 0x22);
    UtlVecInt_PushBackSh4(v, 0xd);
}

// @decomp va=0x140bc3900 symbol=ScriptSig_Init2_D_D status=cleaned name=sub_140bc3900 subsys=particles
extern "C" void ScriptSig_Init2_D_D(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 0;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 2);
    UtlVecInt_PushBackSh4(v, 0xd);
    UtlVecInt_PushBackSh4(v, 0xd);
}

// @decomp va=0x140bc3a10 symbol=ScriptSig_Init3_23_1_3 status=cleaned name=sub_140bc3a10 subsys=particles
extern "C" void ScriptSig_Init3_23_1_3(u8* self) {
    UtlVecIntSh4* v = (UtlVecIntSh4*)(self + 0x40);
    *(s32*)(self + 0x3c) = 0;
    *(s64*)(self + 0x50) = 1;
    UtlVec_EnsureCapSh4(v, 3);
    UtlVecInt_PushBackSh4(v, 0x23);
    UtlVecInt_PushBackSh4(v, 1);
    UtlVecInt_PushBackSh4(v, 3);
}
