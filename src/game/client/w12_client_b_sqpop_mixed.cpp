// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <emmintrin.h>

namespace ClientCommonInputReg
{
struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};
struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};
struct SQObject
{
    u32   m_Type;
    s32   m_Pad04;
    union { s64 m_Raw64; s32 m_nInt; SQRefCounted* m_pRef; };
};
struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable;
    u8       pad4050[0x98];
    SQObject m_Consts;
};
struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState;
    u8             pad68[0x10];
    u32            m_nTop;
    u8             pad7c[0x0c];
    SQObject*      m_pStack;
};
struct CSquirrelVM
{
    void* pad00;
    SQVM* m_hVM; // +0x08
};

struct ParamVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;
    FORCEINLINE void SetCount(int n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(int n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(elem + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;
    const char* m_pszFunction;
    const char* m_pszDescription;
    const char* m_pszReturnType;
    const char* m_pszArgTypes;
    u8          m_b28;
    u8          m_bIsStatic;
    u8          pad_2a[2];
    s32         m_nFlags;
    const char* m_pParamTypes;
    s32         m_nParamCount;
    s32         m_nReturnType;
    ParamVec    m_ParamVec;
    void*       m_pAdapter;
    FORCEINLINE ScriptFuncBinding() : m_pszFunction(nullptr), m_pszDescription(nullptr),
        m_pszReturnType(nullptr), m_pszArgTypes(nullptr), m_b28(1), m_bIsStatic(0),
        m_nFlags(0), m_pParamTypes(nullptr), m_nParamCount(0), m_nReturnType(0x21)
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
    }
    ~ScriptFuncBinding();
};
struct alignas(16) ScriptFuncBindingDyn : ScriptFuncBinding
{
    ScriptFuncBindingDyn();
    ~ScriptFuncBindingDyn();
};
} // namespace ClientCommonInputReg

using namespace ClientCommonInputReg;

extern "C"
{
    SQString* SQ_CreateString(void* pTable, const char* s, s32 len);
    void SQ_NewSlot(SQVM* v, s32 idx);
    void UtlMem_Init(ParamVec* v, int nGrow, s64 nInit);
    void ScriptVec_Reserve(ParamVec* v, int n);
    void ScriptVec_Grow(ParamVec* v, s64 num);
    void Script_RegisterFunc(CSquirrelVM* vm, void* b, u32 r8, bool r9, bool bFlag);
    extern CSquirrelVM* g_W12M_VM_14D4D9700;
    void RegisterInputScriptSubFuncs(CSquirrelVM* vm);
    void Adapter_SetInMenuForButtonCallbacks();
    void Adapter_RegisterButtonPressedCallback();
    void Adapter_DeregisterButtonPressedCallback();
    void Adapter_RegisterButtonReleasedCallback();
    void Adapter_DeregisterButtonReleasedCallback();
    void Adapter_RegisterMenuButtonPressedCallback();
    void Adapter_RegisterMenuButtonReleasedCallback();
    void Adapter_RegisterStickMovedCallback();
    void Adapter_DeregisterStickMovedCallback();
    void Adapter_RegisterConCommandTriggeredCallback();
    void Adapter_DeregisterConCommandTriggeredCallback();
    void Adapter_HudInput_PushContext();
    void Adapter_HudInput_PopContext();
    void Adapter_GetKeyCodeForBinding();
    void Adapter_GetKeyHeldBinding();
    void Adapter_GetKeyTappedBinding();
    void Adapter_InputGetAxis();
    void Adapter_InputIsButtonDown();
    void Adapter_RegisterNetworkedVariable();
    void Adapter_GetNetworkedVariableIndex();
    void Adapter_RegisterNetworkedVariableChangeCallback_bool();
    void Adapter_RegisterNetworkedVariableChangeCallback_int();
    void Adapter_RegisterNetworkedVariableChangeCallback_float();
    void Adapter_RegisterNetworkedVariableChangeCallback_time();
    void Adapter_RegisterNetworkedVariableChangeCallback_ent();
    void Adapter_GetGlobalNetEnt();
    void Adapter_GetGlobalNetTime();
    void Adapter_GetGlobalNetFloat();
    void Adapter_GetGlobalNetInt();
    void Adapter_GetGlobalNetBool();
}

