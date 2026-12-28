// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ClientScript
{
struct String
{
    u8 reserved[0x40];
    char text[1];
};

struct Object
{
    u32 m_nType, reserved;
    union
    {
        s32 i;
        float f;
        String* string;
    };
};

struct SharedState
{
    u8 reserved[0x4428];
    void* errorContext;
    u64 bucket;
    s32 error;
};

struct VM
{
    u8 reserved[0x58];
    Object* m_pStackBase;
    SharedState* shared;
};

struct DamageInfo
{
    u8 reserved[0x36];
    u8 m_bFlag36;
    u8 pad[0x15];
    u32 m_nField4C;
    u8 pad2[0x14];
    s32 m_nSourceNameIdx;
};

struct DamageHolder
{
    DamageInfo* mutableInfo;
    const DamageInfo* m_pReadOnly;
};

struct ClientList
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual s32 GetMaxClients() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual const char* GetClientName(s32) = 0;
};

extern "C" const u8 DamageClass_142317F20[];
extern "C" const char InvalidDamage_14143F260[];
extern "C" const char* const SourceNames_14131A348[];
extern "C" const char EmptyString_141324120[];
extern "C" ClientList* Clients_14D414768;

extern "C" void sq_pushinteger(VM*, s32);
extern "C" void SQ_PushString(VM*, const char*, int);
extern "C" void SQ_PushBool_141061CD0(VM*, int);
extern "C" bool CSquirrelVM_PopPendingError(void*, VM*);
extern "C" DamageHolder* SQUserData_CastType(VM*, const Object*, const u8*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" s32* GetEntityProperty_1407F1B40(VM*);
extern "C" u8 CheckDamage_14082B190(const Object*);
extern "C" const char** LookupString_14082BA60(const char**, s32);
extern "C" const char* GetString_14082C9A0(const char*, s32, const char*);
extern "C" void SetWorldFlag_1407FB700(s32, s32, bool);
extern "C" void SetIndexedFlag_1407FA590(s32, bool);

static FORCEINLINE s32 ToInt(const Object& value)
{
    if (value.m_nType == 0x5000002u)
        return value.i;
    return static_cast<s32>(value.f);
}

static FORCEINLINE s32 Finish(VM* vm, s32 result)
{
    SharedState* state = vm->shared;
    if (!state->error)
        return result;
    CSquirrelVM_PopPendingError(state->errorContext, vm);
    return -1;
}
}

using namespace ClientScript;

// @decomp va=0x140842070 symbol=Client_SQ_GetEntityPropertyInt_140842070 status=cleaned name=sub_140842070 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_GetEntityPropertyInt_140842070(VM* v)
{
    s32* pProp = GetEntityProperty_1407F1B40(v);
    s32 nRet;
    if (!pProp)
    {
        nRet = -1;
    }
    else
    {
        sq_pushinteger(v, pProp[1]);
        nRet = 1;
    }
    return Finish(v, nRet);
}

// @decomp va=0x140843750 symbol=Client_SQ_ValidateDamage_140843750 status=cleaned name=sub_140843750 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_ValidateDamage_140843750(VM* v)
{
    Object arg0 = v->m_pStackBase[1];
    if (arg0.m_nType == 0x1000001u || !SQUserData_CastType(v, &arg0, DamageClass_142317F20))
    {
        ScriptError_1408DDB70(InvalidDamage_14143F260);
    }
    return Finish(v, 0);
}

// @decomp va=0x1408437d0 symbol=Client_SQ_CheckDamage_1408437D0 status=cleaned name=sub_1408437d0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_CheckDamage_1408437D0(VM* v)
{
    Object arg0 = v->m_pStackBase[1];
    const Object* pArg0 = (arg0.m_nType == 0x1000001u) ? nullptr : &arg0;
    u8 bVal = CheckDamage_14082B190(pArg0);
    SQ_PushBool_141061CD0(v, bVal);
    return Finish(v, 1);
}

