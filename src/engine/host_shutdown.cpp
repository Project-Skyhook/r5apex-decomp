// @decomp-ltcg
// @decomp-flags /GA /d2mtschedlimit65535
// Stop the host subsystems in dependency order.
#include "tier1/stricmp.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <assert.h>
#include "tier0/pointer_bits.h"
#include <cstring>
#include "tier0/index_bits.h"

struct IMatSysVtbl_HS
{
    u8 pad00[0x180];
    void* (__fastcall *GetCurrentContext)(void* self); // +0x180
    u8 pad188[0x170];
    void (__fastcall *FinishRender)(void* self);       // +0x2f8
    u8 pad300[0x118];
    void (__fastcall *FindTexture_Reset)(void* self, const char* name); // +0x418
};

struct IMatSys_HS { IMatSysVtbl_HS* vtbl; };

struct IEngineCmdVtbl_HS
{
    u8 pad00[0x20];
    const char* (__fastcall *CheckParm)(void* self, const char* parm, const char** val); // +0x20
};
struct IEngineCmd_HS { IEngineCmdVtbl_HS* vtbl; };

struct ISoundSysVtbl_HS
{
    u8 pad00[0x240];
    void (__fastcall *Shutdown)(void* self); // +0x240
};
struct ISoundSys_HS { ISoundSysVtbl_HS* vtbl; };

struct IObj10Vtbl_HS
{
    u8 pad00[0x08];
    void (__fastcall *Vfunc08)(void* self); // +0x08
    void (__fastcall *Vfunc10)(void* self); // +0x10
    void (__fastcall *Vfunc18)(void* self, s32 arg); // +0x18
    u8 pad20[0x08];
    void (__fastcall *Vfunc28)(void* self); // +0x28
    void (__fastcall *Vfunc30)(void* self); // +0x30
    u8 pad38[0x20];
    void (__fastcall *Vfunc58)(void* self); // +0x58
    u8 pad60[0x08];
    void (__fastcall *Vfunc68)(void* self); // +0x68
    u8 pad70[0x10];
    void (__fastcall *Vfunc80)(void* self); // +0x80
    u8 pad88[0x48];
    void (__fastcall *VfuncD0)(void* self, void* item); // +0xd0
    u8 padD8[0x20];
    void (__fastcall *VfuncF8)(void* self); // +0xf8
};
struct IObj_HS { IObj10Vtbl_HS* vtbl; };

struct IAllocVtbl_HS
{
    u8 pad00[0x28];
    void (__fastcall *Free)(void* self, void* ptr); // +0x28
};
struct IAlloc_HS { IAllocVtbl_HS* vtbl; };

struct ShutdownProfEntry_HS
{
    u8 pad00[8];
    const char* name; // +0x08
    s32 depth;        // +0x10
    u8 pad14[4];
    u8 mismatch;      // +0x18
};

struct EntHandleEntry_HS
{
    u64 data; // serial in upper 32 bits
    u8 pad08[0x38];
};

struct CmdNode_HS
{
    CmdNode_HS* next; // +0x00
    u8 pad08[0x20];
    void* name;       // +0x28
};

struct KeyBindPair_HS
{
    void* ptr[2];     // +0x00, +0x08
    u8 pad10[0x18];   // total stride 0x28
};

struct CEventNode_HS
{
    void* client;
    s32* statePtr;    // +0x08
};

