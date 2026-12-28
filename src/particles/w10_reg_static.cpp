// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10RegStatic
{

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
    const char* m_pszScriptName;   // +0x00
    const char* m_pszFunction;     // +0x08
    const char* m_pszDescription;  // +0x10
    const char* m_pszReturnType;   // +0x18
    const char* m_pszArgTypes;     // +0x20
    u8          m_b28;             // +0x28
    u8          m_bIsStatic;       // +0x29
    u8          pad_2a[2];
    s32         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    s32         m_nParamCount;     // +0x38
    s32         m_nReturnType;     // +0x3c
    ParamVec    m_ParamVec;        // +0x40
    void*       m_pAdapter;        // +0x60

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

struct CSquirrelVM;

} // namespace W10RegStatic

using namespace W10RegStatic;

extern "C"
{
    extern CSquirrelVM* g_pScriptVM;
    void w10a_vec_reserve(ParamVec* v, int n);
    void w10a_vec_grow(ParamVec* v, s64 num);
    void w10a_reg_func(CSquirrelVM* vm, ScriptFuncBinding* b, u32 r8, bool bServerOnly, bool bFlag);
    void w10a_reg_const(CSquirrelVM* vm, const char* name, int val);
    void w10a_ad_2_140bc9b20();
    void w10a_ad_3_140bc9a10();
}

void ParamVec::Reserve(int n) { w10a_vec_reserve(this, n); }
void ParamVec::Grow(s64 num) { w10a_vec_grow(this, num); }

// @decomp va=0x140b71370 symbol=RegisterMatchScriptFunctions status=cleaned name=RegisterMatchScriptFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterMatchScriptFunctions()
{
    CSquirrelVM* pVM = g_pScriptVM;
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszArgTypes = "int typeIndex, asset modelAsset, asset effectAsset";
        s_bind_1.m_pszDescription = "";
        s_bind_1.m_pszScriptName = "ClientSidePickups_InitType";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszFunction = "Script_ClientSidePickups_InitType";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_nReturnType = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = "void";
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_ParamVec.SetCount(3);
        s_bind_1.m_ParamVec.AddToTail(5);
        s_bind_1.m_ParamVec.AddToTail(34);
        s_bind_1.m_ParamVec.AddToTail(34);
        s_bind_1.m_pAdapter = (void*)&w10a_ad_2_140bc9b20;
        w10a_reg_func(pVM, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_pszDescription = "";
        s_bind_2.m_pszArgTypes = "entity playerEnt, int pickupType, int amount, vector origin, int CSPUFLAGflags, int customFlags, int recieptID";
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszScriptName = "GrantClientSidePickup";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszFunction = "Script_GrantClientSidePickup";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_nReturnType = 0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = "void";
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_ParamVec.SetCount(7);
        s_bind_2.m_ParamVec.AddToTail(13);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_ParamVec.AddToTail(3);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_pAdapter = (void*)&w10a_ad_3_140bc9a10;
        w10a_reg_func(pVM, &s_bind_2, 0, false, false);
    }
    w10a_reg_const(pVM, "CSPUFLAG_SPAWN_POPUP", 1);
    w10a_reg_const(pVM, "CSPUFLAG_SPAWN_POPUPEXTRA", 2);
    w10a_reg_const(pVM, "CSPUFLAG_SPAWN_CANDYBOX", 4);
    w10a_reg_const(pVM, "CSPUFLAG_SPAWN_FOR_PLAYER_DEATH", 8);
    w10a_reg_const(pVM, "CSPUFLAG_SPAWN_LONG_TIMEOUT", 16);
}
