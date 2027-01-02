// @decomp-ltcg
// @decomp-flags /EHa
#include "tier0/platform.h"
#include <string.h>

namespace ModAppSystem
{
struct RegNode
{
    u8 pad00[0x10];
    RegNode* next;
};

struct RegNodeAlt
{
    u8 pad00[0x10];
    RegNodeAlt* next;
};

struct CmdLine
{
    void** vtable;
};

struct AppSystem
{
    void** vtable;
};

struct MemAlloc
{
    void** vtable;
};

struct AppSystemPair
{
    const char* moduleName;
    const char* interfaceName;
};

struct AppSystemMemory
{
    AppSystemPair* data;
    s64 alloc;
    s64 count;
    ~AppSystemMemory();
};

struct AppSystemList
{
    AppSystemMemory mem;
    int flags;
    AppSystemList()
    {
        mem.data = nullptr;
        mem.alloc = 0;
        mem.count = 0;
        flags = 0;
    }
};

extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" MemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE void FreeMem(void* p)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    using FnFree = void (*)(MemAlloc*, void*);
    reinterpret_cast<FnFree>(g_pMemAlloc_14D40B538->vtable[0x28 / 8])(g_pMemAlloc_14D40B538, p);
}

AppSystemMemory::~AppSystemMemory()
{
    if (count >= 0)
    {
        AppSystemPair* p = data;
        if (p)
        {
            MemAlloc* a = g_pMemAlloc_14D40B538;
            if (!a) { a = CreateMemAlloc_140462930(); g_pMemAlloc_14D40B538 = a; }
            using FnFree = void (*)(MemAlloc*, void*);
            reinterpret_cast<FnFree>(a->vtable[0x28 / 8])(a, p);
            data = nullptr;
        }
        alloc = 0;
    }
}

struct ModAppGroup
{
    u8 pad00[0xa8];
    u8 isDedicated; // +0xa8
};

struct SharedAppSystems
{
    void** vtable;
};

extern "C" char g_VerBuf_1634F4460[8];
extern "C" int g_Protocol_167106054;
extern "C" char g_ModName_1634F4408[8];

extern "C" RegNode* g_RegList0_14D4EB6C0;
extern "C" RegNode* g_RegList1_14D4EB6D8;
extern "C" RegNode* g_RegList2_14D4EB6D0;
extern "C" RegNode* g_RegList3_14D415138;
extern "C" RegNode* g_RegList4_14D4EB6C8;

extern "C" u8 g_N0_142871F68[0x18];
extern "C" u8 g_N1_142870CF0[0x18];
extern "C" u8 g_N2_142871E08[0x18];
extern "C" u8 g_N3_1428712D8[0x18];
extern "C" u8 g_N4_142870AA8[0x18];
extern "C" u8 g_N5_142871328[0x18];
extern "C" u8 g_N6_142871790[0x18];
extern "C" u8 g_N7_1428722E8[0x18];

extern "C" u8 g_A0_14286EA18[0x18];
extern "C" u8 g_A1_14286E958[0x18];
extern "C" u8 g_A2_142866808[0x18];
extern "C" u8 g_A3_1428667A8[0x18];
extern "C" u8 g_A4_1428667C8[0x18];
extern "C" u8 g_A5_1428669E8[0x18];
extern "C" u8 g_A6_142866A28[0x18];
extern "C" u8 g_A7_142866598[0x18];
extern "C" u8 g_A8_142866578[0x18];
extern "C" u8 g_A9_142866938[0x18];
extern "C" u8 g_A10_142866788[0x18];
extern "C" u8 g_A11_1428667E8[0x18];
extern "C" u8 g_A12_1428669C8[0x18];
extern "C" u8 g_A13_142866A08[0x18];
extern "C" u8 g_A14_142865B98[0x18];
extern "C" u8 g_A15_1428663A8[0x18];
extern "C" u8 g_A16_142865D88[0x18];
extern "C" u8 g_A17_142865BB8[0x18];

