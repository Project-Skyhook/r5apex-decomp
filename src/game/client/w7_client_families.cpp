#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity containers, game systems, panels, and script bindings
// ---------------------------------------------------------------------------

struct UtlElem72
{
    int m_nFlags;
    int m_nNext;
    u8 pad[0x48 - 8];
};

struct UtlElem32
{
    int m_a, m_b, m_c, m_d;
    u8 pad[0x20 - 16];
};

template <typename T>
struct UtlListStub
{
    void* m_pPad;
    T* m_pMemory; // +0x08
};

struct C_TeamEnt
{
    u8 pad_000[0xa00];
    int m_nStat[4]; // +0xa00..+0xa0c
    u8 pad_a10[4];
    int m_nTeamIdx; // +0xa14
};

class ISQStateClient
{
public:
    virtual void vf00() = 0;
};

struct SQObject16
{
    u32 _type;
    u32 _pad;
    union
    {
        int _integer;
        float _float;
    } _unVal;
    u32 _pad2;
};

struct SQVMStub
{
    u8 pad_00[0x54];
    int _stackbase;          // +0x54
    SQObject16* _stack;      // +0x58
    void* _sharedstate;      // +0x60
    u8 pad_68[0x10];
    int _top;                // +0x78
};

struct SQSharedStateStub
{
    u8 pad_0000[0x4428];
    void* _lasterror;        // +0x4428
    u8 pad_4430[8];
    int _hasError;           // +0x4438
};

class IClientFeatureFlags
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual bool QueryFlagB0(int idx) = 0; // +0xb0
    virtual bool QueryFlagB8(int idx) = 0; // +0xb8
    virtual bool QueryFlagC0(int idx) = 0; // +0xc0
    virtual bool QueryFlagC8(int idx) = 0; // +0xc8
    virtual bool QueryFlagD0(int idx) = 0; // +0xd0
};

struct CGameSystemPerFrameStub
{
    void* vtbl;
};

struct CRuiButtonStub
{
    void* vtbl;
    u8 pad_008[0x6c8];
    int m_nRuiHandle;       // +0x6d0
    int m_nRuiState;        // +0x6d4
    u64 m_pRuiData;         // +0x6d8
    u8 pad_6e0[0x70];
    u8 m_bRuiDirty;         // +0x750
};

extern "C" {
extern void* g_pIGameSystemVtblA;
extern void* g_pIGameSystemVtblB;
extern void GameSystem_Unregister(CGameSystemPerFrameStub* self);
extern void operator_delete_Sized_Client(void* pMem, u64 size);

extern void* g_pRuiButtonVtbl;
extern void* g_pRuiPanelVtbl;
extern void Rui_Destroy(int handle);
extern void RuiButton_BaseDtor(void* self);
extern void RuiPanel_BaseDtor(void* self);

extern int g_nNumTeams;
extern C_TeamEnt** g_ppTeams;
extern u8 g_bTeamOverrideEnabled[4];
extern int g_nTeamOverrideValues[4][6]; // stride 0x18 (24 bytes)

extern IClientFeatureFlags* g_pClientFeatureFlags;
extern void DevWarning_Client(const char* fmt, int arg1, int arg2);
extern void DevWarning_Client1(const char* fmt, int arg1);
extern void sq_pushbool_Client(SQVMStub* vm, u32 b);
extern void sq_throwerror_Client(void* pErr, SQVMStub* vm);
}

static inline void* GameSys_DeletingDtorImpl(CGameSystemPerFrameStub* self, int flags, u64 size)
{
    self->vtbl = &g_pIGameSystemVtblA;
    GameSystem_Unregister(self);
    self->vtbl = &g_pIGameSystemVtblB;
    GameSystem_Unregister(self);
    if (flags & 1)
    {
        operator_delete_Sized_Client(self, size);
    }
    return self;
}

