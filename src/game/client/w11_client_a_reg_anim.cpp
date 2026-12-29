#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Script_RegisterClientAnimatingClassFuncs
// ---------------------------------------------------------------------------

namespace ClientAnimatingScriptBindings
{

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
    u8          m_ParamVec[0x20];  // +0x40
    void*       m_pAdapter;        // +0x60
};

struct ScriptFuncVec
{
    ScriptFuncBinding* m_pMemory;  // +0x00
    u8                 m_pad[0x18];
    s32 AddToTail();
};

struct ScriptClassDesc
{
    const char*      m_pszScriptName;   // +0x00
    const char*      m_pszClassName;    // +0x08
    const char*      m_pszDescription;  // +0x10
    ScriptClassDesc* m_pBaseClass;      // +0x18
    ScriptFuncVec    m_Functions;       // +0x20
    ScriptFuncVec    m_ManualFunctions; // +0x40
    u8               m_pad60[0x10];     // +0x60
    void*            m_pNext;           // +0x70
};

struct MemFnPtr
{
    void* m_pFn;
    s64   m_nAdj;
    s32   m_nVtblOffset;
    s32   m_nPad;
};

} // namespace ClientAnimatingScriptBindings

using namespace ClientAnimatingScriptBindings;

extern "C"
{
    extern bool g_bClientAnimatingBindingsInit;
    extern ScriptClassDesc g_ClientAnimatingClassDesc;
    extern ScriptClassDesc g_BaseEntityClassDesc;
    s32 ScriptFuncVec_AddToTail(ScriptFuncVec* vec);
    void ClientAnim_deduce_140317360(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_1406981b0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698290(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698c40(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698ce0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698d50(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698dc0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698e30(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698ea0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698f10(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140698fb0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140699050(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_1406990f0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140699190(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_1406993d0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140699440(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140699500(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_1406995a0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_140699640(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_1406996e0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_deduce_1406997e0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ClientAnim_mem_1401b3280();
    void ClientAnim_mem_1405eccb0();
    void ClientAnim_mem_1405f84a0();
    void ClientAnim_mem_1405f9de0();
    void ClientAnim_mem_1405f9e40();
    void ClientAnim_mem_1405f9ed0();
    void ClientAnim_mem_1405f9f00();
    void ClientAnim_mem_1405f9f20();
    void ClientAnim_mem_1405fa180();
    void ClientAnim_mem_1405fa1c0();
    void ClientAnim_mem_1405fad00();
    void ClientAnim_mem_1405fc610();
    void ClientAnim_mem_1407c17a0();
    void ClientAnim_mem_1407c22e0();
    void ClientAnim_mem_1407c31b0();
    void ClientAnim_mem_1407c3300();
    void ClientAnim_mem_1407c3380();
    void ClientAnim_mem_1407c33b0();
    void ClientAnim_mem_1407c3500();
    void ClientAnim_mem_1407c38a0();
    void ClientAnim_mem_1407c3aa0();
    void ClientAnim_mem_1407c3c50();
    void ClientAnim_mem_1407c4a70();
    void ClientAnim_mem_1407c4b20();
    void ClientAnim_mem_1407c4c80();
    void ClientAnim_mem_1407c4c90();
    void ClientAnim_mem_1407c4ca0();
    void ClientAnim_mem_1407c4d10();
    void ClientAnim_mem_1407c7640();
    void ClientAnim_mem_1407c76b0();
    void ClientAnim_mem_1407c8570();
    void ClientAnim_mem_1407c8690();
    void ClientAnim_mem_1407c9180();
    void ClientAnim_mem_1407c9190();
    void ClientAnim_mem_1407caa50();
    void ClientAnim_mem_1407caae0();
    void ClientAnim_mem_1407cac30();
    void ClientAnim_mem_1407cad00();
    void ClientAnim_mem_1407cadf0();
    void ClientAnim_mem_1407caf10();
    void ClientAnim_mem_1407cafb0();
    void ClientAnim_mem_1407cb070();
    void ClientAnim_mem_1407cb140();
    void ClientAnim_mem_1407cdfa0();
    void ClientAnim_mem_1407ce1b0();
    void ClientAnim_mem_1407ce310();
    void ClientAnim_mem_1407ce3f0();
    void ClientAnim_mem_1407ce500();
    void ClientAnim_140699290();
    void ClientAnim_1406992e0();
    void ClientAnim_140699330();
    void ClientAnim_140699380();
    void ClientAnim_1406994b0();
    void ClientAnim_1406a8c20_win();
    void ClientAnim_1406a8c20_prop();
    void ClientAnim_1406aedc0();
    void ClientAnim_1406aee40();
    void ClientAnim_1406aef00();
    void ClientAnim_1406aef70();
    void ClientAnim_1406af020();
    void ClientAnim_1406af070();
    void ClientAnim_1406af120();
    void ClientAnim_1406af190();
    void ClientAnim_1406af240();
    void ClientAnim_1406af2b0();
    void ClientAnim_1406af320();
    void ClientAnim_1406af3d0();
    void ClientAnim_1406af430();
    void ClientAnim_1406af4a0();
    void ClientAnim_1406af530();
    void ClientAnim_1406af5f0();
    void ClientAnim_1406af6b0();
    void ClientAnim_1406af770();
    void ClientAnim_1406af830();
    void ClientAnim_1406af880();
    void ClientAnim_1406af8d0();
    void ClientAnim_1406af920();
    void ClientAnim_1406af980();
    void ClientAnim_1406afa30();
    void ClientAnim_1406afaa0();
    void ClientAnim_1406afb10();
    void ClientAnim_1406afb60();
    void ClientAnim_1406afbd0();
    void ClientAnim_1406afc40();
    void ClientAnim_1406afca0();
    void ClientAnim_1406afd30();
    void ClientAnim_1406afd90();
    void ClientAnim_1406afdf0();
    void ClientAnim_1406afe40();
    void ClientAnim_1406afed0();
    void ClientAnim_1406aff30();
    void ClientAnim_1406aff90();
    void ClientAnim_1406afff0();
    void ClientAnim_1406b00b0();
    void ClientAnim_1406b0170();
    void ClientAnim_1406b0220();
    void ClientAnim_1406b02c0();
    void ClientAnim_1406b0380();
    void ClientAnim_1406b0450();
    void ClientAnim_1406b0510();
    void ClientAnim_1406b0590();
    void ClientAnim_1406b0610();
    void ClientAnim_1406b0670();
    void ClientAnim_1406b0720();
    void ClientAnim_1406b0790();
    void ClientAnim_1406b0840();
    void ClientAnim_1406b08b0();
    void ClientAnim_1406b0910();
    void ClientAnim_1406b09d0();
    void ClientAnim_1406b0a70();
    void ClientAnim_1406b0b20();
    void ClientAnim_1406b0bd0();
    void ClientAnim_1406b0c40();
    void ClientAnim_1406b0d00();
    void ClientAnim_1406b0d60();
    void ClientAnim_1406b0e50();
    void ClientAnim_1406b0ed0();
    void ClientAnim_1406b0f50();
    void ClientAnim_1406b0fd0();
    void ClientAnim_1406b1050();
    void ClientAnim_1406b10d0();
    void ClientAnim_1406b1130();
}

static __forceinline ScriptFuncBinding& ClientAnim_alloc(ScriptFuncVec& vec)
{
    return vec.m_pMemory[ScriptFuncVec_AddToTail(&vec)];
}

// @decomp va=0x1405e8490 symbol=Script_RegisterClientAnimatingClassFuncs status=cleaned name=Script_RegisterClientAnimatingClassFuncs subsys=client_entities
extern "C" void Script_RegisterClientAnimatingClassFuncs()
{
    if (g_bClientAnimatingBindingsInit)
        return;

    g_bClientAnimatingBindingsInit = true;
    g_ClientAnimatingClassDesc.m_pszDescription = "Animating models client-side";
    g_ClientAnimatingClassDesc.m_pszScriptName = "C_BaseAnimating";
    g_ClientAnimatingClassDesc.m_pszClassName = "C_BaseAnimating";
    g_ClientAnimatingClassDesc.m_pBaseClass = &g_BaseEntityClassDesc;
    g_ClientAnimatingClassDesc.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Set the specified pose parameter to the specified value";
        b.m_pszScriptName = "SetPoseParameter";
        b.m_pszFunction = "ScriptSetPoseParameter";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405eccb0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698c40(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b1130;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Ask whether the main sequence is done playing";
        b.m_pszScriptName = "IsSequenceFinished";
        b.m_pszFunction = "IsSequenceFinished";
        b.m_pAdapter = (void*)&ClientAnim_1406b10d0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get the attachment id's origin vector";
        b.m_pszScriptName = "GetAttachmentOrigin";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszFunction = "ScriptGetAttachmentOrigin";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c4a70;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ce0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b1050;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get the attachment id's angles as a p,y,r vector";
        b.m_pszScriptName = "GetAttachmentAngles";
        b.m_pszFunction = "ScriptGetAttachmentAngles";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c4b20;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ce0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0fd0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get the attachment id's forward vector";
        b.m_pszScriptName = "GetAttachmentForward";
        b.m_pszFunction = "ScriptGetAttachmentForward";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c4c80;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ce0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0f50;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get the attachment id's right vector";
        b.m_pszScriptName = "GetAttachmentRight";
        b.m_pszFunction = "ScriptGetAttachmentRight";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c4c90;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ce0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0ed0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get the attachment id's up vector";
        b.m_pszScriptName = "GetAttachmentUp";
        b.m_pszFunction = "ScriptGetAttachmentUp";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c4ca0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ce0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0e50;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get the attachment id's origin vector on a viewmodel entity without the FOV adjustment";
        b.m_pszScriptName = "GetAttachmentOrigin_ViewModelNoFOVAdjust";
        b.m_pszFunction = "ScriptGetAttachmentOrigin_ViewModelNoFOVAdjust";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405f84a0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ce0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0d60;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Returns whether this entity is a viewmodel";
        b.m_pszScriptName = "IsViewModel";
        b.m_pszFunction = "IsViewModel";
        b.m_pAdapter = (void*)&ClientAnim_1406b0d00;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Returns the hit group of the given hitbox with the current model";
        b.m_pszScriptName = "GetHitGroupOfHitBox";
        b.m_pszFunction = "GetHitGroupOfHitBox";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405fa1c0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698d50(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0c40;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Sets the skin";
        b.m_pszScriptName = "SetSkin";
        b.m_pszFunction = "SetSkin";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405f9de0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0bd0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get skin";
        b.m_pszScriptName = "GetSkin";
        b.m_pszFunction = "GetSkin";
        b.m_pAdapter = (void*)&ClientAnim_1406b0b20;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Gets the number of skins this model has (including the default skin at index 0).";
        b.m_pszScriptName = "GetSkinCount";
        b.m_pszFunction = "GetSkinCount";
        b.m_pAdapter = (void*)&ClientAnim_1406b0a70;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Gets the name associated with the given skin index for this model.";
        b.m_pszScriptName = "GetSkinNameByIndex";
        b.m_pszFunction = "GetSkinNameByIndex";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407ce310;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698dc0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b09d0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Gets the model skin index associated with the given name; returns -1 if none.";
        b.m_pszScriptName = "GetSkinIndexByName";
        b.m_pszFunction = "GetSkinIndexByName";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407ce3f0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406981b0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0910;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Sets the model skin mod by name";
        b.m_pszScriptName = "SetSkinModByName";
        b.m_pszFunction = "SetSkinModByName";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405f9e40;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698e30(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b08b0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Sets the camoIndex. -1 is the default skin.";
        b.m_pszArgTypes = "int camoIndex";
        b.m_pszScriptName = "SetCamo";
        b.m_pszFunction = "SetCamo";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405f9ed0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0840;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Gets the camoIndex.";
        b.m_pszScriptName = "GetCamo";
        b.m_pszFunction = "GetCamo";
        b.m_pAdapter = (void*)&ClientAnim_1406b0790;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Sets the decalIndex.";
        b.m_pszArgTypes = "int decalIndex";
        b.m_pszScriptName = "SetDecal";
        b.m_pszFunction = "Script_SetDecal";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1401b3280;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0720;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Gets the decalIndex.";
        b.m_pszScriptName = "GetDecal";
        b.m_pszFunction = "GetDecal";
        b.m_pAdapter = (void*)&ClientAnim_1406b0670;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Set whether this model should do face animations or not";
        b.m_pszScriptName = "SetDoFaceAnimations";
        b.m_pszFunction = "ScriptSetDoFaceAnimations";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c17a0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ea0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0610;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupIndex, modelIndex ), Sets a bodygroup's model by index";
        b.m_pszScriptName = "SetBodygroupModelByIndex";
        b.m_pszFunction = "ScriptSetBodygroupModelByIndex";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407cad00;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698f10(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0590;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupIndex, modelName ), Sets a bodygroup's model by name";
        b.m_pszScriptName = "SetBodygroupModel";
        b.m_pszFunction = "ScriptSetBodygroupModelByName";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407cadf0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698fb0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0510;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupName ), finds the index of the bodygroup with the given name. Returns -1 if it doesn't exist";
        b.m_pszScriptName = "FindBodygroup";
        b.m_pszFunction = "ScriptFindBodygroup";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407cac30;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406981b0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0450;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupIndex, modelName ), finds the bodygroup's model index with the given name. Returns -1 if it doesn't exist";
        b.m_pszScriptName = "FindBodygroupModelIndex";
        b.m_pszFunction = "ScriptFindBodygroupModelIndex";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407caf10;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140699050(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0380;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupIndex ), gets the currently active model index of a bodygroup.";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszScriptName = "GetBodygroupModelIndex";
        b.m_pszFunction = "ScriptGetBodygroupModelIndex";
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407cafb0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698d50(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b02c0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupIndex ), gets the currently active model name of a bodygroup.";
        b.m_pszScriptName = "GetBodygroupModel";
        b.m_pszFunction = "ScriptGetBodygroupModel";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407cb070;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698dc0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0220;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupIndex, modelIndex ), gets the name of the bodygroup's model at the given index.";
        b.m_pszScriptName = "GetBodygroupModelNameForIndex";
        b.m_pszFunction = "ScriptGetBodygroupModelNameForIndex";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407cb140;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406990f0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b0170;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupIndex ), gets the number of models in a bodygroup.";
        b.m_pszScriptName = "GetBodygroupModelCount";
        b.m_pszFunction = "ScriptGetBodygroupModelCount";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407caa50;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698d50(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406b00b0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Given ( groupIndex ), gets the index of the \"blank\" model, or -1 if none.";
        b.m_pszScriptName = "GetBodygroupBlankModelIndex";
        b.m_pszFunction = "ScriptGetBodygroupBlankModelIndex";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407caae0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698d50(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afff0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Set the ground FX table by name";
        b.m_pszScriptName = "SetGroundEffectTable";
        b.m_pszFunction = "SetGroundEffectTable";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405fa180;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698e30(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406aff90;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Play an anim without trying to set origin/angles (unless parented)";
        b.m_pszScriptName = "Anim_Play";
        b.m_pszFunction = "Anim_Play";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c33b0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698e30(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406aff30;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Play an anim without trying to set origin/angles (even if parented";
        b.m_pszScriptName = "Anim_PlayOnly";
        b.m_pszFunction = "Anim_PlayOnly";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c3500;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698e30(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afed0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Gets the name of the current sequence";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "GetCurrentSequenceName";
        b.m_pszFunction = "Script_GetCurrentSequenceName";
        b.m_pAdapter = (void*)&ClientAnim_1406afe40;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Stops the current animation started by Anim_Play*()";
        b.m_pszScriptName = "Anim_Stop";
        b.m_pszFunction = "Anim_Stop";
        b.m_pAdapter = (void*)&ClientAnim_1406afdf0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Pause the current animation started by Anim_Play*(). Used by the animation previewer.";
        b.m_pszScriptName = "Anim_SetPaused";
        b.m_pszFunction = "Anim_SetPaused";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c3300;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ea0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afd90;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Just sets the current sequence, without the entity entering a scripted anim mode.";
        b.m_pszScriptName = "Anim_NonScriptedPlay";
        b.m_pszFunction = "Anim_NonScriptedPlay";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c3380;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698e30(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afd30;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Plays an animation with a specific ref point.";
        b.m_pszScriptName = "Anim_PlayWithRefPoint";
        b.m_pszFunction = "Anim_PlayWithRefPoint";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c22e0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140699190(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afca0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_ManualFunctions);
        b.m_pszArgTypes = "string animName, vector origin, vector angles";
        b.m_pszScriptName = "Anim_GetStartForRefPoint";
        b.m_pszFunction = "Anim_GetStartForRefPoint_Script";
        b.m_pAdapter = (void*)&ClientAnim_140699290;
        b.m_pszDescription = "Gets the starting position for an animation played with a specific ref point.";
        b.m_pszReturnType = "AnimRefPoint";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_ManualFunctions);
        b.m_pszArgTypes = "string animName, entity ent, string attachment";
        b.m_pszScriptName = "Anim_GetStartForRefEntity";
        b.m_pszFunction = "Anim_GetStartForRefEntity_Script";
        b.m_pAdapter = (void*)&ClientAnim_1406992e0;
        b.m_pszDescription = "Gets the starting position for an animation played with a parent entity and attachment as a ref point.";
        b.m_pszReturnType = "AnimRefPoint";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_ManualFunctions);
        b.m_pszDescription = "Gets the starting position for an animation played with a specific ref point.";
        b.m_nParamCount = 0;
        b.m_pParamTypes = ".svv";
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "animName, referencePosition, referenceAngles";
        b.m_pszScriptName = "Anim_GetStartForRefPoint_Old";
        b.m_pszFunction = "Anim_GetStartForRefPoint_ScriptOld";
        b.m_pAdapter = (void*)&ClientAnim_140699330;
        b.m_pszReturnType = "table";
        b.m_nFlags = 0;
        b.m_nReturnType = 39;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_ManualFunctions);
        b.m_pParamTypes = ".ses";
        b.m_pszArgTypes = "animName, referenceEntity, referenceAttachment";
        b.m_pszScriptName = "Anim_GetStartForRefEntity_Old";
        b.m_pszFunction = "Anim_GetStartForRefEntity_ScriptOld";
        b.m_pAdapter = (void*)&ClientAnim_140699380;
        b.m_pszDescription = "Gets the starting position for an animation played with a parent entity and attachment as a ref point.";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "table";
        b.m_nFlags = 0;
        b.m_nReturnType = 39;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Returns true if currently playing an animation from Anim_Play*()";
        b.m_pszScriptName = "Anim_IsActive";
        b.m_pszFunction = "Anim_IsActive";
        b.m_pAdapter = (void*)&ClientAnim_1406afc40;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Returns bool whether the entity's model has the specified sequence.";
        b.m_pszScriptName = "Anim_HasSequence";
        b.m_pszFunction = "Anim_HasSequence";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c7640;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140317360(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afbd0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Returns bool whether the entity's model has the specified activity.";
        b.m_pszScriptName = "Anim_HasActivity";
        b.m_pszFunction = "Anim_HasActivity";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c76b0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140317360(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afb60;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "By default the REF attachment is checked only the first frame to get the initial offset. Then root motion is added onto that offset. Call this function to position the entity using REF every frame instead of using root motion.";
        b.m_pszScriptName = "Anim_EnableUseAnimatedRefAttachmentInsteadOfRootMotion";
        b.m_pszFunction = "Anim_EnableUseAnimatedRefAttachmentInsteadOfRootMotion";
        b.m_pAdapter = (void*)&ClientAnim_1406afb10;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Sets the initial time (in seconds) that the given animation will begin playing at";
        b.m_pszScriptName = "Anim_SetInitialTime";
        b.m_pszFunction = "Anim_SetInitialTime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c3aa0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afaa0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Immediately setup up the animation like as if it had actually already started at the given start time";
        b.m_pszScriptName = "Anim_SetStartTime";
        b.m_pszFunction = "Anim_SetStartTime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c3c50;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406afa30;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszScriptName = "Anim_GetStartTime";
        b.m_pszFunction = "Anim_GetStartTime";
        b.m_pAdapter = (void*)&ClientAnim_1406af980;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Ignore parent rotation when playing relative to a parent attachment. Turns off automatically on Anim_Stop";
        b.m_pszScriptName = "Anim_IgnoreParentRotation";
        b.m_pszFunction = "Anim_IgnoreParentRotation";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c31b0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ea0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af920;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Leave prediction on for the player while the animation is playing.";
        b.m_pszScriptName = "Anim_EnablePrediction";
        b.m_pszFunction = "Anim_EnablePrediction";
        b.m_pAdapter = (void*)&ClientAnim_1406af8d0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Enable sequence transitioner for this client-only entity";
        b.m_pszScriptName = "Anim_EnableSequenceTransitioner";
        b.m_pszFunction = "AddToClientSideSequenceTransitionerList";
        b.m_pAdapter = (void*)&ClientAnim_1406af880;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Disable sequence transitioner for this client-only entity";
        b.m_pszScriptName = "Anim_DisableSequenceTransitioner";
        b.m_pszFunction = "RemoveFromClientSideSequenceTransitionerList";
        b.m_pAdapter = (void*)&ClientAnim_1406af830;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get animation sequence duration in seconds";
        b.m_pszScriptName = "GetSequenceDuration";
        b.m_pszFunction = "ScriptGetSequenceDuration";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c38a0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140699440(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af770;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get integer index for sequence string";
        b.m_pszScriptName = "LookupSequence";
        b.m_pszFunction = "ScriptLookupSequence";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c4d10;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406981b0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af6b0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_ManualFunctions);
        b.m_pszDescription = "Returns the position and angle of an attachment at the given time in the given animation";
        b.m_pszReturnType = "Attachment";
        b.m_pszArgTypes = "string animName, string attachName, float time";
        b.m_pszScriptName = "Anim_GetAttachmentAtTime";
        b.m_pszFunction = "Script_GetAttachmentAtTime";
        b.m_pAdapter = (void*)&ClientAnim_1406994b0;
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Returns the cycle for the given event in the given animation sequence. Returns -1 on any errors.";
        b.m_pszScriptName = "GetAnimEventCycleFrac";
        b.m_pszFunction = "ScriptGetAnimEventCycleFrac";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c8570;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140699500(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af5f0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Returns the cycle for the given AE_SV/CL_VSCRIPT_CALLBACK event, with the given option name, in the given animation sequence. Returns -1 on any errors.";
        b.m_pszScriptName = "GetScriptedAnimEventCycleFrac";
        b.m_pszFunction = "ScriptGetScriptedAnimEventCycleFrac";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c8690;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140699500(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af530;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Sets the sky scale for this entity.  Pass in target skyscale and time to lerp to that value.";
        b.m_pszScriptName = "LerpSkyScale";
        b.m_pszFunction = "LerpSkyScale";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405fc610;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406995a0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af4a0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Request this entity to do body group change callback for a specific body group, or -1 for any body group";
        b.m_pszScriptName = "DoBodyGroupChangeScriptCallback";
        b.m_pszFunction = "DoBodyGroupChangeScriptCallback";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405f9f20;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140699640(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af430;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Request this entity to do model change callback";
        b.m_pszScriptName = "DoModelChangeScriptCallback";
        b.m_pszFunction = "DoModelChangeScriptCallback";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405f9f00;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_140698ea0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af3d0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get how far through the animation is.";
        b.m_pszScriptName = "GetCycle";
        b.m_pszFunction = "GetCycle";
        b.m_pAdapter = (void*)&ClientAnim_1406af320;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Set how far through the animation is.";
        b.m_pszScriptName = "SetCycle";
        b.m_pszFunction = "ScriptSetCycle";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407ce500;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af2b0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Set the playback rate";
        b.m_pszScriptName = "Anim_SetPlaybackRate";
        b.m_pszFunction = "Anim_SetPlaybackRate";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c9180;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af240;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Get the playback rate";
        b.m_pszScriptName = "Anim_GetPlaybackRate";
        b.m_pszFunction = "Anim_GetPlaybackRate";
        b.m_pAdapter = (void*)&ClientAnim_1406af190;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Change the playback rate of an already-playing animation";
        b.m_pszScriptName = "Anim_ChangePlaybackRate";
        b.m_pszFunction = "Anim_ChangePlaybackRate";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407c9190;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406af120;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszScriptName = "GetSequence";
        b.m_pszFunction = "GetSequence";
        b.m_pAdapter = (void*)&ClientAnim_1406af070;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszScriptName = "MakeSafeForUIScriptHack";
        b.m_pszFunction = "MakeSafeForUIScriptHack";
        b.m_pAdapter = (void*)&ClientAnim_1406af020;
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Gets the scale for the model for the animating entity.";
        b.m_pszScriptName = "GetModelScale";
        b.m_pszFunction = "GetModelScale";
        b.m_pAdapter = (void*)&ClientAnim_1406aef70;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Sets the scale for the model for the animating entity.";
        b.m_pszArgTypes = "float scale";
        b.m_pszScriptName = "SetModelScale";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszFunction = "SetModelScale";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1405fad00;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406aef00;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszArgTypes = "entity parentEntity, float startCycle, float endCycle, string windowName";
        b.m_pszScriptName = "AnimSyncScriptProp_Begin";
        b.m_pszFunction = "Script_AnimSyncScriptProp_Begin";
        b.m_pszDescription = "Force sync the animation of the created anim prop entity with the parent entity.";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407cdfa0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406996e0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406aee40;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszArgTypes = "entity parentEntity";
        b.m_pszScriptName = "AnimSyncScriptProp_End";
        b.m_pszFunction = "Script_AnimSyncScriptProp_End";
        b.m_pszDescription = "Force sync the animation of the created anim prop entity with the parent entity.";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&ClientAnim_mem_1407ce1b0;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ClientAnim_deduce_1406997e0(&b, 0, mfn);
        b.m_pAdapter = (void*)&ClientAnim_1406aedc0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Print information about the existing windows on this animating entity.";
        b.m_pszScriptName = "AnimWindowDebugData";
        b.m_pszFunction = "AnimWindowDebugData";
        b.m_pAdapter = (void*)&ClientAnim_1406a8c20_win;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ClientAnim_alloc(g_ClientAnimatingClassDesc.m_Functions);
        b.m_pszDescription = "Print information about the existing anim props in this animating entity.";
        b.m_pszScriptName = "AnimPropDebugData";
        b.m_pszFunction = "AnimPropDebugData";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ClientAnim_1406a8c20_prop;
    }
}