extern "C"
{
    extern u8 g_bShutdown_1696a9c41;
    extern u32 g_ShutdownHandle_141716e5c;
    extern EntHandleEntry_HS g_EntTable_167ee3e20[];
    extern u8 g_bFlag_14b37d969;
    extern u8 g_bFlag_14b37ca39;
    extern u8 g_bFlag_14b37c52f;
    extern IMatSys_HS* g_pMatSys_14d40b378;
    extern u8 g_bFlag_14b37d979;
    extern IEngineCmd_HS g_CmdLine_141f07600;
    extern u8 g_bCmdLineReady_167208b0d;
    extern ISoundSys_HS g_SoundSys_160735450;
    extern IObj_HS* g_pSoundObj_14b38b6d0;
    extern s32 g_ItemCount_1634f14e8;
    extern void** g_ItemArray_1634f14f0;
    extern IObj_HS* g_pMgr_14d40b328;
    extern u8 g_bNetExtra_1634f1690;
    extern __m128i g_ClearBuf_1634f14b0[3];
    extern s32 g_ClearDword_1634f1500;
    extern s32 g_ClearDword_1634f1490;
    extern u8 g_ClearByte_1634f1430;
    extern u64 g_ClearQword_1634f14e0;
    extern u64 g_ClearQword_1634f1638;
    extern IObj_HS* g_pRender_14d40b2e0;
    extern void* g_pFreePtr_14b37c998;
    extern u8 g_bScrFlag_14b37ca61;
    extern IObj_HS* g_pClientLock_14d40b3c0;
    extern IObj_HS* g_pClientObj_14b37bcb0;
    extern IObj_HS* g_pClientObj2_14b37c3c0;
    extern u64 g_ClientClr1_14b37bca8;
    extern u64 g_ClientClr2_14b37bd10;
    extern void* g_pTextMsgBuf_14b383418;
    extern IAlloc_HS* g_pMemAlloc_14d40b538;
    extern IObj_HS g_EngineVGui_141741310;
    extern IObj_HS g_StaticPropMgr_141744e70;
    extern IObj_HS g_ModelLoader_14173b210;
    extern u8 g_bVpkFlag_16709dddf;
    extern const char g_EmptyStr_141324120[];
    extern const char* g_VpkStr0_141874660;
    extern const char* g_VpkStr1_141874778;
    extern const char* g_VpkStr2_141874890;
    extern const char* g_VpkStr3_1418749a8;
    extern const char* g_VpkStr4_141874ac0;
    extern IObj_HS* g_pMatObj1_14b37c4f8;
    extern IObj_HS* g_pMatObj2_14b37c508;
    extern s32 g_ProfCount_16069fa80;
    extern ShutdownProfEntry_HS** volatile g_ProfList_16069fa90;
    struct ClientHandleSlot { u32 handle; byte reserved[0x7c]; };
    extern ClientHandleSlot g_ClientHandles_16069bdfc[2];
    struct ClientHandleCheck { u32 flags; u32 handle; byte reserved[0x570]; };
    extern ClientHandleCheck g_ClientCheck_14c064490[];
    extern CEventNode_HS g_ClientNodes_14c113490[];
    extern KeyBindPair_HS g_KeyBinds_160676ee0[0x135];
    extern volatile long g_MemInitLock_16721507c;
    extern IAlloc_HS* volatile g_pMemAllocInst_16a27e000;
    extern u8 g_bTimerInit_1696cc5b9;
    extern u8 g_MemAllocStorage_167f4d240[];
    extern void* g_pNetThread_14c18e018;
    extern u32 g_NetFlag_16710a154;
    extern u64 g_NetState_14c18f0a0;
    struct QueuedPacket;
    extern QueuedPacket* g_PacketHeads_1666ed2e0[4];
    extern u8 g_NetMgr_14173e530[];
    extern u8 g_bNetFlag1_14b37c52c;
    extern u8 g_bNetFlag2_14b37ca3a;
    extern u8 g_bNoWinsock_14b37bf87;
    extern IObj_HS* g_pCVar_14d40b348;
    extern CmdNode_HS* g_pCmdList_14b37c4a8;
    extern IObj_HS* g_pConObj_14b37d970;
    extern void* g_pConArg_14b37c4e8;
    struct ConsoleBase
    {
        void* primaryMethods;
        struct Listener
        {
            struct Methods
            {
                void* reserved[3];
                void (*Shutdown)(Listener*, void*);
            }* methods;
        } listener;
    };
    extern ConsoleBase* g_pConBase_14171a598;
    extern u8 g_bConActive_149105759;
    extern u8 g_bMemFlag_14b37ca20;
    extern u32 g_HostState_14184500c;

    extern void __fastcall Host_ShutdownSub_14022fcb0(s32 idx);
    extern void __fastcall Host_Cleanup_140234190();
    extern void __fastcall Host_Flag_14023cca0(u8 flag);
    extern void __fastcall ClearPackets_1402647B0(QueuedPacket** head);
    extern void __fastcall Net_Sub1_1402672a0();
    extern void __fastcall Net_Sub2_140267a50();
    extern void __fastcall Net_MgrShut_140268650(void* mgr);
    extern void __fastcall Mem_Shut_140270210();
    extern void __fastcall PIN_Shut_140274200(s32 flag);
    extern void __fastcall Host_SubA_1402a2320();
    extern void __fastcall SV_Shutdown_140312250();
    extern void __fastcall Http_WaitSlot_14032a050(CEventNode_HS* p);
    extern void __fastcall Net_ExtraShut_140330680();
    extern void __fastcall VPK_Shut1_1403415a0();
    extern void __fastcall VPK_Shut2_140341650();
    extern void __fastcall VPK_Shut3_140341d40();
    extern void __fastcall VPK_Shut4_1403420b0(u8 flag);
    extern void __fastcall MatSys_Reset_140366820(void* ctx, s32 zero);
    extern IAlloc_HS* __fastcall MemAlloc_Init_140461980(void* storage);
    extern IAlloc_HS* __fastcall MemAlloc_Get_140462930();
    extern void* __fastcall GetConsoleWnd_1404669c0();
    extern void __fastcall Delete_14117FCF0(void* ptr, size_t size);

    extern __declspec(dllimport) u32 timeBeginPeriod(u32 period);
    extern __declspec(dllimport) void Sleep(u32 ms);
    extern __declspec(dllimport) u32 WaitForSingleObject(void* h, u32 ms);
    extern __declspec(dllimport) s32 WSACleanup();
    extern __declspec(dllimport) void* GetCurrentProcess();
    extern __declspec(dllimport) s32 SetPriorityClass(void* h, u32 cls);
    extern __declspec(dllimport) void* GetCurrentThread();
    extern __declspec(dllimport) s32 SetThreadPriority(void* h, s32 prio);
}

