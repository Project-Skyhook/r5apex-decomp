// Server-side Squirrel entity single-argument and zero-argument native call wrappers.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct SQString_SEC
{
    u8 pad_00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_SEC
{
    union
    {
        struct
        {
            u32 m_nType;        // +0x00
            u32 pad_04;
            union
            {
                s32 m_nInt;
                f32 m_flFloat;
                void* m_pPtr;
                SQString_SEC* m_pStr;
            };                  // +0x08
        };
        struct
        {
            u32 m_nVecType;     // +0x00
            Vector m_vecVal;    // +0x04..+0x0f
        };
    };
};

struct SQSharedState_SEC
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SEC
{
    u8 pad_00[0x58];
    SQObject_SEC* m_pStackBase;  // +0x58
    SQSharedState_SEC* m_pShared; // +0x60
};

extern "C" u8 sq_getentity_SEC(SQVM_SEC* vm, void** outEnt);
extern "C" void SQScript_ReportError_SEC(void* handler, SQVM_SEC* vm);
extern "C" void SQEnt_VoidCall_SEC(void* ent);
extern "C" void SQEnt_BoolCall_SEC(void* ent, bool b);
extern "C" void SQEnt_IntCall_SEC(void* ent, s32 v);
extern "C" void SQEnt_FloatCall_SEC(void* ent, f32 v);
extern "C" void SQEnt_StrCall_SEC(void* ent, const char* s);
extern "C" void SQEnt_VecCall_SEC(void* ent, const Vector* v);

static FORCEINLINE s32 SQCheckError_SEC(SQVM_SEC* vm, s32 retCount)
{
    SQSharedState_SEC* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_SEC(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetInt_SEC(SQObject_SEC* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloat_SEC(SQObject_SEC* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}


// @decomp va=0x140d18eb0 symbol=SQ_ServerEnt_void0_0x140d18eb0 status=cleaned name=SQ_ServerEnt_void0_0x140d18eb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d18eb0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d18f00 symbol=SQ_ServerEnt_void0_0x140d18f00 status=cleaned name=SQ_ServerEnt_void0_0x140d18f00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d18f00(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d18f50 symbol=SQ_ServerEnt_void0_0x140d18f50 status=cleaned name=SQ_ServerEnt_void0_0x140d18f50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d18f50(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d192e0 symbol=SQ_ServerEnt_void0_0x140d192e0 status=cleaned name=SQ_ServerEnt_void0_0x140d192e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d192e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1e6b0 symbol=SQ_ServerEnt_void0_0x140d1e6b0 status=cleaned name=SQ_ServerEnt_void0_0x140d1e6b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1e6b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1e700 symbol=SQ_ServerEnt_void0_0x140d1e700 status=cleaned name=SQ_ServerEnt_void0_0x140d1e700 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1e700(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1e750 symbol=SQ_ServerEnt_void0_0x140d1e750 status=cleaned name=SQ_ServerEnt_void0_0x140d1e750 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1e750(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1e7a0 symbol=SQ_ServerEnt_void0_0x140d1e7a0 status=cleaned name=SQ_ServerEnt_void0_0x140d1e7a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1e7a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1e9b0 symbol=SQ_ServerEnt_void0_0x140d1e9b0 status=cleaned name=SQ_ServerEnt_void0_0x140d1e9b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1e9b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1ea00 symbol=SQ_ServerEnt_void0_0x140d1ea00 status=cleaned name=SQ_ServerEnt_void0_0x140d1ea00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1ea00(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1ea50 symbol=SQ_ServerEnt_void0_0x140d1ea50 status=cleaned name=SQ_ServerEnt_void0_0x140d1ea50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1ea50(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1eaa0 symbol=SQ_ServerEnt_void0_0x140d1eaa0 status=cleaned name=SQ_ServerEnt_void0_0x140d1eaa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1eaa0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1eaf0 symbol=SQ_ServerEnt_void0_0x140d1eaf0 status=cleaned name=SQ_ServerEnt_void0_0x140d1eaf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1eaf0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1eb40 symbol=SQ_ServerEnt_void0_0x140d1eb40 status=cleaned name=SQ_ServerEnt_void0_0x140d1eb40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1eb40(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1eb90 symbol=SQ_ServerEnt_void0_0x140d1eb90 status=cleaned name=SQ_ServerEnt_void0_0x140d1eb90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1eb90(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1ebe0 symbol=SQ_ServerEnt_void0_0x140d1ebe0 status=cleaned name=SQ_ServerEnt_void0_0x140d1ebe0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1ebe0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1ec30 symbol=SQ_ServerEnt_void0_0x140d1ec30 status=cleaned name=SQ_ServerEnt_void0_0x140d1ec30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1ec30(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1ec80 symbol=SQ_ServerEnt_void0_0x140d1ec80 status=cleaned name=SQ_ServerEnt_void0_0x140d1ec80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1ec80(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1f4b0 symbol=SQ_ServerEnt_void0_0x140d1f4b0 status=cleaned name=SQ_ServerEnt_void0_0x140d1f4b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1f4b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1fff0 symbol=SQ_ServerEnt_void0_0x140d1fff0 status=cleaned name=SQ_ServerEnt_void0_0x140d1fff0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d1fff0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d20040 symbol=SQ_ServerEnt_void0_0x140d20040 status=cleaned name=SQ_ServerEnt_void0_0x140d20040 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d20040(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d209f0 symbol=SQ_ServerEnt_void0_0x140d209f0 status=cleaned name=SQ_ServerEnt_void0_0x140d209f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d209f0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d21e90 symbol=SQ_ServerEnt_void0_0x140d21e90 status=cleaned name=SQ_ServerEnt_void0_0x140d21e90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d21e90(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d22950 symbol=SQ_ServerEnt_void0_0x140d22950 status=cleaned name=SQ_ServerEnt_void0_0x140d22950 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d22950(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d229a0 symbol=SQ_ServerEnt_void0_0x140d229a0 status=cleaned name=SQ_ServerEnt_void0_0x140d229a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d229a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d229f0 symbol=SQ_ServerEnt_void0_0x140d229f0 status=cleaned name=SQ_ServerEnt_void0_0x140d229f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d229f0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d22e20 symbol=SQ_ServerEnt_void0_0x140d22e20 status=cleaned name=SQ_ServerEnt_void0_0x140d22e20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d22e20(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d22f10 symbol=SQ_ServerEnt_void0_0x140d22f10 status=cleaned name=SQ_ServerEnt_void0_0x140d22f10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d22f10(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86690 symbol=SQ_ServerEnt_void0_0x140d86690 status=cleaned name=SQ_ServerEnt_void0_0x140d86690 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d86690(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d866e0 symbol=SQ_ServerEnt_void0_0x140d866e0 status=cleaned name=SQ_ServerEnt_void0_0x140d866e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d866e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86730 symbol=SQ_ServerEnt_void0_0x140d86730 status=cleaned name=SQ_ServerEnt_void0_0x140d86730 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d86730(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86b90 symbol=SQ_ServerEnt_void0_0x140d86b90 status=cleaned name=SQ_ServerEnt_void0_0x140d86b90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d86b90(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86c40 symbol=SQ_ServerEnt_void0_0x140d86c40 status=cleaned name=SQ_ServerEnt_void0_0x140d86c40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d86c40(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86c90 symbol=SQ_ServerEnt_void0_0x140d86c90 status=cleaned name=SQ_ServerEnt_void0_0x140d86c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d86c90(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86ce0 symbol=SQ_ServerEnt_void0_0x140d86ce0 status=cleaned name=SQ_ServerEnt_void0_0x140d86ce0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d86ce0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d87020 symbol=SQ_ServerEnt_void0_0x140d87020 status=cleaned name=SQ_ServerEnt_void0_0x140d87020 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d87020(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d87070 symbol=SQ_ServerEnt_void0_0x140d87070 status=cleaned name=SQ_ServerEnt_void0_0x140d87070 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d87070(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d870c0 symbol=SQ_ServerEnt_void0_0x140d870c0 status=cleaned name=SQ_ServerEnt_void0_0x140d870c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140d870c0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e65160 symbol=SQ_ServerEnt_void0_0x140e65160 status=cleaned name=SQ_ServerEnt_void0_0x140e65160 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e65160(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e65340 symbol=SQ_ServerEnt_void0_0x140e65340 status=cleaned name=SQ_ServerEnt_void0_0x140e65340 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e65340(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e65cb0 symbol=SQ_ServerEnt_void0_0x140e65cb0 status=cleaned name=SQ_ServerEnt_void0_0x140e65cb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e65cb0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e667f0 symbol=SQ_ServerEnt_void0_0x140e667f0 status=cleaned name=SQ_ServerEnt_void0_0x140e667f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e667f0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e668b0 symbol=SQ_ServerEnt_void0_0x140e668b0 status=cleaned name=SQ_ServerEnt_void0_0x140e668b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e668b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e66900 symbol=SQ_ServerEnt_void0_0x140e66900 status=cleaned name=SQ_ServerEnt_void0_0x140e66900 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e66900(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69c10 symbol=SQ_ServerEnt_void0_0x140e69c10 status=cleaned name=SQ_ServerEnt_void0_0x140e69c10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e69c10(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69c60 symbol=SQ_ServerEnt_void0_0x140e69c60 status=cleaned name=SQ_ServerEnt_void0_0x140e69c60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e69c60(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69cb0 symbol=SQ_ServerEnt_void0_0x140e69cb0 status=cleaned name=SQ_ServerEnt_void0_0x140e69cb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e69cb0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6c5e0 symbol=SQ_ServerEnt_void0_0x140e6c5e0 status=cleaned name=SQ_ServerEnt_void0_0x140e6c5e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e6c5e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6c630 symbol=SQ_ServerEnt_void0_0x140e6c630 status=cleaned name=SQ_ServerEnt_void0_0x140e6c630 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e6c630(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6d710 symbol=SQ_ServerEnt_void0_0x140e6d710 status=cleaned name=SQ_ServerEnt_void0_0x140e6d710 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e6d710(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6ebc0 symbol=SQ_ServerEnt_void0_0x140e6ebc0 status=cleaned name=SQ_ServerEnt_void0_0x140e6ebc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e6ebc0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6ecb0 symbol=SQ_ServerEnt_void0_0x140e6ecb0 status=cleaned name=SQ_ServerEnt_void0_0x140e6ecb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e6ecb0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e70a60 symbol=SQ_ServerEnt_void0_0x140e70a60 status=cleaned name=SQ_ServerEnt_void0_0x140e70a60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e70a60(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e70ab0 symbol=SQ_ServerEnt_void0_0x140e70ab0 status=cleaned name=SQ_ServerEnt_void0_0x140e70ab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e70ab0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e70f50 symbol=SQ_ServerEnt_void0_0x140e70f50 status=cleaned name=SQ_ServerEnt_void0_0x140e70f50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e70f50(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e71250 symbol=SQ_ServerEnt_void0_0x140e71250 status=cleaned name=SQ_ServerEnt_void0_0x140e71250 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e71250(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e718b0 symbol=SQ_ServerEnt_void0_0x140e718b0 status=cleaned name=SQ_ServerEnt_void0_0x140e718b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e718b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e71f60 symbol=SQ_ServerEnt_void0_0x140e71f60 status=cleaned name=SQ_ServerEnt_void0_0x140e71f60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e71f60(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e71fb0 symbol=SQ_ServerEnt_void0_0x140e71fb0 status=cleaned name=SQ_ServerEnt_void0_0x140e71fb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e71fb0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e72420 symbol=SQ_ServerEnt_void0_0x140e72420 status=cleaned name=SQ_ServerEnt_void0_0x140e72420 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e72420(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e729f0 symbol=SQ_ServerEnt_void0_0x140e729f0 status=cleaned name=SQ_ServerEnt_void0_0x140e729f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e729f0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e73680 symbol=SQ_ServerEnt_void0_0x140e73680 status=cleaned name=SQ_ServerEnt_void0_0x140e73680 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e73680(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e74be0 symbol=SQ_ServerEnt_void0_0x140e74be0 status=cleaned name=SQ_ServerEnt_void0_0x140e74be0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e74be0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e74c30 symbol=SQ_ServerEnt_void0_0x140e74c30 status=cleaned name=SQ_ServerEnt_void0_0x140e74c30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e74c30(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e74d00 symbol=SQ_ServerEnt_void0_0x140e74d00 status=cleaned name=SQ_ServerEnt_void0_0x140e74d00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e74d00(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e76830 symbol=SQ_ServerEnt_void0_0x140e76830 status=cleaned name=SQ_ServerEnt_void0_0x140e76830 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e76830(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e76ea0 symbol=SQ_ServerEnt_void0_0x140e76ea0 status=cleaned name=SQ_ServerEnt_void0_0x140e76ea0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e76ea0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e76ef0 symbol=SQ_ServerEnt_void0_0x140e76ef0 status=cleaned name=SQ_ServerEnt_void0_0x140e76ef0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e76ef0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e770a0 symbol=SQ_ServerEnt_void0_0x140e770a0 status=cleaned name=SQ_ServerEnt_void0_0x140e770a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e770a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e78060 symbol=SQ_ServerEnt_void0_0x140e78060 status=cleaned name=SQ_ServerEnt_void0_0x140e78060 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e78060(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e782c0 symbol=SQ_ServerEnt_void0_0x140e782c0 status=cleaned name=SQ_ServerEnt_void0_0x140e782c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e782c0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e78390 symbol=SQ_ServerEnt_void0_0x140e78390 status=cleaned name=SQ_ServerEnt_void0_0x140e78390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e78390(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e783e0 symbol=SQ_ServerEnt_void0_0x140e783e0 status=cleaned name=SQ_ServerEnt_void0_0x140e783e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e783e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e78fa0 symbol=SQ_ServerEnt_void0_0x140e78fa0 status=cleaned name=SQ_ServerEnt_void0_0x140e78fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e78fa0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7acf0 symbol=SQ_ServerEnt_void0_0x140e7acf0 status=cleaned name=SQ_ServerEnt_void0_0x140e7acf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e7acf0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7ad40 symbol=SQ_ServerEnt_void0_0x140e7ad40 status=cleaned name=SQ_ServerEnt_void0_0x140e7ad40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e7ad40(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7ad90 symbol=SQ_ServerEnt_void0_0x140e7ad90 status=cleaned name=SQ_ServerEnt_void0_0x140e7ad90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e7ad90(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7b840 symbol=SQ_ServerEnt_void0_0x140e7b840 status=cleaned name=SQ_ServerEnt_void0_0x140e7b840 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_void0_0x140e7b840(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VoidCall_SEC(ent);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140c87ed0 symbol=SQ_ServerEnt_bool1_0x140c87ed0 status=cleaned name=SQ_ServerEnt_bool1_0x140c87ed0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140c87ed0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140c88300 symbol=SQ_ServerEnt_bool1_0x140c88300 status=cleaned name=SQ_ServerEnt_bool1_0x140c88300 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140c88300(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140c88360 symbol=SQ_ServerEnt_bool1_0x140c88360 status=cleaned name=SQ_ServerEnt_bool1_0x140c88360 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140c88360(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140c88bf0 symbol=SQ_ServerEnt_bool1_0x140c88bf0 status=cleaned name=SQ_ServerEnt_bool1_0x140c88bf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140c88bf0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140c88c50 symbol=SQ_ServerEnt_bool1_0x140c88c50 status=cleaned name=SQ_ServerEnt_bool1_0x140c88c50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140c88c50(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d14140 symbol=SQ_ServerEnt_bool1_0x140d14140 status=cleaned name=SQ_ServerEnt_bool1_0x140d14140 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d14140(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d14210 symbol=SQ_ServerEnt_bool1_0x140d14210 status=cleaned name=SQ_ServerEnt_bool1_0x140d14210 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d14210(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d15c60 symbol=SQ_ServerEnt_bool1_0x140d15c60 status=cleaned name=SQ_ServerEnt_bool1_0x140d15c60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d15c60(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d171a0 symbol=SQ_ServerEnt_bool1_0x140d171a0 status=cleaned name=SQ_ServerEnt_bool1_0x140d171a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d171a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d17200 symbol=SQ_ServerEnt_bool1_0x140d17200 status=cleaned name=SQ_ServerEnt_bool1_0x140d17200 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d17200(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d17260 symbol=SQ_ServerEnt_bool1_0x140d17260 status=cleaned name=SQ_ServerEnt_bool1_0x140d17260 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d17260(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d172c0 symbol=SQ_ServerEnt_bool1_0x140d172c0 status=cleaned name=SQ_ServerEnt_bool1_0x140d172c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d172c0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d17980 symbol=SQ_ServerEnt_bool1_0x140d17980 status=cleaned name=SQ_ServerEnt_bool1_0x140d17980 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d17980(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86780 symbol=SQ_ServerEnt_bool1_0x140d86780 status=cleaned name=SQ_ServerEnt_bool1_0x140d86780 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d86780(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86840 symbol=SQ_ServerEnt_bool1_0x140d86840 status=cleaned name=SQ_ServerEnt_bool1_0x140d86840 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d86840(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86a60 symbol=SQ_ServerEnt_bool1_0x140d86a60 status=cleaned name=SQ_ServerEnt_bool1_0x140d86a60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d86a60(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86be0 symbol=SQ_ServerEnt_bool1_0x140d86be0 status=cleaned name=SQ_ServerEnt_bool1_0x140d86be0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140d86be0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69b50 symbol=SQ_ServerEnt_bool1_0x140e69b50 status=cleaned name=SQ_ServerEnt_bool1_0x140e69b50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140e69b50(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69d00 symbol=SQ_ServerEnt_bool1_0x140e69d00 status=cleaned name=SQ_ServerEnt_bool1_0x140e69d00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140e69d00(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e70250 symbol=SQ_ServerEnt_bool1_0x140e70250 status=cleaned name=SQ_ServerEnt_bool1_0x140e70250 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140e70250(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e71f00 symbol=SQ_ServerEnt_bool1_0x140e71f00 status=cleaned name=SQ_ServerEnt_bool1_0x140e71f00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140e71f00(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e76aa0 symbol=SQ_ServerEnt_bool1_0x140e76aa0 status=cleaned name=SQ_ServerEnt_bool1_0x140e76aa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_bool1_0x140e76aa0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_BoolCall_SEC(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1dfb0 symbol=SQ_ServerEnt_int1_0x140d1dfb0 status=cleaned name=SQ_ServerEnt_int1_0x140d1dfb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140d1dfb0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1e210 symbol=SQ_ServerEnt_int1_0x140d1e210 status=cleaned name=SQ_ServerEnt_int1_0x140d1e210 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140d1e210(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d20160 symbol=SQ_ServerEnt_int1_0x140d20160 status=cleaned name=SQ_ServerEnt_int1_0x140d20160 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140d20160(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d201d0 symbol=SQ_ServerEnt_int1_0x140d201d0 status=cleaned name=SQ_ServerEnt_int1_0x140d201d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140d201d0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d204b0 symbol=SQ_ServerEnt_int1_0x140d204b0 status=cleaned name=SQ_ServerEnt_int1_0x140d204b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140d204b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d206b0 symbol=SQ_ServerEnt_int1_0x140d206b0 status=cleaned name=SQ_ServerEnt_int1_0x140d206b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140d206b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d220e0 symbol=SQ_ServerEnt_int1_0x140d220e0 status=cleaned name=SQ_ServerEnt_int1_0x140d220e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140d220e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d22270 symbol=SQ_ServerEnt_int1_0x140d22270 status=cleaned name=SQ_ServerEnt_int1_0x140d22270 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140d22270(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e68940 symbol=SQ_ServerEnt_int1_0x140e68940 status=cleaned name=SQ_ServerEnt_int1_0x140e68940 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e68940(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e689b0 symbol=SQ_ServerEnt_int1_0x140e689b0 status=cleaned name=SQ_ServerEnt_int1_0x140e689b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e689b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e691a0 symbol=SQ_ServerEnt_int1_0x140e691a0 status=cleaned name=SQ_ServerEnt_int1_0x140e691a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e691a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e692c0 symbol=SQ_ServerEnt_int1_0x140e692c0 status=cleaned name=SQ_ServerEnt_int1_0x140e692c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e692c0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69390 symbol=SQ_ServerEnt_int1_0x140e69390 status=cleaned name=SQ_ServerEnt_int1_0x140e69390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e69390(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6f5a0 symbol=SQ_ServerEnt_int1_0x140e6f5a0 status=cleaned name=SQ_ServerEnt_int1_0x140e6f5a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e6f5a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6f610 symbol=SQ_ServerEnt_int1_0x140e6f610 status=cleaned name=SQ_ServerEnt_int1_0x140e6f610 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e6f610(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e72a40 symbol=SQ_ServerEnt_int1_0x140e72a40 status=cleaned name=SQ_ServerEnt_int1_0x140e72a40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e72a40(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e736d0 symbol=SQ_ServerEnt_int1_0x140e736d0 status=cleaned name=SQ_ServerEnt_int1_0x140e736d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e736d0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e74a10 symbol=SQ_ServerEnt_int1_0x140e74a10 status=cleaned name=SQ_ServerEnt_int1_0x140e74a10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e74a10(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e79920 symbol=SQ_ServerEnt_int1_0x140e79920 status=cleaned name=SQ_ServerEnt_int1_0x140e79920 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_int1_0x140e79920(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEC(&vm->m_pStackBase[1]);
    SQEnt_IntCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1dab0 symbol=SQ_ServerEnt_flt1_0x140d1dab0 status=cleaned name=SQ_ServerEnt_flt1_0x140d1dab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d1dab0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1fc40 symbol=SQ_ServerEnt_flt1_0x140d1fc40 status=cleaned name=SQ_ServerEnt_flt1_0x140d1fc40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d1fc40(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d22d40 symbol=SQ_ServerEnt_flt1_0x140d22d40 status=cleaned name=SQ_ServerEnt_flt1_0x140d22d40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d22d40(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d22db0 symbol=SQ_ServerEnt_flt1_0x140d22db0 status=cleaned name=SQ_ServerEnt_flt1_0x140d22db0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d22db0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d24b10 symbol=SQ_ServerEnt_flt1_0x140d24b10 status=cleaned name=SQ_ServerEnt_flt1_0x140d24b10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d24b10(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d868a0 symbol=SQ_ServerEnt_flt1_0x140d868a0 status=cleaned name=SQ_ServerEnt_flt1_0x140d868a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d868a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86910 symbol=SQ_ServerEnt_flt1_0x140d86910 status=cleaned name=SQ_ServerEnt_flt1_0x140d86910 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d86910(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86980 symbol=SQ_ServerEnt_flt1_0x140d86980 status=cleaned name=SQ_ServerEnt_flt1_0x140d86980 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d86980(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d869f0 symbol=SQ_ServerEnt_flt1_0x140d869f0 status=cleaned name=SQ_ServerEnt_flt1_0x140d869f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d869f0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d87190 symbol=SQ_ServerEnt_flt1_0x140d87190 status=cleaned name=SQ_ServerEnt_flt1_0x140d87190 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140d87190(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e65f90 symbol=SQ_ServerEnt_flt1_0x140e65f90 status=cleaned name=SQ_ServerEnt_flt1_0x140e65f90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e65f90(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e66490 symbol=SQ_ServerEnt_flt1_0x140e66490 status=cleaned name=SQ_ServerEnt_flt1_0x140e66490 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e66490(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e665b0 symbol=SQ_ServerEnt_flt1_0x140e665b0 status=cleaned name=SQ_ServerEnt_flt1_0x140e665b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e665b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e666d0 symbol=SQ_ServerEnt_flt1_0x140e666d0 status=cleaned name=SQ_ServerEnt_flt1_0x140e666d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e666d0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e68ac0 symbol=SQ_ServerEnt_flt1_0x140e68ac0 status=cleaned name=SQ_ServerEnt_flt1_0x140e68ac0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e68ac0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e68b30 symbol=SQ_ServerEnt_flt1_0x140e68b30 status=cleaned name=SQ_ServerEnt_flt1_0x140e68b30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e68b30(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e68ba0 symbol=SQ_ServerEnt_flt1_0x140e68ba0 status=cleaned name=SQ_ServerEnt_flt1_0x140e68ba0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e68ba0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e70450 symbol=SQ_ServerEnt_flt1_0x140e70450 status=cleaned name=SQ_ServerEnt_flt1_0x140e70450 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e70450(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e708e0 symbol=SQ_ServerEnt_flt1_0x140e708e0 status=cleaned name=SQ_ServerEnt_flt1_0x140e708e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e708e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e71690 symbol=SQ_ServerEnt_flt1_0x140e71690 status=cleaned name=SQ_ServerEnt_flt1_0x140e71690 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e71690(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e71db0 symbol=SQ_ServerEnt_flt1_0x140e71db0 status=cleaned name=SQ_ServerEnt_flt1_0x140e71db0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e71db0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e71e20 symbol=SQ_ServerEnt_flt1_0x140e71e20 status=cleaned name=SQ_ServerEnt_flt1_0x140e71e20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e71e20(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e71e90 symbol=SQ_ServerEnt_flt1_0x140e71e90 status=cleaned name=SQ_ServerEnt_flt1_0x140e71e90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e71e90(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e733e0 symbol=SQ_ServerEnt_flt1_0x140e733e0 status=cleaned name=SQ_ServerEnt_flt1_0x140e733e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e733e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e77ef0 symbol=SQ_ServerEnt_flt1_0x140e77ef0 status=cleaned name=SQ_ServerEnt_flt1_0x140e77ef0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e77ef0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e78630 symbol=SQ_ServerEnt_flt1_0x140e78630 status=cleaned name=SQ_ServerEnt_flt1_0x140e78630 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e78630(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e79390 symbol=SQ_ServerEnt_flt1_0x140e79390 status=cleaned name=SQ_ServerEnt_flt1_0x140e79390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e79390(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e79d20 symbol=SQ_ServerEnt_flt1_0x140e79d20 status=cleaned name=SQ_ServerEnt_flt1_0x140e79d20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_flt1_0x140e79d20(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    f32 a = SQGetFloat_SEC(&vm->m_pStackBase[1]);
    SQEnt_FloatCall_SEC(ent, a);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d17cf0 symbol=SQ_ServerEnt_str1_0x140d17cf0 status=cleaned name=SQ_ServerEnt_str1_0x140d17cf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d17cf0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d188e0 symbol=SQ_ServerEnt_str1_0x140d188e0 status=cleaned name=SQ_ServerEnt_str1_0x140d188e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d188e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d20340 symbol=SQ_ServerEnt_str1_0x140d20340 status=cleaned name=SQ_ServerEnt_str1_0x140d20340 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d20340(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d203a0 symbol=SQ_ServerEnt_str1_0x140d203a0 status=cleaned name=SQ_ServerEnt_str1_0x140d203a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d203a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d22390 symbol=SQ_ServerEnt_str1_0x140d22390 status=cleaned name=SQ_ServerEnt_str1_0x140d22390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d22390(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d23300 symbol=SQ_ServerEnt_str1_0x140d23300 status=cleaned name=SQ_ServerEnt_str1_0x140d23300 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d23300(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d23360 symbol=SQ_ServerEnt_str1_0x140d23360 status=cleaned name=SQ_ServerEnt_str1_0x140d23360 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d23360(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d24c70 symbol=SQ_ServerEnt_str1_0x140d24c70 status=cleaned name=SQ_ServerEnt_str1_0x140d24c70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d24c70(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86630 symbol=SQ_ServerEnt_str1_0x140d86630 status=cleaned name=SQ_ServerEnt_str1_0x140d86630 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d86630(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d86b30 symbol=SQ_ServerEnt_str1_0x140d86b30 status=cleaned name=SQ_ServerEnt_str1_0x140d86b30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140d86b30(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69090 symbol=SQ_ServerEnt_str1_0x140e69090 status=cleaned name=SQ_ServerEnt_str1_0x140e69090 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e69090(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69330 symbol=SQ_ServerEnt_str1_0x140e69330 status=cleaned name=SQ_ServerEnt_str1_0x140e69330 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e69330(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e697f0 symbol=SQ_ServerEnt_str1_0x140e697f0 status=cleaned name=SQ_ServerEnt_str1_0x140e697f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e697f0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e69af0 symbol=SQ_ServerEnt_str1_0x140e69af0 status=cleaned name=SQ_ServerEnt_str1_0x140e69af0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e69af0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6a1b0 symbol=SQ_ServerEnt_str1_0x140e6a1b0 status=cleaned name=SQ_ServerEnt_str1_0x140e6a1b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e6a1b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e6a210 symbol=SQ_ServerEnt_str1_0x140e6a210 status=cleaned name=SQ_ServerEnt_str1_0x140e6a210 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e6a210(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e758f0 symbol=SQ_ServerEnt_str1_0x140e758f0 status=cleaned name=SQ_ServerEnt_str1_0x140e758f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e758f0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e75a60 symbol=SQ_ServerEnt_str1_0x140e75a60 status=cleaned name=SQ_ServerEnt_str1_0x140e75a60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e75a60(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7bec0 symbol=SQ_ServerEnt_str1_0x140e7bec0 status=cleaned name=SQ_ServerEnt_str1_0x140e7bec0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e7bec0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7bfc0 symbol=SQ_ServerEnt_str1_0x140e7bfc0 status=cleaned name=SQ_ServerEnt_str1_0x140e7bfc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e7bfc0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7c1b0 symbol=SQ_ServerEnt_str1_0x140e7c1b0 status=cleaned name=SQ_ServerEnt_str1_0x140e7c1b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_str1_0x140e7c1b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_StrCall_SEC(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140c897d0 symbol=SQ_ServerEnt_vec1_0x140c897d0 status=cleaned name=SQ_ServerEnt_vec1_0x140c897d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140c897d0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140c89830 symbol=SQ_ServerEnt_vec1_0x140c89830 status=cleaned name=SQ_ServerEnt_vec1_0x140c89830 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140c89830(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140c89a80 symbol=SQ_ServerEnt_vec1_0x140c89a80 status=cleaned name=SQ_ServerEnt_vec1_0x140c89a80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140c89a80(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1b6d0 symbol=SQ_ServerEnt_vec1_0x140d1b6d0 status=cleaned name=SQ_ServerEnt_vec1_0x140d1b6d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1b6d0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1b730 symbol=SQ_ServerEnt_vec1_0x140d1b730 status=cleaned name=SQ_ServerEnt_vec1_0x140d1b730 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1b730(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1b790 symbol=SQ_ServerEnt_vec1_0x140d1b790 status=cleaned name=SQ_ServerEnt_vec1_0x140d1b790 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1b790(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1bcb0 symbol=SQ_ServerEnt_vec1_0x140d1bcb0 status=cleaned name=SQ_ServerEnt_vec1_0x140d1bcb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1bcb0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1bf80 symbol=SQ_ServerEnt_vec1_0x140d1bf80 status=cleaned name=SQ_ServerEnt_vec1_0x140d1bf80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1bf80(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1bfe0 symbol=SQ_ServerEnt_vec1_0x140d1bfe0 status=cleaned name=SQ_ServerEnt_vec1_0x140d1bfe0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1bfe0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1c2e0 symbol=SQ_ServerEnt_vec1_0x140d1c2e0 status=cleaned name=SQ_ServerEnt_vec1_0x140d1c2e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1c2e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1c340 symbol=SQ_ServerEnt_vec1_0x140d1c340 status=cleaned name=SQ_ServerEnt_vec1_0x140d1c340 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1c340(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1c3a0 symbol=SQ_ServerEnt_vec1_0x140d1c3a0 status=cleaned name=SQ_ServerEnt_vec1_0x140d1c3a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1c3a0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1c400 symbol=SQ_ServerEnt_vec1_0x140d1c400 status=cleaned name=SQ_ServerEnt_vec1_0x140d1c400 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1c400(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d1c460 symbol=SQ_ServerEnt_vec1_0x140d1c460 status=cleaned name=SQ_ServerEnt_vec1_0x140d1c460 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d1c460(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d22020 symbol=SQ_ServerEnt_vec1_0x140d22020 status=cleaned name=SQ_ServerEnt_vec1_0x140d22020 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d22020(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140d261d0 symbol=SQ_ServerEnt_vec1_0x140d261d0 status=cleaned name=SQ_ServerEnt_vec1_0x140d261d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140d261d0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e65070 symbol=SQ_ServerEnt_vec1_0x140e65070 status=cleaned name=SQ_ServerEnt_vec1_0x140e65070 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140e65070(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e722e0 symbol=SQ_ServerEnt_vec1_0x140e722e0 status=cleaned name=SQ_ServerEnt_vec1_0x140e722e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140e722e0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e73450 symbol=SQ_ServerEnt_vec1_0x140e73450 status=cleaned name=SQ_ServerEnt_vec1_0x140e73450 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140e73450(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e734b0 symbol=SQ_ServerEnt_vec1_0x140e734b0 status=cleaned name=SQ_ServerEnt_vec1_0x140e734b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140e734b0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e770f0 symbol=SQ_ServerEnt_vec1_0x140e770f0 status=cleaned name=SQ_ServerEnt_vec1_0x140e770f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140e770f0(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7a310 symbol=SQ_ServerEnt_vec1_0x140e7a310 status=cleaned name=SQ_ServerEnt_vec1_0x140e7a310 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140e7a310(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}

// @decomp va=0x140e7a370 symbol=SQ_ServerEnt_vec1_0x140e7a370 status=cleaned name=SQ_ServerEnt_vec1_0x140e7a370 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_vec1_0x140e7a370(SQVM_SEC* vm)
{
    void* ent;
    if (!sq_getentity_SEC(vm, &ent))
        return -1;
    SQEnt_VecCall_SEC(ent, &vm->m_pStackBase[1].m_vecVal);
    return SQCheckError_SEC(vm, 0);
}
