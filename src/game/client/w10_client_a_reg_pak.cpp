// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10PakReg
{
struct ParamVec
{
    u32* m_pMemory;        // +0x00
    s64  m_nCapacity;      // +0x08
    s64  m_nCountAndGrow;  // +0x10
    s32  m_nSize;          // +0x18
    s32  m_nPad1c;         // +0x1c
    ~ParamVec();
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
    ~ScriptFuncBinding();
};
} // namespace W10PakReg
using namespace W10PakReg;

extern "C"
{
    extern void* g_w10pk_vm;
    void w10pk_vec_ensure(ParamVec* v, s32 count);
    void w10pk_vec_grow(ParamVec* v, s64 delta);
    void w10pk_reg_const(void* vm, const char* name, s32 val);
    void w10pk_reg_guts(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void w10pk_ad_1406a5e00();
    void w10pk_ad_1406a5eb0();
}

static __forceinline void w10pk_add_param(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        w10pk_vec_grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x1406408c0 symbol=RegisterPakFileScriptFunctions status=matched name=RegisterPakFileScriptFunctions subsys=client_entities
extern "C" void RegisterPakFileScriptFunctions()
{
    void* vm = g_w10pk_vm;
    {
        static ScriptFuncBinding s_w10pk_0;
        s_w10pk_0.m_nReturnType = 5;
        s_w10pk_0.m_ParamVec.m_nSize = 0;
        s_w10pk_0.m_pszDescription = "Start async load of an asset pakfile. Return the file handle or -1 if it fails. ClientCodeCallback_PakRequestFinished is called with the file status when load succeeds or fails.";
        s_w10pk_0.m_pParamTypes = nullptr;
        s_w10pk_0.m_pszArgTypes = "string rpakPath";
        s_w10pk_0.m_nParamCount = 0;
        s_w10pk_0.m_pszScriptName = "ClientPakFile_RequestAsyncLoad";
        s_w10pk_0.m_pszFunction = "ClientPakFile_RequestAsyncLoad";
        s_w10pk_0.m_bIsStatic = 0;
        s_w10pk_0.m_pszReturnType = "int";
        s_w10pk_0.m_nFlags = 0;
        s_w10pk_0.m_ParamVec.m_nCountAndGrow = 1;
        w10pk_vec_ensure(&s_w10pk_0.m_ParamVec, 1);
        w10pk_add_param(s_w10pk_0.m_ParamVec, 0x22);
        s_w10pk_0.m_pAdapter = (void*)&w10pk_ad_1406a5eb0;
        w10pk_reg_guts(vm, &s_w10pk_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10pk_1;
        s_w10pk_1.m_ParamVec.m_nSize = 0;
        s_w10pk_1.m_pszDescription = "Unload a loaded asset pakfile. Returns an error code or PAK_STATUS_FREED on success.";
        s_w10pk_1.m_pParamTypes = nullptr;
        s_w10pk_1.m_pszArgTypes = "int pakId";
        s_w10pk_1.m_nParamCount = 0;
        s_w10pk_1.m_pszScriptName = "ClientPakFile_Unload";
        s_w10pk_1.m_pszFunction = "ClientPakFile_Unload";
        s_w10pk_1.m_bIsStatic = 0;
        s_w10pk_1.m_pszReturnType = "int";
        s_w10pk_1.m_nFlags = 0;
        s_w10pk_1.m_nReturnType = 5;
        s_w10pk_1.m_ParamVec.m_nCountAndGrow = 1;
        w10pk_vec_ensure(&s_w10pk_1.m_ParamVec, 1);
        w10pk_add_param(s_w10pk_1.m_ParamVec, 0x5);
        s_w10pk_1.m_pAdapter = (void*)&w10pk_ad_1406a5e00;
        w10pk_reg_guts(vm, &s_w10pk_1, 0, false, false);
        w10pk_reg_const(vm, "PAK_STATUS_FREED", 0);
        w10pk_reg_const(vm, "PAK_STATUS_LOAD_PENDING", 1);
        w10pk_reg_const(vm, "PAK_STATUS_LOAD_REPAK_RUNNING", 2);
        w10pk_reg_const(vm, "PAK_STATUS_LOAD_REPAK_DONE", 3);
        w10pk_reg_const(vm, "PAK_STATUS_LOAD_STARTING", 4);
        w10pk_reg_const(vm, "PAK_STATUS_LOAD_PAKHDR", 5);
        w10pk_reg_const(vm, "PAK_STATUS_LOAD_PATCH_INIT", 6);
        w10pk_reg_const(vm, "PAK_STATUS_LOAD_PATCH_EDIT_STREAM", 7);
        w10pk_reg_const(vm, "PAK_STATUS_LOAD_ASSETS", 8);
        w10pk_reg_const(vm, "PAK_STATUS_LOADED", 9);
        w10pk_reg_const(vm, "PAK_STATUS_UNLOAD_PENDING", 10);
        w10pk_reg_const(vm, "PAK_STATUS_FREE_PENDING", 11);
        w10pk_reg_const(vm, "PAK_STATUS_CANCELING", 12);
        w10pk_reg_const(vm, "PAK_STATUS_ERROR", 13);
        w10pk_reg_const(vm, "PAK_STATUS_INVALID_PAKHANDLE", 14);
        w10pk_reg_const(vm, "PAK_STATUS_BUSY", 15);
    }
}