extern "C" u8 g_B0_141F037A8[0x18];
extern "C" u8 g_B1_141F0B0B8[0x18];
extern "C" u8 g_B2_141746E28[0x18];
extern "C" u8 g_B3_1417446E8[0x18];
extern "C" u8 g_B4_141808AA8[0x18];
extern "C" u8 g_B5_141742D68[0x18];
extern "C" u8 g_B6_141809148[0x18];
extern "C" u8 g_B7_1418085E8[0x18];
extern "C" u8 g_B8_1418084C8[0x18];
extern "C" u8 g_B9_141808EE8[0x18];
extern "C" u8 g_B10_1417467B8[0x18];
extern "C" u8 g_B11_141744148[0x18];
extern "C" u8 g_B12_141808308[0x18];
extern "C" u8 g_B13_141744208[0x18];
extern "C" u8 g_B14_14173ECC8[0x18];
extern "C" u8 g_B15_14173CF58[0x18];
extern "C" u8 g_B16_14173EDE8[0x18];
extern "C" u8 g_B17_14173C718[0x18];

extern "C" u8 g_C0_142870DA0[0x18];
extern "C" u8 g_C1_142871DB8[0x18];
extern "C" u8 g_C2_142871F48[0x18];
extern "C" u8 g_C3_142870A88[0x18];
extern "C" u8 g_C4_14287B708[0x18];

extern "C" AppSystem g_PhysicsData_141F10CA0;
extern "C" AppSystem* g_Clock_14B37C3C0;
extern "C" u8 g_LeafIface_14173DAA8[];
extern "C" void* g_LeafPtr_14B37C508;
extern "C" u8 g_ServerArg_141809DA0[];
extern "C" void* g_Factory_14B383530;
extern "C" AppSystem* g_MatSysExt_14D40B330;
extern "C" CmdLine g_CommandLine_141F07600;
extern "C" u8 g_CommandLineReady_167208B0D;
extern "C" u8 g_WaitDebug_1696CC5B9;
extern "C" u32 g_State_1634DE458;
extern "C" void* (*g_ServerFactory_14B3800D8)(const char*, int*);
extern "C" SharedAppSystems g_ClientSharedApps_14173D2F8;
extern "C" u8 g_NoServerApps_14C1174DB;
extern "C" const char g_Empty_141324120[];

extern "C" void SetPath_14047FA30(char*, const char*, int);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" void GetGlobalTime_1402D9C40();
extern "C" u32 (*__imp_timeBeginPeriod_141296DE0)(u32);
extern "C" void (*__imp_Sleep_1412968F8)(u32);

struct KeyValues
{
    u32 m_iKeyName : 24;
    u32 m_iKeyNameCaseSensitive1 : 8;
    u32 pad4;
    const char* m_sValue;
    const wchar_t* m_wsValue;
    union
    {
        int m_iValue;
        float m_flValue;
        u64 m_u64Value;
    };
    u8 pad20[0x8];
    s8 m_iDataType;
    u8 m_bHasEscapeSequences;
    u16 m_iKeyNameCaseSensitive2;
    u8 pad2C[0x24];
};
static_assert(sizeof(KeyValues) == 0x50, "KeyValues size");

struct KVSystemVtbl
{
    void* slot0;
    void* (*AllocKeyValuesMemory)(void* self, int size);
    void (*FreeKeyValuesMemory)(void* self, void* mem);
    void* slots[7];
    int (*GetSymbolForStringCaseSensitive)(void* self, int* outCaseInsensitive, const char* name, bool bCreate);
};

struct IKeyValuesSystem
{
    KVSystemVtbl* vtable;
};

