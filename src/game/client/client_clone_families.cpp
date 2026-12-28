#include "tier0/platform.h"

struct SQSharedState_CF
{
    u8    m_pad00[0x4428];
    void* m_pErrorCtx;
    u8    m_pad4430[8];
    int   m_nErrorFlag;
};

struct SQObject_CF
{
    union
    {
        u64 m_qTypeAndPad;
        struct
        {
            u32 m_nType;
            u32 m_nPad;
        };
    };
    union
    {
        s64   m_nInteger;
        int   m_nInt;
        float m_flFloat;
    };
};

struct SQVM_CF
{
    u8                m_pad00[0x54];
    int               m_nStackBase;
    SQObject_CF*      m_pStackBase;
    SQSharedState_CF* m_pShared;
};

struct IAnimEnt_CF
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void* ToPlayer() = 0; // +0x550
};

extern "C" void SQ_PushBool_CF(SQVM_CF* vm, int val);
extern "C" void SQ_ThrowVMError_CF(void* pErrCtx, SQVM_CF* vm);
extern "C" void SQ_ReportError_CF(const char* msg);

extern "C" u64 g_Bitset_142302FF0[2];
extern "C" u64 g_Bitset_142302FE0[2];
extern "C" u64 g_Bitset_14236CED8[2];
extern "C" u64 g_Bitset_14236CEC8[2];
extern "C" bool Vec2BoolFn_14078DEA0(const float*, const float*, bool);
extern "C" bool Vec2BoolFn_14082BDC0(const float*, const float*, bool);
extern "C" bool Vec2BoolFn_140BB5C10(const float*, const float*, bool);
extern "C" bool PlayerAnimCheck_140870860(void*);
extern "C" bool PlayerAnimCheck_140870920(void*);
extern "C" bool PlayerAnimCheck_1408709E0(void*);

static FORCEINLINE int SQ_CheckErrRet1(SQVM_CF* vm)
{
    SQSharedState_CF* pShared = vm->m_pShared;
    if (pShared->m_nErrorFlag == 0)
        return 1;
    SQ_ThrowVMError_CF(pShared->m_pErrorCtx, vm);
    return -1;
}

static FORCEINLINE int SQ_Bitset128TestImpl(SQVM_CF* vm, const u64* bits)
{
    int idx = (vm->m_pStackBase[1].m_nType == 0x05000002u) ? vm->m_pStackBase[1].m_nInt : static_cast<int>(vm->m_pStackBase[1].m_flFloat);
    int bSet;
    if (idx < 0)
        bSet = 0;
    else if (idx >= 128)
        bSet = 0;
    else
        bSet = static_cast<int>((bits[static_cast<u32>(idx) >> 6] >> (idx & 63)) & 1);
    SQ_PushBool_CF(vm, bSet);
    return SQ_CheckErrRet1(vm);
}

static FORCEINLINE int SQ_Vec2BoolImpl(SQVM_CF* vm, bool (*pfn)(const float*, const float*, bool))
{
    SQObject_CF* pBase = vm->m_pStackBase;
    const float* v2 = reinterpret_cast<const float*>(pBase[2].m_nInteger + 0x40);
    const float* v1 = reinterpret_cast<const float*>(pBase[1].m_nInteger + 0x40);
    bool b = (pBase[3].m_nInt != 0);
    SQ_PushBool_CF(vm, pfn(v1, v2, b));
    return SQ_CheckErrRet1(vm);
}

static FORCEINLINE bool IsPlayingAnimCheckImpl(IAnimEnt_CF* ent, const char* msgNull, const char* msgNotPlayer, bool (*pfn)(void*))
{
    if (!ent)
    {
        SQ_ReportError_CF(msgNull);
        return false;
    }
    void* player = ent->ToPlayer();
    if (!player)
    {
        SQ_ReportError_CF(msgNotPlayer);
        return false;
    }
    return pfn(player);
}

// @decomp va=0x140844f10 symbol=SQ_Bitset128Test_140844F10 status=cleaned name=sub_140844f10 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_Bitset128Test_140844F10(SQVM_CF* vm)
{
    return SQ_Bitset128TestImpl(vm, g_Bitset_142302FF0);
}

// @decomp va=0x140844fa0 symbol=SQ_Bitset128Test_140844FA0 status=cleaned name=sub_140844fa0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_Bitset128Test_140844FA0(SQVM_CF* vm)
{
    return SQ_Bitset128TestImpl(vm, g_Bitset_142302FE0);
}

// @decomp va=0x140bc6f10 symbol=SQ_Bitset128Test_140BC6F10 status=cleaned name=sub_140bc6f10 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_Bitset128Test_140BC6F10(SQVM_CF* vm)
{
    return SQ_Bitset128TestImpl(vm, g_Bitset_14236CED8);
}

// @decomp va=0x140bc6fa0 symbol=SQ_Bitset128Test_140BC6FA0 status=cleaned name=sub_140bc6fa0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_Bitset128Test_140BC6FA0(SQVM_CF* vm)
{
    return SQ_Bitset128TestImpl(vm, g_Bitset_14236CEC8);
}

// @decomp va=0x1407a9750 symbol=SQ_Vec2Bool_1407A9750 status=cleaned name=sub_1407a9750 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_Vec2Bool_1407A9750(SQVM_CF* vm)
{
    return SQ_Vec2BoolImpl(vm, Vec2BoolFn_14078DEA0);
}

// @decomp va=0x140847f90 symbol=SQ_Vec2Bool_140847F90 status=cleaned name=sub_140847f90 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_Vec2Bool_140847F90(SQVM_CF* vm)
{
    return SQ_Vec2BoolImpl(vm, Vec2BoolFn_14082BDC0);
}

// @decomp va=0x140bc7ce0 symbol=SQ_Vec2Bool_140BC7CE0 status=cleaned name=sub_140bc7ce0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_Vec2Bool_140BC7CE0(SQVM_CF* vm)
{
    return SQ_Vec2BoolImpl(vm, Vec2BoolFn_140BB5C10);
}

// @decomp va=0x140870810 symbol=IsPlayingAnimCheck_140870810 status=cleaned name=sub_140870810 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsPlayingAnimCheck_140870810(IAnimEnt_CF* ent)
{
    return IsPlayingAnimCheckImpl(ent,
        "IsPlayingFirstPersonAnimation(): No entity given\n",
        "IsPlayingFirstPersonAnimation(): Given entity is not a player\n",
        PlayerAnimCheck_140870860);
}

// @decomp va=0x1408708d0 symbol=IsPlayingAnimCheck_1408708D0 status=cleaned name=sub_1408708d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsPlayingAnimCheck_1408708D0(IAnimEnt_CF* ent)
{
    return IsPlayingAnimCheckImpl(ent,
        "IsPlayingFirstAndThirdPersonAnimation(): No entity given\n",
        "IsPlayingFirstAndThirdPersonAnimation(): Given entity is not a player\n",
        PlayerAnimCheck_140870920);
}

// @decomp va=0x140870990 symbol=IsPlayingAnimCheck_140870990 status=cleaned name=sub_140870990 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsPlayingAnimCheck_140870990(IAnimEnt_CF* ent)
{
    return IsPlayingAnimCheckImpl(ent,
        "IsPlayingParentedFirstAndThirdPersonAnimation(): No entity given\n",
        "IsPlayingParentedFirstAndThirdPersonAnimation(): Given entity is not a player\n",
        PlayerAnimCheck_1408709E0);
}