// @decomp va=0x1405c6b60 symbol=IGameSystemPerFrame_Client_DeletingDtor status=cleaned name=IGameSystemPerFrame_Client::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* IGameSystemPerFrame_Client_DeletingDtor(CGameSystemPerFrameStub* self, int flags)
{
    return GameSys_DeletingDtorImpl(self, flags, 8);
}

// @decomp va=0x1406be830 symbol=CRopeInitializer_DeletingDtor status=cleaned name=CRopeInitializer::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CRopeInitializer_DeletingDtor(CGameSystemPerFrameStub* self, int flags)
{
    return GameSys_DeletingDtorImpl(self, flags, 0x18);
}

// @decomp va=0x140782320 symbol=CVScriptGameSystem_DeletingDtor status=cleaned name=CVScriptGameSystem::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CVScriptGameSystem_DeletingDtor(CGameSystemPerFrameStub* self, int flags)
{
    return GameSys_DeletingDtorImpl(self, flags, 0x20);
}

// @decomp va=0x1408395e0 symbol=C_GameTimescale_DeletingDtor status=cleaned name=C_GameTimescale::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameTimescale_DeletingDtor(CGameSystemPerFrameStub* self, int flags)
{
    return GameSys_DeletingDtorImpl(self, flags, 0x38);
}

// @decomp va=0x14092ec30 symbol=GridButton_DeletingDtor status=cleaned name=GridButton::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* GridButton_DeletingDtor(CRuiButtonStub* self, int flags)
{
    self->vtbl = &g_pRuiButtonVtbl;
    if (self->m_nRuiHandle != -1)
    {
        Rui_Destroy(self->m_nRuiHandle);
        self->m_nRuiHandle = -1;
    }
    self->m_nRuiState = 0;
    self->m_pRuiData = 0;
    self->m_bRuiDirty = 0;
    RuiButton_BaseDtor(self);
    if (flags & 1)
    {
        operator_delete_Sized_Client(self, 0x780);
    }
    return self;
}

struct CRuiPanelStub
{
    void* vtbl;
    u8 pad_008[0x278];
    int m_nRuiHandle;       // +0x280
    int m_nRuiState;        // +0x284
    u64 m_pRuiData;         // +0x288
    u8 pad_290[0x70];
    u8 m_bRuiDirty;         // +0x300
};

// @decomp va=0x140938a80 symbol=RuiPanel_DeletingDtor status=cleaned name=RuiPanel::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* RuiPanel_DeletingDtor(CRuiPanelStub* self, int flags)
{
    self->vtbl = &g_pRuiPanelVtbl;
    if (self->m_nRuiHandle != -1)
    {
        Rui_Destroy(self->m_nRuiHandle);
        self->m_nRuiHandle = -1;
    }
    self->m_nRuiState = 0;
    self->m_pRuiData = 0;
    self->m_bRuiDirty = 0;
    RuiPanel_BaseDtor(self);
    if (flags & 1)
    {
        operator_delete_Sized_Client(self, 0x310);
    }
    return self;
}

// @decomp va=0x140938d00 symbol=RuiButton_DeletingDtor status=cleaned name=RuiButton::DeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* RuiButton_DeletingDtor(CRuiButtonStub* self, int flags)
{
    self->vtbl = &g_pRuiButtonVtbl;
    if (self->m_nRuiHandle != -1)
    {
        Rui_Destroy(self->m_nRuiHandle);
        self->m_nRuiHandle = -1;
    }
    self->m_nRuiState = 0;
    self->m_pRuiData = 0;
    self->m_bRuiDirty = 0;
    RuiButton_BaseDtor(self);
    if (flags & 1)
    {
        operator_delete_Sized_Client(self, 0x770);
    }
    return self;
}