extern "C" IKeyValuesSystem g_Global_141F105C0;
extern "C" u8* g_Global_14171A598;
extern "C" void* g_Global_14B383120;
extern "C" char g_Global_14B383140[];
extern "C" char g_Global_14B38323F;
extern "C" char g_Global_14B383240[];
extern "C" char g_Global_14B38333F;
extern "C" char g_Global_14B383340[];
extern "C" char g_Global_14B38335F;
extern "C" int g_Global_14B383360;
extern "C" int g_Global_14B383364;
extern "C" bool g_Global_14B383368;
extern "C" bool g_Global_14B383369;

extern "C" int sub_1402961E0(const char* dllName);
extern "C" void sub_140473210(KeyValues* kv);
extern "C" bool sub_140473670(KeyValues* kv, void* fs, const char* file, const char* pathId, void* pfn);
extern "C" KeyValues* sub_1404744E0(KeyValues* kv, const char* keyName, bool bCreate);
extern "C" const char* sub_140474AE0(KeyValues* kv, const char* keyName, const char* defVal);
extern "C" int sub_1411ADD54(const wchar_t* s);
extern "C" char* sub_1411BD6D0(char* dst, const char* src, int n);

static __forceinline void Q_strncpy(char* dst, const char* src, int maxLen)
{
    sub_1411BD6D0(dst, src, maxLen);
    dst[maxLen - 1] = '\0';
}

static __forceinline int GetKVInt(KeyValues* kv, const char* keyName, int defaultValue)
{
    KeyValues* dat = sub_1404744E0(kv, keyName, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1: return ParseInt_1411ADD80(dat->m_sValue);
        case 3: return static_cast<int>(dat->m_flValue);
        case 5: return sub_1411ADD54(dat->m_wsValue);
        case 7: return 0;
        default: return dat->m_iValue;
        }
    }
    return defaultValue;
}

// The standalone loader at 0x140296350 uses the incoming argument's
// home slot as temporary storage for the case-insensitive symbol.
// The incoming value is unused. Keep that signature and use a local.
static DECOMP_NOINLINE int LoadGameInfo_140296350(void*)
{
    memset(g_Global_14B383140, 0, 0x22C);
    g_Global_14B383360 = 1;
    g_Global_14B383368 = true;
    g_Global_14B383120 = nullptr;

    KeyValues* kv = static_cast<KeyValues*>(g_Global_141F105C0.vtable->AllocKeyValuesMemory(&g_Global_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->m_iKeyName = 0;
        kv->m_iKeyNameCaseSensitive1 = 0;
        kv->m_iDataType = 0;
        kv->m_bHasEscapeSequences = 0;
        kv->m_iKeyNameCaseSensitive2 = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x38) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x30) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x40) = 0;
        kv->m_sValue = nullptr;
        kv->m_wsValue = nullptr;
        kv->m_u64Value = 0;
        int symbolIndex = -1;
        int sym = g_Global_141F105C0.vtable->GetSymbolForStringCaseSensitive(&g_Global_141F105C0, &symbolIndex, "modinfo", true);
        kv->m_iKeyName = 0;
        kv->m_iKeyName = symbolIndex;
        kv->m_iKeyNameCaseSensitive1 = static_cast<u8>(sym);
        kv->m_iKeyNameCaseSensitive2 = static_cast<u16>(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }

    void* fs = g_Global_14171A598 ? (g_Global_14171A598 + 8) : nullptr;
    if (sub_140473670(kv, fs, "gameinfo.txt", nullptr, nullptr))
    {
        Q_strncpy(g_Global_14B383140, sub_140474AE0(kv, "url_info", g_Empty_141324120), 0x100);
        Q_strncpy(g_Global_14B383240, sub_140474AE0(kv, "url_dl", g_Empty_141324120), 0x100);
        g_Global_14B383360 = GetKVInt(kv, "version", 0);
        g_Global_14B383364 = GetKVInt(kv, "size", 0);
        g_Global_14B383368 = (GetKVInt(kv, "svonly", 0) != 0);
        g_Global_14B383369 = (GetKVInt(kv, "cldll", 0) != 0);
        Q_strncpy(g_Global_14B383340, sub_140474AE0(kv, "hlversion", g_Empty_141324120), 0x20);
    }

    if (kv)
    {
        sub_140473210(kv);
        g_Global_141F105C0.vtable->FreeKeyValuesMemory(&g_Global_141F105C0, kv);
    }

    return sub_1402961E0("server128.dll");
}