static DECOMP_NOINLINE int Q_stricmp_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

static FORCEINLINE void ProfScope_Pop(int& count, const char* scopeName)
{
    if (count)
    {
        int i = 0;
        if (count > 0)
        {
            ShutdownProfEntry_HS* entry;
            int depth;
            auto* cursor = g_ProfList_16069fa90;
            do
            {
                entry = *cursor;
                depth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry->depth));
                if (depth)
                    break;
                ++i;
                ++cursor;
            } while (i < count);

            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(depth)) && Q_stricmp_140466D30(entry->name, scopeName) && !entry->mismatch)
            {
                static_cast<volatile ShutdownProfEntry_HS*>(entry)->mismatch = true;
                count = static_cast<volatile s32&>(g_ProfCount_16069fa80);
            }
        }

        int j = 0;
        if (count > 0)
        {
            auto* cursor = g_ProfList_16069fa90;
            do
            {
                auto* profile = *cursor;
                if (!V_stricmp_Unrolled(profile->name, scopeName))
                {
                    --profile->depth;
                    count = g_ProfCount_16069fa80;
                    break;
                }
                ++j;
                ++cursor;
            } while (j<count);
        }
    }
}

template<bool FinalScope = false>
static FORCEINLINE void ProfScope_PopC(int& count, const char* scopeName)
{
    if (count)
    {
        int i = 0;
        if (count > 0)
        {
            ShutdownProfEntry_HS* entry;
            int depth;
            auto* cursor = g_ProfList_16069fa90;
            do
            {
                entry = *cursor;
                depth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry->depth));
                if (depth)
                    break;
                ++i;
                ++cursor;
            } while (i < count);

            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(depth)) && Q_stricmp_140466D30(entry->name, scopeName) && !entry->mismatch)
            {
                static_cast<volatile ShutdownProfEntry_HS*>(entry)->mismatch = true;
                count = static_cast<volatile s32&>(g_ProfCount_16069fa80);
            }
        }

        int j = 0;
        if (count > 0)
        {
            auto* cursor = g_ProfList_16069fa90;
            for (; j < count; ++j, ++cursor)
            {
                auto* profile = *cursor;
                if (!Q_stricmp_140466D30(profile->name, scopeName))
                {
                    --profile->depth;
                    count = FinalScope ? IndexOps::ThroughCarry(g_ProfCount_16069fa80) : g_ProfCount_16069fa80;
                    break;
                }
            }
        }
    }
}