template <int kStatIdx>
static inline int GetTeamStatByIndex(int teamIndex)
{
    int nTeams = g_nNumTeams;
    if (teamIndex < 0 || teamIndex >= nTeams)
    {
        DevWarning_Client1("Invalid team index: %d", teamIndex);
        return 0;
    }
    C_TeamEnt* pTeam = nullptr;
    for (int i = 0; i < nTeams; ++i)
    {
        if (g_ppTeams[i]->m_nTeamIdx == teamIndex)
        {
            pTeam = g_ppTeams[i];
            break;
        }
    }
    s64 idx = pTeam->m_nTeamIdx;
    if (static_cast<u32>(idx) <= 3 && g_bTeamOverrideEnabled[idx])
    {
        return g_nTeamOverrideValues[idx][kStatIdx];
    }
    return pTeam->m_nStat[kStatIdx];
}

template <int kSlot>
static inline int SqQueryFlagByIdx(SQVMStub* vm)
{
    SQObject16* pObj = &vm->_stack[1];
    int idx = (pObj->_type == 0x5000002) ? pObj->_unVal._integer : static_cast<int>(pObj->_unVal._float);
    bool bVal;
    if (static_cast<u32>(idx) > 9)
    {
        DevWarning_Client("Bink channel %i invalid. ID must be in the range 0 - %u\n", idx, 9);
        bVal = false;
    }
    else
    {
        switch (kSlot)
        {
        case 0: bVal = g_pClientFeatureFlags->QueryFlagC8(idx); break;
        case 1: bVal = g_pClientFeatureFlags->QueryFlagC0(idx); break;
        case 2: bVal = g_pClientFeatureFlags->QueryFlagD0(idx); break;
        case 3: bVal = g_pClientFeatureFlags->QueryFlagB8(idx); break;
        default: bVal = g_pClientFeatureFlags->QueryFlagB0(idx); break;
        }
    }
    sq_pushbool_Client(vm, bVal);
    SQSharedStateStub* ss = reinterpret_cast<SQSharedStateStub*>(vm->_sharedstate);
    if (ss->_hasError == 0)
    {
        return 1;
    }
    sq_throwerror_Client(ss->_lasterror, vm);
    return -1;
}

// @decomp va=0x1407ae710 symbol=SqQueryFlagC8 status=cleaned name=SqQueryFlagC8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagC8(SQVMStub* vm) { return SqQueryFlagByIdx<0>(vm); }

// @decomp va=0x1407ae7a0 symbol=SqQueryFlagC0 status=cleaned name=SqQueryFlagC0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagC0(SQVMStub* vm) { return SqQueryFlagByIdx<1>(vm); }

// @decomp va=0x1407ae830 symbol=SqQueryFlagD0 status=cleaned name=SqQueryFlagD0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagD0(SQVMStub* vm) { return SqQueryFlagByIdx<2>(vm); }

// @decomp va=0x1407ae8c0 symbol=SqQueryFlagB8 status=cleaned name=SqQueryFlagB8 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagB8(SQVMStub* vm) { return SqQueryFlagByIdx<3>(vm); }

// @decomp va=0x1407ae950 symbol=SqQueryFlagB0 status=cleaned name=SqQueryFlagB0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SqQueryFlagB0(SQVMStub* vm) { return SqQueryFlagByIdx<4>(vm); }

struct DefaultElem72
{
    int a;
    int b;
    u8 pad[0x48 - 8];
    DefaultElem72() { a = -1; b = 0x1ffff; }
};

struct DefaultElem32
{
    int a, b, c, d;
    u8 pad[0x20 - 16];
    DefaultElem32() { a = -1; b = -1; c = -1; d = -1; }
};

template <int kId>
static inline UtlElem72* GetUtlElem72(UtlListStub<UtlElem72>* self, u16 idx)
{
    static DefaultElem72 s_invalid;
    if (idx == 0xFFFF)
        return reinterpret_cast<UtlElem72*>(&s_invalid);
    return &self->m_pMemory[idx];
}

template <int kId>
static inline UtlElem32* GetUtlElem32(UtlListStub<UtlElem32>* self, int idx)
{
    static DefaultElem32 s_invalid;
    if (idx == -1)
        return reinterpret_cast<UtlElem32*>(&s_invalid);
    return &self->m_pMemory[idx];
}