extern "C" __declspec(noalias) void AppendPair_1403455A0(AppSystemList*, const AppSystemPair*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE int StrIcmpInline(const char* a, const char* b)
{
    for (;;)
    {
        int ca = static_cast<unsigned char>(*a);
        int cb = static_cast<unsigned char>(*b);
        if (ca != cb)
        {
            if (cb == 0)
                return ca - cb;
            int la = (static_cast<unsigned>(ca - 'A') <= 25u) ? (ca + 32) : ca;
            int lb = (static_cast<unsigned>(cb - 'A') <= 25u) ? (cb + 32) : cb;
            if (la != lb)
                return la - lb;
        }
        else if (ca == 0)
        {
            return 0;
        }
        ++a;
        ++b;
    }
}

static DECOMP_NOINLINE bool FindInterfaceVersion_140344FE0(void*, AppSystemList* list, const char* mod, const char* iface)
{
    for (int i = 0; i < list->flags; ++i)
    {
        if (StrIcmpInline(list->mem.data[i].moduleName, mod) == 0)
        {
            const char* existing = list->mem.data[i].interfaceName;
            if (Compare_140466D30(existing, iface) != 0)
            {
                Error_140464C60(
                    "Game and client .dlls requesting different versions '%s' vs. '%s' from '%s'\n",
                    existing, iface, mod);
            }
            return true;
        }
    }
    return false;
}
extern "C" int LoadModule_1401B3710(ModAppGroup*, const char*);
extern "C" void* AddSystem_1401B3860(ModAppGroup*, int, const char*);

static FORCEINLINE void LinkNode(RegNode*& head, u8* mem)
{
    RegNode* n = reinterpret_cast<RegNode*>(mem);
    n->next = head;
    head = n;
}

// @decomp va=0x140344980 symbol=CModAppSystemGroup_Create_140344980 status=cleaned name=CModAppSystemGroup::Create subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModAppSystemGroup_Create_140344980(ModAppGroup* self)
{
    const char* ver = "2.0.0.1";
    SetPath_14047FA30(g_VerBuf_1634F4460, ver, 8);
    {
        char majorBuf[32];
        char* dst = majorBuf;
        for (const char* s = ver; *s; ++s)
        {
            if (*s != '.')
                *dst++ = *s;
        }
        *dst = '\0';
        g_Protocol_167106054 = ParseInt_1411ADD80(majorBuf);
    }
    SetPath_14047FA30(g_ModName_1634F4408, "Respawn", 8);

    LinkNode(g_RegList0_14D4EB6C0, g_N0_142871F68);
    LinkNode(g_RegList0_14D4EB6C0, g_N1_142870CF0);
    LinkNode(g_RegList0_14D4EB6C0, g_N2_142871E08);
    LinkNode(g_RegList0_14D4EB6C0, g_N3_1428712D8);
    LinkNode(g_RegList1_14D4EB6D8, g_N4_142870AA8);
    LinkNode(g_RegList1_14D4EB6D8, g_N5_142871328);
    LinkNode(g_RegList0_14D4EB6C0, g_N6_142871790);
    LinkNode(g_RegList0_14D4EB6C0, g_N7_1428722E8);

    LinkNode(g_RegList2_14D4EB6D0, g_A0_14286EA18);
    LinkNode(g_RegList3_14D415138, g_B0_141F037A8);
    LinkNode(g_RegList2_14D4EB6D0, g_A1_14286E958);
    LinkNode(g_RegList3_14D415138, g_B1_141F0B0B8);
    LinkNode(g_RegList2_14D4EB6D0, g_A2_142866808);
    LinkNode(g_RegList3_14D415138, g_B2_141746E28);
    LinkNode(g_RegList2_14D4EB6D0, g_A3_1428667A8);
    LinkNode(g_RegList3_14D415138, g_B3_1417446E8);
    LinkNode(g_RegList2_14D4EB6D0, g_A4_1428667C8);
    LinkNode(g_RegList3_14D415138, g_B4_141808AA8);
    LinkNode(g_RegList2_14D4EB6D0, g_A5_1428669E8);
    LinkNode(g_RegList3_14D415138, g_B5_141742D68);
    LinkNode(g_RegList2_14D4EB6D0, g_A6_142866A28);
    LinkNode(g_RegList3_14D415138, g_B6_141809148);
    LinkNode(g_RegList2_14D4EB6D0, g_A7_142866598);
    LinkNode(g_RegList3_14D415138, g_B7_1418085E8);
    LinkNode(g_RegList2_14D4EB6D0, g_A8_142866578);
    LinkNode(g_RegList3_14D415138, g_B8_1418084C8);
    LinkNode(g_RegList2_14D4EB6D0, g_A9_142866938);
    LinkNode(g_RegList3_14D415138, g_B9_141808EE8);
    LinkNode(g_RegList2_14D4EB6D0, g_A10_142866788);
    LinkNode(g_RegList3_14D415138, g_B10_1417467B8);
    LinkNode(g_RegList2_14D4EB6D0, g_A11_1428667E8);
    LinkNode(g_RegList3_14D415138, g_B11_141744148);
    LinkNode(g_RegList2_14D4EB6D0, g_A12_1428669C8);
    LinkNode(g_RegList3_14D415138, g_B12_141808308);
    LinkNode(g_RegList2_14D4EB6D0, g_A13_142866A08);
    LinkNode(g_RegList3_14D415138, g_B13_141744208);
    LinkNode(g_RegList2_14D4EB6D0, g_A14_142865B98);
    LinkNode(g_RegList3_14D415138, g_B14_14173ECC8);
    LinkNode(g_RegList2_14D4EB6D0, g_A15_1428663A8);
    LinkNode(g_RegList3_14D415138, g_B15_14173CF58);
    LinkNode(g_RegList2_14D4EB6D0, g_A16_142865D88);
    LinkNode(g_RegList3_14D415138, g_B16_14173EDE8);
    LinkNode(g_RegList2_14D4EB6D0, g_A17_142865BB8);
    LinkNode(g_RegList3_14D415138, g_B17_14173C718);

    LinkNode(g_RegList4_14D4EB6C8, g_C0_142870DA0);
    LinkNode(g_RegList4_14D4EB6C8, g_C1_142871DB8);
    LinkNode(g_RegList4_14D4EB6C8, g_C2_142871F48);
    LinkNode(g_RegList4_14D4EB6C8, g_C3_142870A88);
    LinkNode(g_RegList4_14D4EB6C8, g_C4_14287B708);

    using FnInit = void (*)(AppSystem*, void*, void*);
    using FnVoid = void (*)(AppSystem*);
    using FnSetCb = void (*)(AppSystem*, void*);
    using FnCheck = int (*)(CmdLine*, const char*);
    using FnGetCount = int (*)(SharedAppSystems*);
    using FnGetStr = const char* (*)(SharedAppSystems*, int);

    if (!self->isDedicated)
    {
        g_Clock_14B37C3C0 = &g_PhysicsData_141F10CA0;
        g_LeafPtr_14B37C508 = g_LeafIface_14173DAA8;
        reinterpret_cast<FnInit>(g_PhysicsData_141F10CA0.vtable[0])(&g_PhysicsData_141F10CA0, g_Factory_14B383530, g_ServerArg_141809DA0);
        if (g_MatSysExt_14D40B330)
            reinterpret_cast<FnSetCb>(g_MatSysExt_14D40B330->vtable[0x138 / 8])(g_MatSysExt_14D40B330, GetGlobalTime_1402D9C40);
    }

    CmdLine* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    if (reinterpret_cast<FnCheck>(cmd->vtable[0x58 / 8])(cmd, "-waitfordebugger"))
    {
        for (;;)
        {
            if (!g_WaitDebug_1696CC5B9)
            {
                g_WaitDebug_1696CC5B9 = 1;
                __imp_timeBeginPeriod_141296DE0(1);
            }
            __imp_Sleep_1412968F8(100);
        }
    }

    g_State_1634DE458 = 2;
    LoadGameInfo_140296350(nullptr);

    if (!g_ServerFactory_14B3800D8)
    {
        if (!self->isDedicated && g_Clock_14B37C3C0)
            reinterpret_cast<FnVoid>(g_Clock_14B37C3C0->vtable[1])(g_Clock_14B37C3C0);
        return false;
    }

    SharedAppSystems* clientApps = self->isDedicated ? nullptr : &g_ClientSharedApps_14173D2F8;
    SharedAppSystems* serverApps = static_cast<SharedAppSystems*>(g_ServerFactory_14B3800D8("VServerDllSharedAppSystems001", nullptr));
    if (!serverApps)
    {
        g_NoServerApps_14C1174DB = 1;
        return true;
    }

    {
        AppSystemList list;
        AppSystemPair pair;
        int serverCount = reinterpret_cast<FnGetCount>(serverApps->vtable[0])(serverApps);
        for (int i = 0; i < serverCount; ++i)
        {
            const char* mod = reinterpret_cast<FnGetStr>(serverApps->vtable[1])(serverApps, i);
            const char* iface = reinterpret_cast<FnGetStr>(serverApps->vtable[2])(serverApps, i);
            pair.moduleName = mod;
            pair.interfaceName = iface;
            AppendPair_1403455A0(&list, &pair);
        }

        if (!self->isDedicated)
        {
            int clientCount = reinterpret_cast<FnGetCount>(clientApps->vtable[0])(clientApps);
            for (int i = 0; i < clientCount; ++i)
            {
                const char* mod = reinterpret_cast<FnGetStr>(clientApps->vtable[1])(clientApps, i);
                const char* iface = reinterpret_cast<FnGetStr>(clientApps->vtable[2])(clientApps, i);
                if (!FindInterfaceVersion_140344FE0(clientApps, &list, mod, iface))
                {
                    pair.moduleName = mod;
                    pair.interfaceName = iface;
                    AppendPair_1403455A0(&list, &pair);
                }
            }
        }

        pair.moduleName = g_Empty_141324120;
        pair.interfaceName = g_Empty_141324120;
        AppendPair_1403455A0(&list, &pair);

        AppSystemPair* basePtr = list.mem.data;
        AppSystemPair* cur = basePtr;
        bool ok;
        for (;;)
        {
            if (cur->moduleName[0] == '\0')
            {
                ok = true;
                break;
            }
            int mod = LoadModule_1401B3710(self, cur->moduleName);
            if (!AddSystem_1401B3860(self, mod, cur->interfaceName))
            {
                ok = false;
                break;
            }
            ++cur;
        }
        list.flags = 0;
        if (list.mem.count >= 0)
        {
            MemAlloc* a = g_pMemAlloc_14D40B538;
            if (!a) { a = CreateMemAlloc_140462930(); g_pMemAlloc_14D40B538 = a; }
            using FnFree = void (*)(MemAlloc*, void*);
            reinterpret_cast<FnFree>(a->vtable[0x28 / 8])(a, basePtr);
            list.mem.data = nullptr;
            list.mem.alloc = 0;
        }
        return ok;
    }
}
}