static __forceinline IAlloc_HS* GetMemAlloc_Inline()
{
    IAlloc_HS* a = g_pMemAlloc_14d40b538;
    if (a)
        return a;
    if (_InterlockedCompareExchange(&g_MemInitLock_16721507c, 1, 0))
    {
        while (!(a = g_pMemAllocInst_16a27e000))
        {
            if (!g_bTimerInit_1696cc5b9)
            {
                g_bTimerInit_1696cc5b9 = 1;
                timeBeginPeriod(1);
            }
            Sleep(0);
        }
    }
    else
        g_pMemAllocInst_16a27e000 = a = MemAlloc_Init_140461980(g_MemAllocStorage_167f4d240);
    g_pMemAlloc_14d40b538 = a;
    return a;
}

static_assert(sizeof(ClientHandleSlot) == 0x80, "Pending slot stride");
static_assert(sizeof(ClientHandleCheck) == 0x578, "HTTP request stride");
static_assert(sizeof(CEventNode_HS) == 0x10, "HTTP table stride");
static_assert(sizeof(KeyBindPair_HS) == 0x28, "Key binding stride");
static_assert(sizeof(CmdNode_HS) == 0x30, "Command node size");
static_assert(__builtin_offsetof(ConsoleBase, listener) == 8, "Listener base");
static_assert(__builtin_offsetof(IAllocVtbl_HS, Free) == 0x28, "Allocator release");

static FORCEINLINE CEventNode_HS* ResolvePendingRequest(u32 handle)
{
    const u32 index = handle & 0xffffu;
    if (index > 0x200)
        return nullptr;
    if (g_ClientCheck_14c064490[index].handle != handle)
        return nullptr;
    return &g_ClientNodes_14c113490[index];
}