// @decomp va=0x140843a90 symbol=Client_SQ_DamageBit21Clear_140843A90 status=cleaned name=sub_140843a90 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_DamageBit21Clear_140843A90(VM* v)
{
    Object arg0 = v->m_pStackBase[1];
    u32 bVal;
    if (arg0.m_nType != 0x1000001u)
    {
        DamageHolder* pHolder = SQUserData_CastType(v, &arg0, DamageClass_142317F20);
        if (pHolder)
        {
            bVal = (~(pHolder->m_pReadOnly->m_nField4C >> 21)) & 1u;
            goto push_bool;
        }
    }
    ScriptError_1408DDB70(InvalidDamage_14143F260);
    bVal = 0;
push_bool:
    SQ_PushBool_141061CD0(v, bVal);
    return Finish(v, 1);
}

// @decomp va=0x140844250 symbol=Client_SQ_GetDamageSourceName_140844250 status=cleaned name=sub_140844250 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_GetDamageSourceName_140844250(VM* v)
{
    Object arg0 = v->m_pStackBase[1];
    const char* pszName;
    if (arg0.m_nType != 0x1000001u)
    {
        DamageHolder* pHolder = SQUserData_CastType(v, &arg0, DamageClass_142317F20);
        if (pHolder)
        {
            pszName = SourceNames_14131A348[pHolder->m_pReadOnly->m_nSourceNameIdx];
            goto push_str;
        }
    }
    ScriptError_1408DDB70(InvalidDamage_14143F260);
    pszName = EmptyString_141324120;
push_str:
    SQ_PushString(v, pszName, -1);
    return Finish(v, 1);
}

// @decomp va=0x140844860 symbol=Client_SQ_GetDamageFlag36_140844860 status=cleaned name=sub_140844860 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_GetDamageFlag36_140844860(VM* v)
{
    Object arg0 = v->m_pStackBase[1];
    u8 bVal;
    if (arg0.m_nType != 0x1000001u)
    {
        DamageHolder* pHolder = SQUserData_CastType(v, &arg0, DamageClass_142317F20);
        if (pHolder)
        {
            bVal = pHolder->m_pReadOnly->m_bFlag36;
            goto push_val;
        }
    }
    ScriptError_1408DDB70(InvalidDamage_14143F260);
    bVal = 0;
push_val:
    SQ_PushBool_141061CD0(v, bVal);
    return Finish(v, 1);
}

// @decomp va=0x1408481b0 symbol=Client_SQ_LookupString_1408481B0 status=cleaned name=sub_1408481b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_LookupString_1408481B0(VM* vm)
{
    s32 idx = ToInt(vm->m_pStackBase[1]);
    const char* outStr;
    const char** res = LookupString_14082BA60(&outStr, idx);
    SQ_PushString(vm, *res, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140848850 symbol=Client_SQ_GetStringByKey_140848850 status=cleaned name=sub_140848850 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_GetStringByKey_140848850(VM* v)
{
    Object* pBase = v->m_pStackBase;
    const char* pszC = pBase[3].string->text;
    s32 nB = ToInt(pBase[2]);
    const char* pszRes = GetString_14082C9A0(pBase[1].string->text, nB, pszC);
    SQ_PushString(v, pszRes, -1);
    return Finish(v, 1);
}

// @decomp va=0x140848ae0 symbol=Client_SQ_SetWorldFlag_140848AE0 status=cleaned name=sub_140848ae0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_SetWorldFlag_140848AE0(VM* vm)
{
    Object* base = vm->m_pStackBase;
    s32 c = base[3].i;
    s32 b = ToInt(base[2]);
    s32 a = ToInt(base[1]);
    SetWorldFlag_1407FB700(a, b, c != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140849680 symbol=Client_SQ_SetIndexedFlag_140849680 status=cleaned name=sub_140849680 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_SetIndexedFlag_140849680(VM* v)
{
    Object* pBase = v->m_pStackBase;
    s32 bVal = pBase[2].i;
    s32 nIdx = ToInt(pBase[1]);
    SetIndexedFlag_1407FA590(nIdx, bVal != 0);
    return Finish(v, 0);
}

// @decomp va=0x140849a60 symbol=Client_SQ_GetClientName_140849A60 status=cleaned name=sub_140849a60 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_SQ_GetClientName_140849A60(VM* v)
{
    Object* pBase = v->m_pStackBase;
    s32 idx = ToInt(pBase[1]);
    const char* pszName;
    if (idx < Clients_14D414768->GetMaxClients())
    {
        pszName = Clients_14D414768->GetClientName(idx);
    }
    else
    {
        pszName = EmptyString_141324120;
    }
    SQ_PushString(v, pszName, -1);
    return Finish(v, 1);
}