void ParamVec::Reserve(int n) { ScriptVec_Reserve(this, n); }
void ParamVec::Grow(s64 num) { ScriptVec_Grow(this, num); }
FORCEINLINE ScriptFuncBindingDyn::ScriptFuncBindingDyn()
{
    UtlMem_Init(&m_ParamVec, 0, 0);
    m_ParamVec.m_Size = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&m_pszDescription), _mm_setzero_si128());
    m_pszFunction = nullptr;
    m_pszArgTypes = nullptr;
    m_b28 = 1;
    m_bIsStatic = 0;
    m_nReturnType = 0x21;
    m_pParamTypes = nullptr;
    m_nParamCount = 0;
}

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000) ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000) { SQRefCounted* pOld = dst.m_pRef; dst = src; if (!--pOld->m_nRefCount) pOld->Release(); }
    else { dst = src; }
}
FORCEINLINE void PushObj(SQVM* v, const SQObject& obj) { u32 idx = v->m_nTop; v->m_nTop = idx + 1; AssignObj(v->m_pStack[idx], obj); }
FORCEINLINE void PushStringInline(SQVM* v, const char* s)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQ_CreateString(ss->m_pStringTable, s, -1);
    SQObject obj; obj.m_Type = 0x08000010; obj.m_Pad04 = 0; obj.m_pRef = str; str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount; PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount) obj.m_pRef->Release();
}
FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj; obj.m_Type = 0x05000002; obj.m_Pad04 = 0; obj.m_Raw64 = 0; obj.m_nInt = val; PushObj(v, obj);
}
FORCEINLINE void RegConst(SQVM* v, const char* name, s32 val) { PushStringInline(v, name); PushIntInline(v, val); SQ_NewSlot(v, -3); }
FORCEINLINE void SQPopInline(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

// @decomp va=0x14088b690 symbol=RegisterCommonScriptFuncsAndConsts_14088B690 status=cleaned name=RegisterCommonScriptFuncsAndConsts subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterCommonScriptFuncsAndConsts_14088B690(CSquirrelVM* vm, bool bExtra)
{
    SQVM* v = vm->m_hVM;
    PushObj(v, v->m_pSharedState->m_Consts);
    RegConst(v, "SNDC_GLOBAL", 0);
    RegConst(v, "SNDC_PLAYER_GLOBAL", 1);
    RegConst(v, "SNDC_PLAYER_EXCLUSIVE", 2);
    RegConst(v, "SNDC_TITAN_SOUL", 3);
    RegConst(v, "SNDC_DEATH_BOX", 4);
    RegConst(v, "SNVT_BOOL", 0);
    RegConst(v, "SNVT_INT", 1);
    RegConst(v, "SNVT_UNSIGNED_INT", 2);
    RegConst(v, "SNVT_BIG_INT", 3);
    RegConst(v, "SNVT_FLOAT_RANGE", 4);
    RegConst(v, "SNVT_FLOAT_RANGE_OVER_TIME", 5);
    RegConst(v, "SNVT_TIME", 6);
    RegConst(v, "SNVT_ENTITY", 7);
    SQPopInline(v);
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_b28 = 0;
        s_bind_0.m_pszDescription = "Registers a named networked variable.";
        s_bind_0.m_pszReturnType = "void";
        s_bind_0.m_pszArgTypes = "string name, int SNDC_category, int SNVT_type, var defaultValue = 0, float rangemin = 0, float rangemax = 0";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pszScriptName = "RegisterNetworkedVariable";
        s_bind_0.m_pszFunction = "Script_RegisterNetworkedVariable";
        s_bind_0.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariable;
        Script_RegisterFunc(vm, &s_bind_0, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_b28 = 0;
        s_bind_1.m_pszDescription = "Gets the internal index used to reference a scripted network variable. For use with FX_PATTACH_SCRIPT_NETWORK_VAR.";
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_pszReturnType = "int";
        s_bind_1.m_pszArgTypes = "string name";
        s_bind_1.m_pszScriptName = "GetNetworkedVariableIndex";
        s_bind_1.m_pszFunction = "Script_GetNetworkedVariableIndex";
        s_bind_1.m_pAdapter = (void*)&Adapter_GetNetworkedVariableIndex;
        Script_RegisterFunc(vm, &s_bind_1, 0, true, false);
    }
    if (!bExtra)
    {
        {
            static ScriptFuncBinding s_bind_2;
            s_bind_2.m_pszReturnType = "void";
            s_bind_2.m_pszArgTypes = "string name, void functionref( entity ent, bool oldval, bool newval, bool actuallyChanged )";
            s_bind_2.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries if its value is not the default. In these cases, \"actuallyChanged\" will be false.";
            s_bind_2.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_bool";
            s_bind_2.m_b28 = 0;
            s_bind_2.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_BOOL>";
            s_bind_2.m_nFlags = 0;
            s_bind_2.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_bool;
            Script_RegisterFunc(vm, &s_bind_2, 0, true, false);
        }
        {
            static ScriptFuncBinding s_bind_3;
            s_bind_3.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries if its value is not the default. In these cases, \"actuallyChanged\" will be false.";
            s_bind_3.m_pszArgTypes = "string name, void functionref( entity ent, int oldval, int newval, bool actuallyChanged )";
            s_bind_3.m_pszReturnType = "void";
            s_bind_3.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_int";
            s_bind_3.m_b28 = 0;
            s_bind_3.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_INT>";
            s_bind_3.m_nFlags = 0;
            s_bind_3.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_int;
            Script_RegisterFunc(vm, &s_bind_3, 0, true, false);
        }
        {
            static ScriptFuncBindingDyn s_bind_4;
            s_bind_4.m_pszReturnType = "void";
            s_bind_4.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_float";
            s_bind_4.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries. In these cases, \"actuallyChanged\" will be false.";
            s_bind_4.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_FLOAT_RANGE>";
            s_bind_4.m_pszArgTypes = "string name, void functionref( entity ent, float oldval, float newval, bool actuallyChanged )";
            s_bind_4.m_b28 = 0;
            s_bind_4.m_nFlags = 0;
            s_bind_4.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_float;
            Script_RegisterFunc(vm, &s_bind_4, 0, true, false);
        }
        {
            static ScriptFuncBindingDyn s_bind_5;
            s_bind_5.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries. In these cases, \"actuallyChanged\" will be false.";
            s_bind_5.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_time";
            s_bind_5.m_pszReturnType = "void";
            s_bind_5.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_TIME>";
            s_bind_5.m_pszArgTypes = "string name, void functionref( entity ent, float oldval, float newval, bool actuallyChanged )";
            s_bind_5.m_b28 = 0;
            s_bind_5.m_nFlags = 0;
            s_bind_5.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_time;
            Script_RegisterFunc(vm, &s_bind_5, 0, true, false);
        }
        {
            static ScriptFuncBindingDyn s_bind_6;
            s_bind_6.m_pszReturnType = "void";
            s_bind_6.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries if its value is not null. In these cases, \"actuallyChanged\" will be false.";
            s_bind_6.m_b28 = 0;
            s_bind_6.m_pszArgTypes = "string name, void functionref( entity ent, entity oldval, entity newval, bool actuallyChanged )";
            s_bind_6.m_nFlags = 0;
            s_bind_6.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_ent";
            s_bind_6.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_ENTITY>";
            s_bind_6.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_ent;
            Script_RegisterFunc(vm, &s_bind_6, 0, true, false);
        }
    }
    {
        static ScriptFuncBindingDyn s_bind_7;
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszDescription = "Gets a global bool network variable (see RegisterNetworkedVariable)";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_pszScriptName = "GetGlobalNetBool";
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_pszFunction = "Script_GetGlobalNetBool_Client";
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszReturnType = nullptr;
        s_bind_7.m_pszArgTypes = nullptr;
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_nReturnType = 6;
        s_bind_7.m_ParamVec.SetCount(1);
        s_bind_7.m_ParamVec.AddToTail(34);
        s_bind_7.m_pAdapter = (void*)&Adapter_GetGlobalNetBool;
        Script_RegisterFunc(vm, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_8;
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszDescription = "Gets an global int network variable (see RegisterNetworkedVariable)";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_pszScriptName = "GetGlobalNetInt";
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_pszFunction = "Script_GetGlobalNetInt_Client";
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = nullptr;
        s_bind_8.m_pszArgTypes = nullptr;
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_nReturnType = 5;
        s_bind_8.m_ParamVec.SetCount(1);
        s_bind_8.m_ParamVec.AddToTail(34);
        s_bind_8.m_pAdapter = (void*)&Adapter_GetGlobalNetInt;
        Script_RegisterFunc(vm, &s_bind_8, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_9;
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszDescription = "Gets a global float network variable (see RegisterNetworkedVariable)";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszScriptName = "GetGlobalNetFloat";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_pszFunction = "Script_GetGlobalNetFloat_Client";
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_pszReturnType = nullptr;
        s_bind_9.m_pszArgTypes = nullptr;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_nReturnType = 1;
        s_bind_9.m_ParamVec.SetCount(1);
        s_bind_9.m_ParamVec.AddToTail(34);
        s_bind_9.m_pAdapter = (void*)&Adapter_GetGlobalNetFloat;
        Script_RegisterFunc(vm, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszDescription = "Gets a global time (float) network variable (see RegisterNetworkedVariable)";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_pszScriptName = "GetGlobalNetTime";
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_pszFunction = "Script_GetGlobalNetTime_Client";
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_pszReturnType = nullptr;
        s_bind_10.m_pszArgTypes = nullptr;
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_nReturnType = 1;
        s_bind_10.m_ParamVec.SetCount(1);
        s_bind_10.m_ParamVec.AddToTail(34);
        s_bind_10.m_pAdapter = (void*)&Adapter_GetGlobalNetTime;
        Script_RegisterFunc(vm, &s_bind_10, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Gets a global entity network variable (see RegisterNetworkedVariable)";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "GetGlobalNetEnt";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszFunction = "Script_GetGlobalNetEnt_Client";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_nReturnType = 13;
        s_bind_11.m_ParamVec.SetCount(1);
        s_bind_11.m_ParamVec.AddToTail(34);
        s_bind_11.m_pAdapter = (void*)&Adapter_GetGlobalNetEnt;
        Script_RegisterFunc(vm, &s_bind_11, 0, false, false);
    }
}

// @decomp va=0x140784ed0 symbol=RegisterInputScriptFuncs_140784ED0 status=cleaned name=RegisterInputScriptFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterInputScriptFuncs_140784ED0(CSquirrelVM* vm)
{
    RegisterInputScriptSubFuncs(vm);
    {
        static ScriptFuncBinding s_in_0;
        s_in_0.m_nReturnType = 6;
        s_in_0.m_ParamVec.m_Size = 0;
        s_in_0.m_pszDescription = "Given button id (ex: BUTTON_A), returns true if button is down.";
        s_in_0.m_pParamTypes = nullptr;
        s_in_0.m_pszScriptName = "InputIsButtonDown";
        s_in_0.m_nParamCount = 0;
        s_in_0.m_pszFunction = "ScriptInputIsButtonDown";
        s_in_0.m_bIsStatic = 0;
        s_in_0.m_pszReturnType = nullptr;
        s_in_0.m_pszArgTypes = nullptr;
        s_in_0.m_nFlags = 0;
        s_in_0.m_ParamVec.SetCount(1);
        s_in_0.m_ParamVec.AddToTail(5);
        s_in_0.m_pAdapter = (void*)&Adapter_InputIsButtonDown;
        Script_RegisterFunc(vm, &s_in_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_in_1;
        s_in_1.m_ParamVec.m_Size = 0;
        s_in_1.m_pszDescription = "Given axis id (ex: ANALOG_LEFT_X) returns the value of the axis, in the (-1,1) range.";
        s_in_1.m_pParamTypes = nullptr;
        s_in_1.m_pszScriptName = "InputGetAxis";
        s_in_1.m_nParamCount = 0;
        s_in_1.m_pszFunction = "ScriptInputGetAxis";
        s_in_1.m_bIsStatic = 0;
        s_in_1.m_pszReturnType = nullptr;
        s_in_1.m_pszArgTypes = nullptr;
        s_in_1.m_nFlags = 0;
        s_in_1.m_nReturnType = 1;
        s_in_1.m_ParamVec.SetCount(1);
        s_in_1.m_ParamVec.AddToTail(5);
        s_in_1.m_pAdapter = (void*)&Adapter_InputGetAxis;
        Script_RegisterFunc(vm, &s_in_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_in_2;
        s_in_2.m_ParamVec.m_Size = 0;
        s_in_2.m_pParamTypes = ".b";
        s_in_2.m_pszDescription = "";
        s_in_2.m_pszArgTypes = "inMenu";
        *(u64*)&s_in_2.m_nParamCount = 0;
        s_in_2.m_pszScriptName = "SetInMenuForButtonCallbacks";
        s_in_2.m_pszFunction = "SetInMenuForButtonCallbacks";
        s_in_2.m_bIsStatic = 0;
        s_in_2.m_pszReturnType = "void";
        s_in_2.m_nFlags = 0;
        s_in_2.m_pAdapter = (void*)&Adapter_SetInMenuForButtonCallbacks;
        Script_RegisterFunc(vm, &s_in_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_3;
        s_in_3.m_pszDescription = "";
        s_in_3.m_pszScriptName = "RegisterButtonPressedCallback";
        s_in_3.m_pszFunction = "RegisterButtonPressedCallback";
        s_in_3.m_ParamVec.m_Size = 0;
        s_in_3.m_pParamTypes = ".ic";
        *(u64*)&s_in_3.m_nParamCount = 0;
        s_in_3.m_bIsStatic = 0;
        s_in_3.m_pszReturnType = "void";
        s_in_3.m_pszArgTypes = "buttonID, callback";
        s_in_3.m_nFlags = 0;
        s_in_3.m_pAdapter = (void*)&Adapter_RegisterButtonPressedCallback;
        Script_RegisterFunc(vm, &s_in_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_4;
        s_in_4.m_pszDescription = "";
        s_in_4.m_pszScriptName = "DeregisterButtonPressedCallback";
        s_in_4.m_pszFunction = "DeregisterButtonPressedCallback";
        s_in_4.m_ParamVec.m_Size = 0;
        s_in_4.m_pParamTypes = ".ic";
        *(u64*)&s_in_4.m_nParamCount = 0;
        s_in_4.m_bIsStatic = 0;
        s_in_4.m_pszReturnType = "void";
        s_in_4.m_pszArgTypes = "buttonID, callback";
        s_in_4.m_nFlags = 0;
        s_in_4.m_pAdapter = (void*)&Adapter_DeregisterButtonPressedCallback;
        Script_RegisterFunc(vm, &s_in_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_5;
        s_in_5.m_pszDescription = "";
        s_in_5.m_pszScriptName = "RegisterButtonReleasedCallback";
        s_in_5.m_pszFunction = "RegisterButtonReleasedCallback";
        s_in_5.m_ParamVec.m_Size = 0;
        s_in_5.m_pParamTypes = ".ic";
        *(u64*)&s_in_5.m_nParamCount = 0;
        s_in_5.m_bIsStatic = 0;
        s_in_5.m_pszReturnType = "void";
        s_in_5.m_pszArgTypes = "buttonID, callback";
        s_in_5.m_nFlags = 0;
        s_in_5.m_pAdapter = (void*)&Adapter_RegisterButtonReleasedCallback;
        Script_RegisterFunc(vm, &s_in_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_6;
        s_in_6.m_pszDescription = "";
        s_in_6.m_pszScriptName = "DeregisterButtonReleasedCallback";
        s_in_6.m_pszFunction = "DeregisterButtonReleasedCallback";
        s_in_6.m_ParamVec.m_Size = 0;
        s_in_6.m_pParamTypes = ".ic";
        *(u64*)&s_in_6.m_nParamCount = 0;
        s_in_6.m_bIsStatic = 0;
        s_in_6.m_pszReturnType = "void";
        s_in_6.m_pszArgTypes = "buttonID, callback";
        s_in_6.m_nFlags = 0;
        s_in_6.m_pAdapter = (void*)&Adapter_DeregisterButtonReleasedCallback;
        Script_RegisterFunc(vm, &s_in_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_7;
        s_in_7.m_pszDescription = "";
        s_in_7.m_pszScriptName = "RegisterMenuButtonPressedCallback";
        s_in_7.m_pszFunction = "RegisterMenuButtonPressedCallback";
        s_in_7.m_ParamVec.m_Size = 0;
        s_in_7.m_pParamTypes = ".ic";
        *(u64*)&s_in_7.m_nParamCount = 0;
        s_in_7.m_bIsStatic = 0;
        s_in_7.m_pszReturnType = "void";
        s_in_7.m_pszArgTypes = "buttonID, callback";
        s_in_7.m_nFlags = 0;
        s_in_7.m_pAdapter = (void*)&Adapter_RegisterMenuButtonPressedCallback;
        Script_RegisterFunc(vm, &s_in_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_8;
        s_in_8.m_pszDescription = "";
        s_in_8.m_pszScriptName = "RegisterMenuButtonReleasedCallback";
        s_in_8.m_pszFunction = "RegisterMenuButtonReleasedCallback";
        s_in_8.m_ParamVec.m_Size = 0;
        s_in_8.m_pParamTypes = ".ic";
        *(u64*)&s_in_8.m_nParamCount = 0;
        s_in_8.m_bIsStatic = 0;
        s_in_8.m_pszReturnType = "void";
        s_in_8.m_pszArgTypes = "buttonID, callback";
        s_in_8.m_nFlags = 0;
        s_in_8.m_pAdapter = (void*)&Adapter_RegisterMenuButtonReleasedCallback;
        Script_RegisterFunc(vm, &s_in_8, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_9;
        s_in_9.m_pszDescription = "";
        s_in_9.m_pszScriptName = "RegisterStickMovedCallback";
        s_in_9.m_pszFunction = "RegisterStickMovedCallback";
        s_in_9.m_ParamVec.m_Size = 0;
        s_in_9.m_pParamTypes = ".ic";
        *(u64*)&s_in_9.m_nParamCount = 0;
        s_in_9.m_bIsStatic = 0;
        s_in_9.m_pszReturnType = "void";
        s_in_9.m_pszArgTypes = "axisID, callback";
        s_in_9.m_nFlags = 0;
        s_in_9.m_pAdapter = (void*)&Adapter_RegisterStickMovedCallback;
        Script_RegisterFunc(vm, &s_in_9, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_10;
        s_in_10.m_pszDescription = "";
        s_in_10.m_pszScriptName = "DeregisterStickMovedCallback";
        s_in_10.m_pszFunction = "DeregisterStickMovedCallback";
        s_in_10.m_ParamVec.m_Size = 0;
        s_in_10.m_pParamTypes = ".ic";
        *(u64*)&s_in_10.m_nParamCount = 0;
        s_in_10.m_bIsStatic = 0;
        s_in_10.m_pszReturnType = "void";
        s_in_10.m_pszArgTypes = "axisID, callback";
        s_in_10.m_nFlags = 0;
        s_in_10.m_pAdapter = (void*)&Adapter_DeregisterStickMovedCallback;
        Script_RegisterFunc(vm, &s_in_10, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_11;
        s_in_11.m_ParamVec.m_Size = 0;
        s_in_11.m_pszDescription = "Returns the TAPPED binding for a given key (like BUTTON_A)";
        s_in_11.m_pParamTypes = nullptr;
        s_in_11.m_pszScriptName = "GetKeyTappedBinding";
        s_in_11.m_nParamCount = 0;
        s_in_11.m_pszFunction = "Script_GetKeyTappedBinding";
        s_in_11.m_bIsStatic = 0;
        s_in_11.m_pszReturnType = nullptr;
        s_in_11.m_pszArgTypes = nullptr;
        s_in_11.m_nFlags = 0;
        s_in_11.m_nReturnType = 34;
        s_in_11.m_ParamVec.SetCount(1);
        s_in_11.m_ParamVec.AddToTail(5);
        s_in_11.m_pAdapter = (void*)&Adapter_GetKeyTappedBinding;
        Script_RegisterFunc(vm, &s_in_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_in_12;
        s_in_12.m_ParamVec.m_Size = 0;
        s_in_12.m_pszDescription = "Returns the HELD binding for a given key (like BUTTON_A)";
        s_in_12.m_pParamTypes = nullptr;
        s_in_12.m_pszScriptName = "GetKeyHeldBinding";
        s_in_12.m_nParamCount = 0;
        s_in_12.m_pszFunction = "Script_GetKeyHeldBinding";
        s_in_12.m_bIsStatic = 0;
        s_in_12.m_pszReturnType = nullptr;
        s_in_12.m_pszArgTypes = nullptr;
        s_in_12.m_nFlags = 0;
        s_in_12.m_nReturnType = 34;
        s_in_12.m_ParamVec.SetCount(1);
        s_in_12.m_ParamVec.AddToTail(5);
        s_in_12.m_pAdapter = (void*)&Adapter_GetKeyHeldBinding;
        Script_RegisterFunc(vm, &s_in_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_in_13;
        s_in_13.m_ParamVec.m_Size = 0;
        s_in_13.m_pszDescription = "Returns the keycode for given binding";
        s_in_13.m_pParamTypes = nullptr;
        s_in_13.m_pszScriptName = "GetKeyCodeForBinding";
        s_in_13.m_nParamCount = 0;
        s_in_13.m_pszFunction = "Script_GetKeyCodeForBinding";
        s_in_13.m_bIsStatic = 0;
        s_in_13.m_pszReturnType = nullptr;
        s_in_13.m_pszArgTypes = nullptr;
        s_in_13.m_nFlags = 0;
        s_in_13.m_nReturnType = 5;
        s_in_13.m_ParamVec.SetCount(1);
        s_in_13.m_ParamVec.AddToTail(34);
        s_in_13.m_pAdapter = (void*)&Adapter_GetKeyCodeForBinding;
        Script_RegisterFunc(vm, &s_in_13, 0, false, false);
    }
    if (vm == g_W12M_VM_14D4D9700)
    {
        {
            static ScriptFuncBinding s_in_14;
            s_in_14.m_pszDescription = "";
            s_in_14.m_pszScriptName = "RegisterConCommandTriggeredCallback";
            s_in_14.m_pszFunction = "RegisterConCommandTriggeredCallback";
            s_in_14.m_ParamVec.m_Size = 0;
            s_in_14.m_pParamTypes = ".sc";
            *(u64*)&s_in_14.m_nParamCount = 0;
            s_in_14.m_bIsStatic = 0;
            s_in_14.m_pszReturnType = "void";
            s_in_14.m_pszArgTypes = "commandName, callback";
            s_in_14.m_nFlags = 0;
            s_in_14.m_pAdapter = (void*)&Adapter_RegisterConCommandTriggeredCallback;
            Script_RegisterFunc(vm, &s_in_14, 0, true, false);
        }
        {
            static ScriptFuncBinding s_in_15;
            s_in_15.m_pszDescription = "";
            s_in_15.m_pszScriptName = "DeregisterConCommandTriggeredCallback";
            s_in_15.m_pszFunction = "DeregisterConCommandTriggeredCallback";
            s_in_15.m_ParamVec.m_Size = 0;
            s_in_15.m_pParamTypes = ".sc";
            *(u64*)&s_in_15.m_nParamCount = 0;
            s_in_15.m_bIsStatic = 0;
            s_in_15.m_pszReturnType = "void";
            s_in_15.m_pszArgTypes = "commandName, callback";
            s_in_15.m_nFlags = 0;
            s_in_15.m_pAdapter = (void*)&Adapter_DeregisterConCommandTriggeredCallback;
            Script_RegisterFunc(vm, &s_in_15, 0, true, false);
        }
        {
            static ScriptFuncBinding s_in_16;
            s_in_16.m_pszReturnType = "void";
            s_in_16.m_pszDescription = "Pushes an input context onto the stack to handle input events for hud elements. Only the context on the top of the stack will be used for input events.";
            s_in_16.m_b28 = 0;
            s_in_16.m_pszArgTypes = "HudInputContext context";
            s_in_16.m_nFlags = 0;
            s_in_16.m_pszScriptName = "HudInput_PushContext";
            s_in_16.m_pszFunction = "Script_HudInput_PushContext";
            s_in_16.m_pAdapter = (void*)&Adapter_HudInput_PushContext;
            Script_RegisterFunc(vm, &s_in_16, 0, true, false);
        }
        {
            static ScriptFuncBinding s_in_17;
            s_in_17.m_ParamVec.m_Size = 0;
            s_in_17.m_pszDescription = "Pops a context off the stack to handle input events for hud elements. Only the context on the top of the stack will be used for input events.";
            s_in_17.m_pParamTypes = nullptr;
            s_in_17.m_pszScriptName = "HudInput_PopContext";
            *(u64*)&s_in_17.m_nParamCount = 0;
            s_in_17.m_pszFunction = "Script_HudInput_PopContext";
            s_in_17.m_bIsStatic = 0;
            s_in_17.m_pszReturnType = nullptr;
            s_in_17.m_pszArgTypes = nullptr;
            s_in_17.m_nFlags = 0;
            s_in_17.m_pAdapter = (void*)&Adapter_HudInput_PopContext;
            Script_RegisterFunc(vm, &s_in_17, 0, false, false);
        }
    }
    SQVM* v = vm->m_hVM;
    PushObj(v, v->m_pSharedState->m_Consts);
    RegConst(v, "HIF_ALLOW_AUTOSPRINT_FORWARD", 1);
    RegConst(v, "HIF_BLOCK_WAYPOINT_FOCUS", 2);
    SQPopInline(v);
}