// @decomp va=0x140239620 symbol=Host_Shutdown_HS status=cleaned name=Host_Shutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_Shutdown_HS()
{
    if (g_bShutdown_1696a9c41)
        return;
    g_bShutdown_1696a9c41 = 1;

    u32 h = g_ShutdownHandle_141716e5c;
    if (h != 0x3000)
    {
        u32 serial = (u32)(g_EntTable_167ee3e20[h & 0xfff].data >> 32);
        if (IndexOps::ThroughSimd(serial & 0xffffc000U) != (h & 0xffffc000U))
            h = 0x3000;
        g_ShutdownHandle_141716e5c = h;
    }

    u8 wasFlag = g_bFlag_14b37d969;
    g_bFlag_14b37ca39 = 0;
    if (wasFlag && g_bFlag_14b37c52f)
    {
        Host_ShutdownSub_14022fcb0(0);
        Host_ShutdownSub_14022fcb0(1);
        void* ctx = g_pMatSys_14d40b378->vtbl->GetCurrentContext(g_pMatSys_14d40b378);
        MatSys_Reset_140366820(ctx, 0);
    }

    Host_Flag_14023cca0(1);
    g_bFlag_14b37d979 = 1;
    Host_SubA_1402a2320();

    IEngineCmd_HS* cmd = !g_bCmdLineReady_167208b0d ? nullptr : &g_CmdLine_141f07600;
    // Host shutdown runs after the process command line is installed.
    assert(cmd);
    if (!cmd->vtbl->CheckParm(cmd, "-nosound", nullptr))
    {
        g_SoundSys_160735450.vtbl->Shutdown(&g_SoundSys_160735450);
        if (g_pSoundObj_14b38b6d0)
            g_pSoundObj_14b38b6d0->vtbl->Vfunc10(g_pSoundObj_14b38b6d0);
        g_pSoundObj_14b38b6d0 = nullptr;
    }

    for (s32 i = 0; i < g_ItemCount_1634f14e8; ++i)
    {
        void*& item = g_ItemArray_1634f14f0[i];
        if (item)
        {
            g_pMgr_14d40b328->vtbl->VfuncD0(g_pMgr_14d40b328, item);
            item = nullptr;
            _ReadWriteBarrier();
        }
    }

    _mm_store_si128(&g_ClearBuf_1634f14b0[0], _mm_set1_epi32(0));
    _mm_store_si128(&g_ClearBuf_1634f14b0[1], _mm_setzero_si128());
    _mm_store_si128(&g_ClearBuf_1634f14b0[2], _mm_castpd_si128(_mm_setzero_pd()));
    g_ItemCount_1634f14e8 = 0;
    g_ClearDword_1634f1500 = 0;
    g_ClearDword_1634f1490 = 0;
    g_ClearByte_1634f1430 = 0;
    g_ClearQword_1634f14e0 = 0;
    g_ClearQword_1634f1638 = 0;
    g_bFlag_14b37d969 = 0;
    if (g_bNetExtra_1634f1690)
        Net_ExtraShut_140330680();

    g_pRender_14d40b2e0->vtbl->VfuncF8(g_pRender_14d40b2e0);
    int profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "R_Shutdown()");

    Delete_14117FCF0(g_pFreePtr_14b37c998, 0x10);
    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "SCR_Shutdown()");

    g_bScrFlag_14b37ca61 = 0;
    ProfScope_Pop(profileCount, "ClientDLL_Shutdown()");

    g_pClientLock_14d40b3c0->vtbl->Vfunc58(g_pClientLock_14d40b3c0);
    g_pMatSys_14d40b378->vtbl->FinishRender(g_pMatSys_14d40b378);
    g_pClientLock_14d40b3c0->vtbl->Vfunc58(g_pClientLock_14d40b3c0);
    if (g_pClientObj_14b37bcb0)
        g_pClientObj_14b37bcb0->vtbl->Vfunc10(g_pClientObj_14b37bcb0);
    g_ClientClr1_14b37bca8 = 0;
    g_pClientObj_14b37bcb0 = nullptr;
    g_ClientClr2_14b37bd10 = 0;
    g_pClientObj2_14b37c3c0->vtbl->Vfunc30(g_pClientObj2_14b37c3c0);
    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "TextMessageShutdown()");

    if (g_pTextMsgBuf_14b383418)
    {
        IAlloc_HS* a = g_pMemAlloc_14d40b538;
        if (!a)
        {
            a = MemAlloc_Get_140462930();
            g_pMemAlloc_14d40b538 = a;
        }
        assert(a);
        a->vtbl->Free(a, g_pTextMsgBuf_14b383418);
        profileCount = g_ProfCount_16069fa80;
        g_pTextMsgBuf_14b383418 = nullptr;
    }
    ProfScope_Pop(profileCount, "ImguiEngine_Shutdown()");
    ProfScope_Pop(profileCount, "ImguiConsole_Shutdown()");
    ProfScope_Pop(profileCount, "EngineVGui()->Shutdown()");

    g_EngineVGui_141741310.vtbl->Vfunc80(&g_EngineVGui_141741310);
    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "StaticPropMgr()->Shutdown()");

    g_StaticPropMgr_141744e70.vtbl->Vfunc08(&g_StaticPropMgr_141744e70);
    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "EngineUnloadVPKs()");

    g_ModelLoader_14173b210.vtbl->Vfunc58(&g_ModelLoader_14173b210);
    g_bVpkFlag_16709dddf = 0;
    const char* empty = g_EmptyStr_141324120;
    g_VpkStr0_141874660 = empty;
    g_VpkStr1_141874778 = empty;
    g_VpkStr2_141874890 = empty;
    g_VpkStr3_1418749a8 = empty;
    g_VpkStr4_141874ac0 = empty;
    VPK_Shut3_140341d40();
    VPK_Shut1_1403415a0();
    VPK_Shut2_140341650();
    VPK_Shut4_1403420b0(1);
    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "modelloader->ShutdownModelLoader()");

    g_ModelLoader_14173b210.vtbl->Vfunc08(&g_ModelLoader_14173b210);
    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "ShutdownStudioRender()");
    ProfScope_Pop(profileCount, "ShutdownMaterialSystem()");

    if (g_pMatObj1_14b37c4f8)
        g_pMatObj1_14b37c4f8->vtbl->Vfunc68(g_pMatObj1_14b37c4f8);
    g_pMatSys_14d40b378->vtbl->FindTexture_Reset(g_pMatSys_14d40b378, "_rt_FullFrameDepth");
    if (g_pMatObj2_14b37c508)
        g_pMatObj2_14b37c508->vtbl->Vfunc08(g_pMatObj2_14b37c508);
    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "CL_Shutdown()");
    ProfScope_Pop(profileCount, "PINTelemetry_Shutdown()");

    PIN_Shut_140274200(1);
    PIN_Shut_140274200(0);

    for (int i = 0; i < 2; ++i)
    {
        for (;;)
        {
            CEventNode_HS* entry = ResolvePendingRequest(g_ClientHandles_16069bdfc[i].handle);
            if (!entry)
                break;
            assert(entry->client && entry->statePtr);
            if (*entry->statePtr == 2)
                break;
            // No call or write intervenes between lookup and wait.
            auto* current = ResolvePendingRequest(g_ClientHandles_16069bdfc[i].handle);
            assert(current == entry);
            Http_WaitSlot_14032a050(current);
        }
    }

    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "sv.Shutdown()");
    SV_Shutdown_140312250();
    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "Key_Shutdown()");

    for (size_t i = 0; i < 0x135; ++i)
    {
        for (s32 j = 0; j < 2; ++j)
        {
            void* p;
            memcpy(&p, &g_KeyBinds_160676ee0[i].ptr[j], sizeof p);
            IAlloc_HS* a = GetMemAlloc_Inline();
            assert(a);
            a->vtbl->Free(a, PointerOps::ThroughSimd(p));
            g_KeyBinds_160676ee0[i].ptr[j] = nullptr;
        }
    }

    profileCount = g_ProfCount_16069fa80;
    ProfScope_Pop(profileCount, "NET_Shutdown()");
    g_NetFlag_16710a154 = 0;
    g_NetState_14c18f0a0 = 0xffffffffffffc568ULL;
    WaitForSingleObject(g_pNetThread_14c18e018, 0xffffffffU);
    for (s32 i = 0; i < 4; ++i)
        ClearPackets_1402647B0(&g_PacketHeads_1666ed2e0[i]);
    Net_MgrShut_140268650(g_NetMgr_14173e530);
    g_bNetFlag1_14b37c52c = 0;
    g_bNetFlag2_14b37ca3a = 0;
    Net_Sub1_1402672a0();
    Net_Sub2_140267a50();
    if (!g_bNoWinsock_14b37bf87)
        WSACleanup();
    g_NetFlag_16710a154 = 0;
    g_NetState_14c18f0a0 = 0xffffffffffffc568ULL;
    if (WaitForSingleObject(g_pNetThread_14c18e018, 0xbb8U) != 0)
        return;

    profileCount = g_ProfCount_16069fa80;
    ProfScope_PopC(profileCount, "COM_Shutdown()");
    ProfScope_PopC(profileCount, "V_Shutdown()");
    ProfScope_PopC(profileCount, "g_pCVar->Shutdown()");
    g_pCVar_14d40b348->vtbl->Vfunc28(g_pCVar_14d40b348);

    profileCount = g_ProfCount_16069fa80;
    ProfScope_PopC(profileCount, "Cmd_Shutdown()");
    if (g_pCmdList_14b37c4a8)
    {
        do
        {
            CmdNode_HS* next = g_pCmdList_14b37c4a8->next;
            Delete_14117FCF0(g_pCmdList_14b37c4a8->name, 1);
            Delete_14117FCF0(g_pCmdList_14b37c4a8, 0x30);
            g_pCmdList_14b37c4a8 = next;
        } while (g_pCmdList_14b37c4a8);
        profileCount = g_ProfCount_16069fa80;
    }

    ProfScope_PopC(profileCount, "Cbuf_Shutdown()");
    ProfScope_PopC(profileCount, "Con_Shutdown()");
    if (g_pConObj_14b37d970)
    {
        g_pConObj_14b37d970->vtbl->Vfunc18(g_pConObj_14b37d970, 1);
        profileCount = g_ProfCount_16069fa80;
    }
    if (g_pConArg_14b37c4e8)
    {
        assert(g_pConBase_14171a598);
        auto* listener = &g_pConBase_14171a598->listener;
        listener->methods->Shutdown(listener, g_pConArg_14b37c4e8);
        profileCount = g_ProfCount_16069fa80;
    }
    g_bConActive_149105759 = 0;

    ProfScope_PopC<true>(profileCount, "Memory_Shutdown()");
    Mem_Shut_140270210();

    if (g_bMemFlag_14b37ca20 && GetConsoleWnd_1404669c0())
    {
        SetPriorityClass(GetCurrentProcess(), 0x20);
        SetThreadPriority(GetCurrentThread(), 0);
    }

    Host_Cleanup_140234190();
    g_HostState_14184500c = 0;
}
