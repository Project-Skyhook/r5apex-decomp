#include "tier0/platform.h"
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entity leaf helpers (batch 2)
// ---------------------------------------------------------------------------

struct Vec3L2
{
    float x, y, z;
};

struct Vec4L2
{
    float x, y, z, w;
};

struct GlobalsTimeL2
{
    u8    pad_00[0x10];
    s32   framecount; // +0x10
};

struct CvarIntL2
{
    u8  pad_00[0x6c];
    s32 value; // +0x6c
};

struct EntNormL2
{
    u8    pad_00[0x1bb4];
    Vec3L2 m_vDir;       // +0x1bb4
    u8    pad_1bc0[0xc];
    s32   m_nStamp;      // +0x1bcc
    s32   m_bValid;      // +0x1bd0
};

struct WrapNormL2
{
    u8         pad_00[0x8];
    EntNormL2* m_pEnt; // +0x08
};

struct ClampWrapL2
{
    u8  pad_00[0x2240];
    u8* m_pData; // +0x2240
};

struct Mat3x4L2
{
    float m[3][4];
};

struct MatHostChildL2
{
    void** vtbl;
};

struct MatHostL2
{
    u8              pad_00[0x90];
    MatHostChildL2* m_pChild; // +0x90
};

struct ViewObjL2
{
    void** vtbl;
};

struct HudRectStateL2
{
    float x;
    float y;
    float scale;
    s32   a;
    s32   b;
    s32   c;
    s32   d;
    u8    active;
};

struct SQValL2
{
    union
    {
        u64 raw;
        s32 i;
    };
    u32 pad_08;
    u32 type;
};

struct NanInitL2
{
    s32   f_00;       // +0x00
    s32   f_04;       // +0x04
    s32   f_08;       // +0x08
    Vec3L2 v_0c;      // +0x0c
    Vec4L2 rows[3];   // +0x18
    s32   f_48;       // +0x48
};

struct SQRefCountedL2
{
    void** vtbl;
    u32    _uiRef;
};

struct SQObjL2
{
    u32 _type;
    u32 _flags;
    union
    {
        u64   _raw;
        void* _pPtr;
    };
};

struct SQSharedStateL2
{
    u8    pad_00[0x4428];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x8];
    s32   _hasError;  // +0x4438
};

struct SQVML2
{
    u8               pad_00[0x58];
    SQObjL2*         _stackbase;   // +0x58
    SQSharedStateL2* _sharedstate; // +0x60
    u8               pad_68[0x10];
    u32              _top;         // +0x78
    u8               pad_7c[0xc];
    SQObjL2*         _stack;       // +0x88
};

struct SQStrL2
{
    u8   pad_00[0x40];
    char m_szValue[1];
};

struct SQHandleResL2
{
    u64 handle;
    u32 pad_08;
    u16 pad_0c;
    u16 kind; // +0x0e
};

struct SQVecObjL2
{
    u32   _type;
    float x, y, z;
};

extern "C"
{
    extern CvarIntL2*     g_pEnableNormL2;
    extern GlobalsTimeL2* g_pGlobalsL2;
    extern float          g_flEpsL2;
    extern Vec3L2         g_vGlobalDirL2;
    extern s32            g_nOffMaxL2;
    extern s32            g_nOffMinL2;
    extern Mat3x4L2       g_GlobalMatL2;
    extern HudRectStateL2 g_HudRectL2;
    extern s32            g_nHudZeroA_L2;
    extern s32            g_nHudZeroB_L2;
    extern s32            g_nHudZeroC_L2;
    extern s32            g_nHudZeroD_L2;
    extern u8             g_bHudActiveL2;
    extern float          g_flHudScaleL2;
    extern float          g_flHudXL2;
    extern float          g_flHudYL2;
    extern Vec3L2         g_vNanDefL2;
    extern const char     g_szEmptyL2[];
    extern const char     g_szErrFmtL2[];
    extern const char     g_szErrMsgL2[];

    void l2_sq_call(void* a0, void* a1, SQValL2* pArgs, s32 nArgs, void* a4, void* a5);
    void l2_sq_throw(void* pErr, SQVML2* vm);
    void l2_lookup_handle(SQHandleResL2* pOut, const char* s1, s32 flags, const char* s2);
    void l2_sq_report(const char* fmt, const char* msg, const char* s1, const char* s2);
    void l2_sq_push_str(SQVML2* vm, const char* s, s32 len);
    void l2_sq_vec_combine(SQVecObjL2* pOut, const float* pA, const float* pB);
    void l2_vec_to_angles(const Vec3L2* pVec, Vec3L2* pAng);
}

static inline s32 sq_retL2(SQVML2* vm, s32 n)
{
    if (vm->_sharedstate->_hasError == 0)
        return n;
    l2_sq_throw(vm->_sharedstate->_lasterror, vm);
    return -1;
}

extern "C" {

// @decomp va=0x1408f7540 symbol=SqClient_8F7540 status=cleaned name=SqClient_8F7540 subsys=client_entities
s32 SqClient_8F7540(SQVML2* vm)
{
    SQVecObjL2* sb = reinterpret_cast<SQVecObjL2*>(vm->_stackbase);
    SQVecObjL2 combined;
    l2_sq_vec_combine(&combined, &sb[1].x, &sb[2].x);
    Vec3L2 ang;
    l2_vec_to_angles(reinterpret_cast<const Vec3L2*>(&combined), &ang);
    combined._type = 0x00040000u;
    combined.x = ang.x;
    combined.y = ang.y;
    combined.z = ang.z;
    u32 top = vm->_top;
    vm->_top = top + 1;
    SQObjL2* pSlot = &vm->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQRefCountedL2* pOld = static_cast<SQRefCountedL2*>(pSlot->_pPtr);
        *pSlot = *reinterpret_cast<SQObjL2*>(&combined);
        if (--pOld->_uiRef == 0)
            reinterpret_cast<void (*)(void*)>(pOld->vtbl[1])(pOld);
    }
    else
    {
        *pSlot = *reinterpret_cast<SQObjL2*>(&combined);
    }
    return sq_retL2(vm, 1);
}

} // extern "C"
