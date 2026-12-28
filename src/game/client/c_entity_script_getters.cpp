#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity Squirrel native getter bindings (client_entities)
// ---------------------------------------------------------------------------

struct SQString_CEG
{
    u8 pad_00[0x40];
    char m_szText[1]; // +0x40
};

struct SQObject_CEG
{
    u32 m_nType;      // +0x00
    f32 m_flVecX;     // +0x04
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        SQString_CEG* m_pString;
        void* m_pPtr;
    };                // +0x08
};

struct SQSharedState_CEG
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;       // +0x4438
};

struct SQVM_CEG
{
    u8 pad_00[0x58];
    SQObject_CEG* m_pStackBase;   // +0x58
    SQSharedState_CEG* m_pShared; // +0x60
};

extern "C" {
extern u8 g_EntTypeDesc_CEG[];

u8 sq_getentity_CEG(SQVM_CEG* vm, void** outEnt);
void* sq_castentity_CEG(SQVM_CEG* vm, SQObject_CEG* slot, void* typeDesc);
void SQ_ReportError_CEG(void* pHandler, SQVM_CEG* vm);
void sq_pushbool_CEG(SQVM_CEG* vm, bool val);
void sq_pushentity_CEG(SQVM_CEG* vm, void* ent);
void sq_pushstring_CEG(SQVM_CEG* vm, const char* str, s32 len);
void sq_pushasset_CEG(SQVM_CEG* vm, const char* str, s32 len);

bool Ent_QueryBool_CEG(void* ent);
void* Ent_QueryPtr_CEG(void* ent);
const char* Ent_QueryStr_CEG(void* ent);
void* Ent_QueryPtrByInt_CEG(void* ent, s32 idx);
bool Ent_QueryBoolByInt_CEG(void* ent, s32 idx);
const char** Ent_QueryAsset_CEG(void* ent, const char** outStr);
bool Ent_QueryBoolByStr_CEG(void* ent, const char* str);
const char* Ent_QueryStrByInt_CEG(void* ent, s32 idx);
bool Ent_QueryBoolByEnt_CEG(void* ent, void* other);
}

