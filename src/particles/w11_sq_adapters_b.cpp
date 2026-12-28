// Side A particles: Squirrel native script adapter functions (batch B)

#include "tier0/platform.h"

struct SQObj_W11B
{
    u32 m_nType;
    u32 m_nPad04;
    union
    {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        u8* m_pStr;
    };
};

struct SQSharedState_W11B
{
    u8    pad00[0x4428];
    void* m_pErrorHandler;
    u8    pad4430[8];
    s32   m_bHasError;
};

struct SQVM_W11B
{
    u8                  pad00[0x58];
    SQObj_W11B*         m_pArgs;
    SQSharedState_W11B* m_pShared;
};

struct ISubsys_W11B
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void SetBool_80(bool b); // +0x80
};

struct ISubsysStr_W11B
{
    void** vtable;
    const char* Lookup_320(int idx, const char* key, bool flag)
    {
        using Fn = const char* (*)(void*, int, const char*, bool);
        return reinterpret_cast<Fn>(vtable[0x320 / 8])(this, idx, key, flag);
    }
};

extern "C"
{
    extern ISubsys_W11B*    g_pSubsys_14234a768;
    extern ISubsysStr_W11B* g_pSubsysStr_14d4ec388;
    void SQ_HandleError_141055B50(void*, SQVM_W11B*);
    void sq_pushstring_141061a50(SQVM_W11B* vm, const char* str, int len);
    void ApplyOptStr_140bb3660(SQObj_W11B* target, const void* vec);
}

static FORCEINLINE int Finish_W11B(SQVM_W11B* vm, int count)
{
    auto* shared = vm->m_pShared;
    if (!shared->m_bHasError)
        return count;
    SQ_HandleError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x140bc8600 symbol=Script_LookupPushStr_140bc8600 status=cleaned name=sub_140bc8600 subsys=particles
extern "C" DECOMP_NOINLINE int Script_LookupPushStr_140bc8600(SQVM_W11B* vm)
{
    const SQObj_W11B* __restrict args = vm->m_pArgs;
    const char* key = reinterpret_cast<const char*>(args[2].m_pStr + 0x40);
    s32 rawFlag = args[3].m_nInt;
    int idx = (args[1].m_nType == 0x05000002u) ? args[1].m_nInt : (int)args[1].m_flVal;
    const char* res = g_pSubsysStr_14d4ec388->Lookup_320(idx, key, rawFlag != 0);
    sq_pushstring_141061a50(vm, res ? res : "", -1);
    return Finish_W11B(vm, 1);
}
