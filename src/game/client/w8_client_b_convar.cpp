#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client ConVar lookup/get/set/reset helpers
// ---------------------------------------------------------------------------

struct ConVarData
{
    void** vtable;            // +0x00
    u8 pad_08[0x08];          // +0x08
    const char* m_pszDefault; // +0x10
    const char* m_pszString;  // +0x18
    u8 pad_20[0x08];          // +0x20
    float m_fValue;           // +0x28
    int m_nValue;             // +0x2c
};

struct ConVarObj
{
    u8 pad_00[0x40];
    ConVarData m_Inner; // +0x40
};

class ICVarClient
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual ConVarObj* FindVar(const char* pName) = 0; // +0x80
};

class IConVarClient
{
public:
    virtual void vf00() = 0;
    virtual void SetValue(const char* value) = 0; // +0x08 (reversed overload order in MSVC vtable)
    virtual void SetValue(float value) = 0;       // +0x10
    virtual void SetValue(int value) = 0;         // +0x18
    virtual void vf20() = 0;
    virtual void vf28() = 0;
    virtual bool IsFlagSet(int flag) = 0;         // +0x30
};

class IEngineClientCVar
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0;
    virtual void ExecuteClientCmd(const char* pszCmd) = 0; // +0xb8
};

extern ICVarClient* g_pCVarClient;
extern IEngineClientCVar* g_pEngineClientCVar;
extern ConVarObj g_NullConVarClient;
extern bool g_bCVarClientWarned;
extern "C" void Client_Warning(const char* fmt, ...);

static __forceinline ConVarData* LookupConVarData(const char* pName)
{
    ConVarObj* pObj = g_pCVarClient ? g_pCVarClient->FindVar(pName) : &g_NullConVarClient;
    return pObj ? &pObj->m_Inner : nullptr;
}

static __forceinline void WarnInvalidConVar(const char* pName)
{
    if (g_pCVarClient || g_bCVarClientWarned)
        *(volatile bool*)&g_bCVarClientWarned = false;
    Client_Warning("ConVar %s is not valid", pName);
}

static inline void MaybeSavePlayerConfig(ConVarData* pData)
{
    if (((IConVarClient*)pData)->IsFlagSet(0x1000000))
        g_pEngineClientCVar->ExecuteClientCmd("savePlayerConfig");
}

struct ConVarRefClient
{
    ConVarObj* m_pConVar;
    ConVarData* m_pConVarState;

    __forceinline void Init(const char* pName)
    {
        m_pConVar = g_pCVarClient ? g_pCVarClient->FindVar(pName) : &g_NullConVarClient;
        m_pConVarState = m_pConVar ? &m_pConVar->m_Inner : nullptr;
    }

    __forceinline bool IsValid() const
    {
        return m_pConVarState && m_pConVarState != &g_NullConVarClient.m_Inner;
    }
};





// @decomp va=0x1408d48b0 symbol=Client_SetConVarString status=cleaned name=Client_SetConVarString subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetConVarString(const char* pName, const char* pValue)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue(pValue);
    MaybeSavePlayerConfig(pData);
}

// @decomp va=0x1408d4990 symbol=Client_SetConVarInt status=cleaned name=Client_SetConVarInt subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetConVarInt(const char* pName, int value)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue(value);
    MaybeSavePlayerConfig(pData);
}

// @decomp va=0x1408d4a60 symbol=Client_SetConVarFloat status=cleaned name=Client_SetConVarFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetConVarFloat(const char* pName, float value)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue(value);
    MaybeSavePlayerConfig(pData);
}

// @decomp va=0x1408d4b40 symbol=Client_SetConVarBool status=cleaned name=Client_SetConVarBool subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetConVarBool(const char* pName, bool value)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue((int)value);
    MaybeSavePlayerConfig(pData);
}

// @decomp va=0x1408d4c20 symbol=Client_ResetConVar status=cleaned name=Client_ResetConVar subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ResetConVar(const char* pName)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue(pData->m_pszDefault);
    MaybeSavePlayerConfig(pData);
}