static FORCEINLINE s32 SQ_CheckErr_CEG(SQVM_CEG* vm, s32 retCount)
{
    SQSharedState_CEG* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQ_ReportError_CEG(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_ArgToInt_CEG(const SQObject_CEG* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

extern "C" {

// @decomp va=0x14069c560 symbol=SQ_ClientEnt_str0_69c560 status=cleaned name=sub_14069c560 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69c560(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069c5f0 symbol=SQ_ClientEnt_bool0_69c5f0 status=cleaned name=sub_14069c5f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69c5f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069c9d0 symbol=SQ_ClientEnt_str0_69c9d0 status=cleaned name=sub_14069c9d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69c9d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069d440 symbol=SQ_ClientEnt_bool0_69d440 status=cleaned name=sub_14069d440 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69d440(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069d790 symbol=SQ_ClientEnt_str0_69d790 status=cleaned name=sub_14069d790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69d790(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069d820 symbol=SQ_ClientEnt_ptr0_69d820 status=cleaned name=sub_14069d820 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69d820(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069db60 symbol=SQ_ClientEnt_str0_69db60 status=cleaned name=sub_14069db60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69db60(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069dbf0 symbol=SQ_ClientEnt_str0_69dbf0 status=cleaned name=sub_14069dbf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69dbf0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e0f0 symbol=SQ_ClientEnt_bool_str1_69e0f0 status=cleaned name=sub_14069e0f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_69e0f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e2c0 symbol=SQ_ClientEnt_bool_int1_69e2c0 status=cleaned name=sub_14069e2c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69e2c0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e340 symbol=SQ_ClientEnt_bool_int1_69e340 status=cleaned name=sub_14069e340 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69e340(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e3c0 symbol=SQ_ClientEnt_bool_int1_69e3c0 status=cleaned name=sub_14069e3c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69e3c0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e440 symbol=SQ_ClientEnt_bool_int1_69e440 status=cleaned name=sub_14069e440 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69e440(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e5c0 symbol=SQ_ClientEnt_bool0_69e5c0 status=cleaned name=sub_14069e5c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69e5c0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e620 symbol=SQ_ClientEnt_bool0_69e620 status=cleaned name=sub_14069e620 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69e620(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e730 symbol=SQ_ClientEnt_bool0_69e730 status=cleaned name=sub_14069e730 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69e730(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e790 symbol=SQ_ClientEnt_bool0_69e790 status=cleaned name=sub_14069e790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69e790(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069e950 symbol=SQ_ClientEnt_ptr0_69e950 status=cleaned name=sub_14069e950 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69e950(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069ea90 symbol=SQ_ClientEnt_bool0_69ea90 status=cleaned name=sub_14069ea90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ea90(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069eaf0 symbol=SQ_ClientEnt_bool0_69eaf0 status=cleaned name=sub_14069eaf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69eaf0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069eb50 symbol=SQ_ClientEnt_bool0_69eb50 status=cleaned name=sub_14069eb50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69eb50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069ebb0 symbol=SQ_ClientEnt_bool0_69ebb0 status=cleaned name=sub_14069ebb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ebb0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069ecd0 symbol=SQ_ClientEnt_bool0_69ecd0 status=cleaned name=sub_14069ecd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ecd0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069ed30 symbol=SQ_ClientEnt_bool0_69ed30 status=cleaned name=sub_14069ed30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ed30(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069ed90 symbol=SQ_ClientEnt_bool0_69ed90 status=cleaned name=sub_14069ed90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ed90(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069edf0 symbol=SQ_ClientEnt_bool0_69edf0 status=cleaned name=sub_14069edf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69edf0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069f110 symbol=SQ_ClientEnt_bool0_69f110 status=cleaned name=sub_14069f110 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69f110(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069f2d0 symbol=SQ_ClientEnt_bool0_69f2d0 status=cleaned name=sub_14069f2d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69f2d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069f330 symbol=SQ_ClientEnt_bool_int1_69f330 status=cleaned name=sub_14069f330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69f330(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069f5c0 symbol=SQ_ClientEnt_ptr0_69f5c0 status=cleaned name=sub_14069f5c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69f5c0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069f830 symbol=SQ_ClientEnt_ptr0_69f830 status=cleaned name=sub_14069f830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69f830(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069fe10 symbol=SQ_ClientEnt_ptr0_69fe10 status=cleaned name=sub_14069fe10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69fe10(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069fe70 symbol=SQ_ClientEnt_ptr0_69fe70 status=cleaned name=sub_14069fe70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69fe70(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069fed0 symbol=SQ_ClientEnt_bool0_69fed0 status=cleaned name=sub_14069fed0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69fed0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069ff30 symbol=SQ_ClientEnt_bool0_69ff30 status=cleaned name=sub_14069ff30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ff30(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069ff90 symbol=SQ_ClientEnt_bool0_69ff90 status=cleaned name=sub_14069ff90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ff90(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14069fff0 symbol=SQ_ClientEnt_bool0_69fff0 status=cleaned name=sub_14069fff0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69fff0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a0050 symbol=SQ_ClientEnt_ptr0_6a0050 status=cleaned name=sub_1406a0050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a0050(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a00b0 symbol=SQ_ClientEnt_ptr0_6a00b0 status=cleaned name=sub_1406a00b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a00b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a0710 symbol=SQ_ClientEnt_ptr0_6a0710 status=cleaned name=sub_1406a0710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a0710(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a0840 symbol=SQ_ClientEnt_bool0_6a0840 status=cleaned name=sub_1406a0840 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a0840(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a08a0 symbol=SQ_ClientEnt_bool0_6a08a0 status=cleaned name=sub_1406a08a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a08a0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a0900 symbol=SQ_ClientEnt_bool0_6a0900 status=cleaned name=sub_1406a0900 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a0900(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a0960 symbol=SQ_ClientEnt_bool0_6a0960 status=cleaned name=sub_1406a0960 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a0960(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a0f20 symbol=SQ_ClientEnt_ptr0_6a0f20 status=cleaned name=sub_1406a0f20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a0f20(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1150 symbol=SQ_ClientEnt_bool0_6a1150 status=cleaned name=sub_1406a1150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1150(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1210 symbol=SQ_ClientEnt_bool0_6a1210 status=cleaned name=sub_1406a1210 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1210(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a13f0 symbol=SQ_ClientEnt_ptr0_6a13f0 status=cleaned name=sub_1406a13f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a13f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1530 symbol=SQ_ClientEnt_bool0_6a1530 status=cleaned name=sub_1406a1530 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1530(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1590 symbol=SQ_ClientEnt_bool0_6a1590 status=cleaned name=sub_1406a1590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1590(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a16b0 symbol=SQ_ClientEnt_bool0_6a16b0 status=cleaned name=sub_1406a16b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a16b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1710 symbol=SQ_ClientEnt_bool0_6a1710 status=cleaned name=sub_1406a1710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1710(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1770 symbol=SQ_ClientEnt_bool0_6a1770 status=cleaned name=sub_1406a1770 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1770(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1830 symbol=SQ_ClientEnt_ptr0_6a1830 status=cleaned name=sub_1406a1830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a1830(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1940 symbol=SQ_ClientEnt_bool0_6a1940 status=cleaned name=sub_1406a1940 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1940(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1ac0 symbol=SQ_ClientEnt_bool0_6a1ac0 status=cleaned name=sub_1406a1ac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1ac0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1bf0 symbol=SQ_ClientEnt_bool0_6a1bf0 status=cleaned name=sub_1406a1bf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1bf0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1f70 symbol=SQ_ClientEnt_bool0_6a1f70 status=cleaned name=sub_1406a1f70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1f70(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a1fd0 symbol=SQ_ClientEnt_bool0_6a1fd0 status=cleaned name=sub_1406a1fd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1fd0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a22f0 symbol=SQ_ClientEnt_bool0_6a22f0 status=cleaned name=sub_1406a22f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a22f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2350 symbol=SQ_ClientEnt_bool0_6a2350 status=cleaned name=sub_1406a2350 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2350(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a23b0 symbol=SQ_ClientEnt_bool0_6a23b0 status=cleaned name=sub_1406a23b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a23b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2410 symbol=SQ_ClientEnt_bool0_6a2410 status=cleaned name=sub_1406a2410 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2410(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2470 symbol=SQ_ClientEnt_bool0_6a2470 status=cleaned name=sub_1406a2470 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2470(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a24d0 symbol=SQ_ClientEnt_bool0_6a24d0 status=cleaned name=sub_1406a24d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a24d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2530 symbol=SQ_ClientEnt_bool0_6a2530 status=cleaned name=sub_1406a2530 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2530(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2590 symbol=SQ_ClientEnt_bool0_6a2590 status=cleaned name=sub_1406a2590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2590(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a25f0 symbol=SQ_ClientEnt_bool0_6a25f0 status=cleaned name=sub_1406a25f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a25f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2650 symbol=SQ_ClientEnt_bool0_6a2650 status=cleaned name=sub_1406a2650 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2650(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a26b0 symbol=SQ_ClientEnt_ptr0_6a26b0 status=cleaned name=sub_1406a26b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a26b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2710 symbol=SQ_ClientEnt_bool0_6a2710 status=cleaned name=sub_1406a2710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2710(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2770 symbol=SQ_ClientEnt_bool0_6a2770 status=cleaned name=sub_1406a2770 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2770(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a27d0 symbol=SQ_ClientEnt_bool0_6a27d0 status=cleaned name=sub_1406a27d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a27d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2830 symbol=SQ_ClientEnt_bool0_6a2830 status=cleaned name=sub_1406a2830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2830(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a2890 symbol=SQ_ClientEnt_bool0_6a2890 status=cleaned name=sub_1406a2890 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2890(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3150 symbol=SQ_ClientEnt_ptr0_6a3150 status=cleaned name=sub_1406a3150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a3150(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a31b0 symbol=SQ_ClientEnt_ptr0_6a31b0 status=cleaned name=sub_1406a31b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a31b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a32c0 symbol=SQ_ClientEnt_ptr0_6a32c0 status=cleaned name=sub_1406a32c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a32c0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3750 symbol=SQ_ClientEnt_bool_str1_6a3750 status=cleaned name=sub_1406a3750 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6a3750(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a37c0 symbol=SQ_ClientEnt_str0_6a37c0 status=cleaned name=sub_1406a37c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a37c0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3850 symbol=SQ_ClientEnt_str0_6a3850 status=cleaned name=sub_1406a3850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a3850(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a38e0 symbol=SQ_ClientEnt_asset0_6a38e0 status=cleaned name=sub_1406a38e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6a38e0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = Ent_QueryAsset_CEG(ent, &outStr);
    sq_pushasset_CEG(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3970 symbol=SQ_ClientEnt_asset0_6a3970 status=cleaned name=sub_1406a3970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6a3970(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = Ent_QueryAsset_CEG(ent, &outStr);
    sq_pushasset_CEG(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3a00 symbol=SQ_ClientEnt_asset0_6a3a00 status=cleaned name=sub_1406a3a00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6a3a00(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = Ent_QueryAsset_CEG(ent, &outStr);
    sq_pushasset_CEG(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3bc0 symbol=SQ_ClientEnt_bool_str1_6a3bc0 status=cleaned name=sub_1406a3bc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6a3bc0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3c30 symbol=SQ_ClientEnt_ptr0_6a3c30 status=cleaned name=sub_1406a3c30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a3c30(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3d40 symbol=SQ_ClientEnt_bool_str1_6a3d40 status=cleaned name=sub_1406a3d40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6a3d40(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a3f70 symbol=SQ_ClientEnt_str0_6a3f70 status=cleaned name=sub_1406a3f70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a3f70(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4000 symbol=SQ_ClientEnt_str0_6a4000 status=cleaned name=sub_1406a4000 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4000(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4090 symbol=SQ_ClientEnt_str0_6a4090 status=cleaned name=sub_1406a4090 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4090(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4120 symbol=SQ_ClientEnt_str0_6a4120 status=cleaned name=sub_1406a4120 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4120(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a41b0 symbol=SQ_ClientEnt_str0_6a41b0 status=cleaned name=sub_1406a41b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a41b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a43a0 symbol=SQ_ClientEnt_bool0_6a43a0 status=cleaned name=sub_1406a43a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a43a0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4970 symbol=SQ_ClientEnt_ptr0_6a4970 status=cleaned name=sub_1406a4970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a4970(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a49d0 symbol=SQ_ClientEnt_bool0_6a49d0 status=cleaned name=sub_1406a49d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a49d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4a30 symbol=SQ_ClientEnt_str0_6a4a30 status=cleaned name=sub_1406a4a30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4a30(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4ac0 symbol=SQ_ClientEnt_str0_6a4ac0 status=cleaned name=sub_1406a4ac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4ac0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4b50 symbol=SQ_ClientEnt_str0_6a4b50 status=cleaned name=sub_1406a4b50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4b50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4be0 symbol=SQ_ClientEnt_str0_6a4be0 status=cleaned name=sub_1406a4be0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4be0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4c70 symbol=SQ_ClientEnt_ptr0_6a4c70 status=cleaned name=sub_1406a4c70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a4c70(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4cd0 symbol=SQ_ClientEnt_bool0_6a4cd0 status=cleaned name=sub_1406a4cd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a4cd0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4e20 symbol=SQ_ClientEnt_ptr0_6a4e20 status=cleaned name=sub_1406a4e20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a4e20(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a4e80 symbol=SQ_ClientEnt_ptr0_6a4e80 status=cleaned name=sub_1406a4e80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a4e80(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a52d0 symbol=SQ_ClientEnt_ptr0_6a52d0 status=cleaned name=sub_1406a52d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a52d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a53a0 symbol=SQ_ClientEnt_bool0_6a53a0 status=cleaned name=sub_1406a53a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a53a0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a5400 symbol=SQ_ClientEnt_bool0_6a5400 status=cleaned name=sub_1406a5400 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a5400(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a5610 symbol=SQ_ClientEnt_bool0_6a5610 status=cleaned name=sub_1406a5610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a5610(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a5710 symbol=SQ_ClientEnt_bool0_6a5710 status=cleaned name=sub_1406a5710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a5710(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a5870 symbol=SQ_ClientEnt_bool0_6a5870 status=cleaned name=sub_1406a5870 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a5870(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a5c10 symbol=SQ_ClientEnt_ptr0_6a5c10 status=cleaned name=sub_1406a5c10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a5c10(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a5d40 symbol=SQ_ClientEnt_ptr0_6a5d40 status=cleaned name=sub_1406a5d40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a5d40(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a5da0 symbol=SQ_ClientEnt_ptr0_6a5da0 status=cleaned name=sub_1406a5da0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a5da0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a5f50 symbol=SQ_ClientEnt_ptr0_6a5f50 status=cleaned name=sub_1406a5f50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a5f50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a6110 symbol=SQ_ClientEnt_bool0_6a6110 status=cleaned name=sub_1406a6110 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a6110(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a68d0 symbol=SQ_ClientEnt_bool0_6a68d0 status=cleaned name=sub_1406a68d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a68d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a6be0 symbol=SQ_ClientEnt_bool_str1_6a6be0 status=cleaned name=sub_1406a6be0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6a6be0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a6c50 symbol=SQ_ClientEnt_bool0_6a6c50 status=cleaned name=sub_1406a6c50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a6c50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a6d80 symbol=SQ_ClientEnt_bool_int1_6a6d80 status=cleaned name=sub_1406a6d80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a6d80(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a6ea0 symbol=SQ_ClientEnt_bool0_6a6ea0 status=cleaned name=sub_1406a6ea0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a6ea0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a72d0 symbol=SQ_ClientEnt_ptr0_6a72d0 status=cleaned name=sub_1406a72d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a72d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a7330 symbol=SQ_ClientEnt_ptr0_6a7330 status=cleaned name=sub_1406a7330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a7330(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a80b0 symbol=SQ_ClientEnt_bool_int1_6a80b0 status=cleaned name=sub_1406a80b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a80b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a82d0 symbol=SQ_ClientEnt_bool_int1_6a82d0 status=cleaned name=sub_1406a82d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a82d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a8c70 symbol=SQ_ClientEnt_bool_int1_6a8c70 status=cleaned name=sub_1406a8c70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a8c70(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a8cf0 symbol=SQ_ClientEnt_bool_int1_6a8cf0 status=cleaned name=sub_1406a8cf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a8cf0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9170 symbol=SQ_ClientEnt_bool0_6a9170 status=cleaned name=sub_1406a9170 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9170(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a93e0 symbol=SQ_ClientEnt_bool0_6a93e0 status=cleaned name=sub_1406a93e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a93e0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9440 symbol=SQ_ClientEnt_bool0_6a9440 status=cleaned name=sub_1406a9440 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9440(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a96d0 symbol=SQ_ClientEnt_bool0_6a96d0 status=cleaned name=sub_1406a96d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a96d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9730 symbol=SQ_ClientEnt_bool0_6a9730 status=cleaned name=sub_1406a9730 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9730(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9790 symbol=SQ_ClientEnt_bool0_6a9790 status=cleaned name=sub_1406a9790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9790(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a97f0 symbol=SQ_ClientEnt_bool0_6a97f0 status=cleaned name=sub_1406a97f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a97f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9850 symbol=SQ_ClientEnt_bool0_6a9850 status=cleaned name=sub_1406a9850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9850(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a98b0 symbol=SQ_ClientEnt_bool0_6a98b0 status=cleaned name=sub_1406a98b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a98b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9910 symbol=SQ_ClientEnt_bool0_6a9910 status=cleaned name=sub_1406a9910 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9910(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9970 symbol=SQ_ClientEnt_bool0_6a9970 status=cleaned name=sub_1406a9970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9970(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a99d0 symbol=SQ_ClientEnt_bool0_6a99d0 status=cleaned name=sub_1406a99d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a99d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9a30 symbol=SQ_ClientEnt_bool0_6a9a30 status=cleaned name=sub_1406a9a30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9a30(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9a90 symbol=SQ_ClientEnt_bool0_6a9a90 status=cleaned name=sub_1406a9a90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9a90(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9af0 symbol=SQ_ClientEnt_ptr0_6a9af0 status=cleaned name=sub_1406a9af0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a9af0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9b50 symbol=SQ_ClientEnt_bool0_6a9b50 status=cleaned name=sub_1406a9b50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9b50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9ef0 symbol=SQ_ClientEnt_bool0_6a9ef0 status=cleaned name=sub_1406a9ef0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9ef0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9f50 symbol=SQ_ClientEnt_bool0_6a9f50 status=cleaned name=sub_1406a9f50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9f50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406a9fb0 symbol=SQ_ClientEnt_bool0_6a9fb0 status=cleaned name=sub_1406a9fb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9fb0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa1e0 symbol=SQ_ClientEnt_asset0_6aa1e0 status=cleaned name=sub_1406aa1e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6aa1e0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = Ent_QueryAsset_CEG(ent, &outStr);
    sq_pushasset_CEG(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa450 symbol=SQ_ClientEnt_bool0_6aa450 status=cleaned name=sub_1406aa450 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa450(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa5b0 symbol=SQ_ClientEnt_ptr0_6aa5b0 status=cleaned name=sub_1406aa5b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aa5b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa610 symbol=SQ_ClientEnt_ptr0_6aa610 status=cleaned name=sub_1406aa610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aa610(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa670 symbol=SQ_ClientEnt_bool0_6aa670 status=cleaned name=sub_1406aa670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa670(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa6d0 symbol=SQ_ClientEnt_bool0_6aa6d0 status=cleaned name=sub_1406aa6d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa6d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa730 symbol=SQ_ClientEnt_bool0_6aa730 status=cleaned name=sub_1406aa730 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa730(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa790 symbol=SQ_ClientEnt_bool0_6aa790 status=cleaned name=sub_1406aa790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa790(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa7f0 symbol=SQ_ClientEnt_bool0_6aa7f0 status=cleaned name=sub_1406aa7f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa7f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa850 symbol=SQ_ClientEnt_bool0_6aa850 status=cleaned name=sub_1406aa850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa850(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa8b0 symbol=SQ_ClientEnt_ptr0_6aa8b0 status=cleaned name=sub_1406aa8b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aa8b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aa9e0 symbol=SQ_ClientEnt_str0_6aa9e0 status=cleaned name=sub_1406aa9e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6aa9e0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aaa70 symbol=SQ_ClientEnt_ptr0_6aaa70 status=cleaned name=sub_1406aaa70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aaa70(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aaad0 symbol=SQ_ClientEnt_bool0_6aaad0 status=cleaned name=sub_1406aaad0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aaad0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aaca0 symbol=SQ_ClientEnt_bool_str1_6aaca0 status=cleaned name=sub_1406aaca0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6aaca0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aad10 symbol=SQ_ClientEnt_str0_6aad10 status=cleaned name=sub_1406aad10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6aad10(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aaf60 symbol=SQ_ClientEnt_asset0_6aaf60 status=cleaned name=sub_1406aaf60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6aaf60(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = Ent_QueryAsset_CEG(ent, &outStr);
    sq_pushasset_CEG(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab050 symbol=SQ_ClientEnt_asset0_6ab050 status=cleaned name=sub_1406ab050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6ab050(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = Ent_QueryAsset_CEG(ent, &outStr);
    sq_pushasset_CEG(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab140 symbol=SQ_ClientEnt_asset0_6ab140 status=cleaned name=sub_1406ab140 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6ab140(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = Ent_QueryAsset_CEG(ent, &outStr);
    sq_pushasset_CEG(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab2f0 symbol=SQ_ClientEnt_str0_6ab2f0 status=cleaned name=sub_1406ab2f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab2f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab410 symbol=SQ_ClientEnt_str0_6ab410 status=cleaned name=sub_1406ab410 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab410(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab500 symbol=SQ_ClientEnt_str0_6ab500 status=cleaned name=sub_1406ab500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab500(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab590 symbol=SQ_ClientEnt_str0_6ab590 status=cleaned name=sub_1406ab590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab590(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab620 symbol=SQ_ClientEnt_str0_6ab620 status=cleaned name=sub_1406ab620 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab620(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab6b0 symbol=SQ_ClientEnt_ptr0_6ab6b0 status=cleaned name=sub_1406ab6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ab6b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab710 symbol=SQ_ClientEnt_str0_6ab710 status=cleaned name=sub_1406ab710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab710(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab7a0 symbol=SQ_ClientEnt_str0_6ab7a0 status=cleaned name=sub_1406ab7a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab7a0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ab830 symbol=SQ_ClientEnt_bool_str1_6ab830 status=cleaned name=sub_1406ab830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6ab830(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406abab0 symbol=SQ_ClientEnt_bool0_6abab0 status=cleaned name=sub_1406abab0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6abab0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ac000 symbol=SQ_ClientEnt_ptr0_6ac000 status=cleaned name=sub_1406ac000 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ac000(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ac060 symbol=SQ_ClientEnt_ptr0_6ac060 status=cleaned name=sub_1406ac060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ac060(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ac0c0 symbol=SQ_ClientEnt_ptr0_6ac0c0 status=cleaned name=sub_1406ac0c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ac0c0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ac670 symbol=SQ_ClientEnt_str0_6ac670 status=cleaned name=sub_1406ac670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ac670(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ac700 symbol=SQ_ClientEnt_ptr0_6ac700 status=cleaned name=sub_1406ac700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ac700(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406acbd0 symbol=SQ_ClientEnt_ptr0_6acbd0 status=cleaned name=sub_1406acbd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6acbd0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406acc30 symbol=SQ_ClientEnt_bool0_6acc30 status=cleaned name=sub_1406acc30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6acc30(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406acc90 symbol=SQ_ClientEnt_bool0_6acc90 status=cleaned name=sub_1406acc90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6acc90(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406accf0 symbol=SQ_ClientEnt_ptr0_6accf0 status=cleaned name=sub_1406accf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6accf0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406acd50 symbol=SQ_ClientEnt_ptr0_6acd50 status=cleaned name=sub_1406acd50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6acd50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406acdb0 symbol=SQ_ClientEnt_bool0_6acdb0 status=cleaned name=sub_1406acdb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6acdb0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ad5e0 symbol=SQ_ClientEnt_ptr0_6ad5e0 status=cleaned name=sub_1406ad5e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ad5e0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ad920 symbol=SQ_ClientEnt_bool0_6ad920 status=cleaned name=sub_1406ad920 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ad920(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ad980 symbol=SQ_ClientEnt_ptr0_6ad980 status=cleaned name=sub_1406ad980 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ad980(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ad9e0 symbol=SQ_ClientEnt_bool0_6ad9e0 status=cleaned name=sub_1406ad9e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ad9e0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ada40 symbol=SQ_ClientEnt_bool0_6ada40 status=cleaned name=sub_1406ada40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ada40(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae1f0 symbol=SQ_ClientEnt_bool0_6ae1f0 status=cleaned name=sub_1406ae1f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae1f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae250 symbol=SQ_ClientEnt_bool0_6ae250 status=cleaned name=sub_1406ae250 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae250(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae2b0 symbol=SQ_ClientEnt_bool0_6ae2b0 status=cleaned name=sub_1406ae2b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae2b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae310 symbol=SQ_ClientEnt_bool0_6ae310 status=cleaned name=sub_1406ae310 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae310(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae370 symbol=SQ_ClientEnt_bool0_6ae370 status=cleaned name=sub_1406ae370 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae370(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae3d0 symbol=SQ_ClientEnt_bool0_6ae3d0 status=cleaned name=sub_1406ae3d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae3d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae430 symbol=SQ_ClientEnt_bool0_6ae430 status=cleaned name=sub_1406ae430 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae430(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae490 symbol=SQ_ClientEnt_bool0_6ae490 status=cleaned name=sub_1406ae490 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae490(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae4f0 symbol=SQ_ClientEnt_bool0_6ae4f0 status=cleaned name=sub_1406ae4f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae4f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae550 symbol=SQ_ClientEnt_bool0_6ae550 status=cleaned name=sub_1406ae550 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae550(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae5b0 symbol=SQ_ClientEnt_bool0_6ae5b0 status=cleaned name=sub_1406ae5b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae5b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae610 symbol=SQ_ClientEnt_bool0_6ae610 status=cleaned name=sub_1406ae610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae610(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae670 symbol=SQ_ClientEnt_bool0_6ae670 status=cleaned name=sub_1406ae670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae670(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae6d0 symbol=SQ_ClientEnt_bool_int1_6ae6d0 status=cleaned name=sub_1406ae6d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6ae6d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406ae970 symbol=SQ_ClientEnt_ptr_int1_6ae970 status=cleaned name=sub_1406ae970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6ae970(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aea80 symbol=SQ_ClientEnt_ptr_int1_6aea80 status=cleaned name=sub_1406aea80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aea80(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aeb00 symbol=SQ_ClientEnt_ptr_int1_6aeb00 status=cleaned name=sub_1406aeb00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aeb00(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aeb80 symbol=SQ_ClientEnt_ptr_int1_6aeb80 status=cleaned name=sub_1406aeb80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aeb80(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aec00 symbol=SQ_ClientEnt_ptr_int1_6aec00 status=cleaned name=sub_1406aec00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aec00(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aec80 symbol=SQ_ClientEnt_ptr0_6aec80 status=cleaned name=sub_1406aec80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aec80(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aece0 symbol=SQ_ClientEnt_ptr0_6aece0 status=cleaned name=sub_1406aece0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aece0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406aed40 symbol=SQ_ClientEnt_ptr_int1_6aed40 status=cleaned name=sub_1406aed40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aed40(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406afb60 symbol=SQ_ClientEnt_bool_str1_6afb60 status=cleaned name=sub_1406afb60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6afb60(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406afbd0 symbol=SQ_ClientEnt_bool_str1_6afbd0 status=cleaned name=sub_1406afbd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6afbd0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406afc40 symbol=SQ_ClientEnt_bool0_6afc40 status=cleaned name=sub_1406afc40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6afc40(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406afe40 symbol=SQ_ClientEnt_str0_6afe40 status=cleaned name=sub_1406afe40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6afe40(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b0220 symbol=SQ_ClientEnt_str_int1_6b0220 status=cleaned name=sub_1406b0220 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str_int1_6b0220(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushstring_CEG(vm, Ent_QueryStrByInt_CEG(ent, idx), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b09d0 symbol=SQ_ClientEnt_str_int1_6b09d0 status=cleaned name=sub_1406b09d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str_int1_6b09d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushstring_CEG(vm, Ent_QueryStrByInt_CEG(ent, idx), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b0d00 symbol=SQ_ClientEnt_bool0_6b0d00 status=cleaned name=sub_1406b0d00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b0d00(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b0e50 symbol=SQ_ClientEnt_ptr_int1_6b0e50 status=cleaned name=sub_1406b0e50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b0e50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b0ed0 symbol=SQ_ClientEnt_ptr_int1_6b0ed0 status=cleaned name=sub_1406b0ed0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b0ed0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b0f50 symbol=SQ_ClientEnt_ptr_int1_6b0f50 status=cleaned name=sub_1406b0f50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b0f50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b0fd0 symbol=SQ_ClientEnt_ptr_int1_6b0fd0 status=cleaned name=sub_1406b0fd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b0fd0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b1050 symbol=SQ_ClientEnt_ptr_int1_6b1050 status=cleaned name=sub_1406b1050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b1050(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b10d0 symbol=SQ_ClientEnt_bool0_6b10d0 status=cleaned name=sub_1406b10d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b10d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b16c0 symbol=SQ_ClientEnt_bool_str1_6b16c0 status=cleaned name=sub_1406b16c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6b16c0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_CEG(vm, Ent_QueryBoolByStr_CEG(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b19a0 symbol=SQ_ClientEnt_bool0_6b19a0 status=cleaned name=sub_1406b19a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b19a0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b1a00 symbol=SQ_ClientEnt_bool0_6b1a00 status=cleaned name=sub_1406b1a00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b1a00(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b1a60 symbol=SQ_ClientEnt_bool0_6b1a60 status=cleaned name=sub_1406b1a60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b1a60(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b1ac0 symbol=SQ_ClientEnt_bool0_6b1ac0 status=cleaned name=sub_1406b1ac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b1ac0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b1b20 symbol=SQ_ClientEnt_asset0_6b1b20 status=cleaned name=sub_1406b1b20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6b1b20(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = Ent_QueryAsset_CEG(ent, &outStr);
    sq_pushasset_CEG(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b1f50 symbol=SQ_ClientEnt_str0_6b1f50 status=cleaned name=sub_1406b1f50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b1f50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b1fe0 symbol=SQ_ClientEnt_str0_6b1fe0 status=cleaned name=sub_1406b1fe0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b1fe0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b2070 symbol=SQ_ClientEnt_str0_6b2070 status=cleaned name=sub_1406b2070 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2070(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b2100 symbol=SQ_ClientEnt_str0_6b2100 status=cleaned name=sub_1406b2100 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2100(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b2240 symbol=SQ_ClientEnt_str0_6b2240 status=cleaned name=sub_1406b2240 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2240(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b22d0 symbol=SQ_ClientEnt_bool0_6b22d0 status=cleaned name=sub_1406b22d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b22d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b2330 symbol=SQ_ClientEnt_bool0_6b2330 status=cleaned name=sub_1406b2330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b2330(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b2390 symbol=SQ_ClientEnt_bool0_6b2390 status=cleaned name=sub_1406b2390 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b2390(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b24a0 symbol=SQ_ClientEnt_bool0_6b24a0 status=cleaned name=sub_1406b24a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b24a0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b2500 symbol=SQ_ClientEnt_str0_6b2500 status=cleaned name=sub_1406b2500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2500(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1406b2640 symbol=SQ_ClientEnt_str0_6b2640 status=cleaned name=sub_1406b2640 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2640(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14070bbe0 symbol=SQ_ClientEnt_ptr0_70bbe0 status=cleaned name=sub_14070bbe0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70bbe0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14070be60 symbol=SQ_ClientEnt_ptr0_70be60 status=cleaned name=sub_14070be60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70be60(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14070c640 symbol=SQ_ClientEnt_bool0_70c640 status=cleaned name=sub_14070c640 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_70c640(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14070c6a0 symbol=SQ_ClientEnt_ptr0_70c6a0 status=cleaned name=sub_14070c6a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70c6a0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14070c700 symbol=SQ_ClientEnt_ptr0_70c700 status=cleaned name=sub_14070c700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70c700(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14070c760 symbol=SQ_ClientEnt_bool0_70c760 status=cleaned name=sub_14070c760 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_70c760(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14070cb60 symbol=SQ_ClientEnt_ptr0_70cb60 status=cleaned name=sub_14070cb60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70cb60(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x140849c90 symbol=SQ_ClientEnt_ptr0_849c90 status=cleaned name=sub_140849c90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_849c90(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x140849cf0 symbol=SQ_ClientEnt_bool0_849cf0 status=cleaned name=sub_140849cf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_849cf0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x140849d50 symbol=SQ_ClientEnt_bool0_849d50 status=cleaned name=sub_140849d50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_849d50(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x140849f00 symbol=SQ_ClientEnt_ptr0_849f00 status=cleaned name=sub_140849f00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_849f00(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x14084a3f0 symbol=SQ_ClientEnt_bool0_84a3f0 status=cleaned name=sub_14084a3f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_84a3f0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fb9b0 symbol=SQ_ClientEnt_ptr0_8fb9b0 status=cleaned name=sub_1408fb9b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_8fb9b0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fc010 symbol=SQ_ClientEnt_bool0_8fc010 status=cleaned name=sub_1408fc010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_8fc010(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fc070 symbol=SQ_ClientEnt_ptr0_8fc070 status=cleaned name=sub_1408fc070 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_8fc070(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fc6a0 symbol=SQ_ClientEnt_bool0_8fc6a0 status=cleaned name=sub_1408fc6a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_8fc6a0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fc700 symbol=SQ_ClientEnt_bool0_8fc700 status=cleaned name=sub_1408fc700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_8fc700(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fc830 symbol=SQ_ClientEnt_ptr0_8fc830 status=cleaned name=sub_1408fc830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_8fc830(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushentity_CEG(vm, Ent_QueryPtr_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fc890 symbol=SQ_ClientEnt_bool0_8fc890 status=cleaned name=sub_1408fc890 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_8fc890(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushbool_CEG(vm, Ent_QueryBool_CEG(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fcc90 symbol=SQ_ClientEnt_bool_int1_8fcc90 status=cleaned name=sub_1408fcc90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_8fcc90(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_CEG(vm, Ent_QueryBoolByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fd050 symbol=SQ_ClientEnt_str0_8fd050 status=cleaned name=sub_1408fd050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_8fd050(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fd240 symbol=SQ_ClientEnt_str_int1_8fd240 status=cleaned name=sub_1408fd240 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str_int1_8fd240(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushstring_CEG(vm, Ent_QueryStrByInt_CEG(ent, idx), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fd610 symbol=SQ_ClientEnt_ptr_int1_8fd610 status=cleaned name=sub_1408fd610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_8fd610(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fd690 symbol=SQ_ClientEnt_str0_8fd690 status=cleaned name=sub_1408fd690 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_8fd690(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    sq_pushstring_CEG(vm, Ent_QueryStr_CEG(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fd7d0 symbol=SQ_ClientEnt_str_int1_8fd7d0 status=cleaned name=sub_1408fd7d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str_int1_8fd7d0(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushstring_CEG(vm, Ent_QueryStrByInt_CEG(ent, idx), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

// @decomp va=0x1408fd870 symbol=SQ_ClientEnt_ptr_int1_8fd870 status=cleaned name=sub_1408fd870 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_8fd870(SQVM_CEG* vm)
{
    void* ent;
    if (!sq_getentity_CEG(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushentity_CEG(vm, Ent_QueryPtrByInt_CEG(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

} // extern "C"
