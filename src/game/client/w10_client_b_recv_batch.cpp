// @decomp-flags /GA
#include "tier0/platform.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace ClientScriptedRecvTables
{
struct RecvTable;
using RecvVarProxyFn = void (*)();

struct RecvProp
{
    s32             m_RecvType;         // +0x00
    s32             m_Offset;           // +0x04
    s32             m_nFlags;           // +0x08
    s32             m_nSize;            // +0x0c
    s32             m_nExtra10;         // +0x10
    s32             m_nBits;            // +0x14
    s32             m_nStringBufSize;   // +0x18
    s32             m_pad1c;            // +0x1c
    RecvTable*      m_pDataTable;       // +0x20
    const char*     m_pVarName;         // +0x28
    u8              m_pad30[0x10];      // +0x30
    RecvProp*       m_pArrayProp;       // +0x40
    RecvVarProxyFn  m_ProxyFn;          // +0x48
    RecvVarProxyFn  m_DataTableProxyFn; // +0x50
    s32             m_ElementStride;    // +0x58
    s32             m_nElements;        // +0x5c
    s32             m_nArrayStride;     // +0x60
    s32             m_pad64;            // +0x64

    FORCEINLINE void InitZero()
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
    }

    FORCEINLINE RecvProp(const char* name)
    {
        InitZero();
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }

    FORCEINLINE RecvProp(const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy)
    {
        if (type == 5)
        {
            Clear_14119FFD0(this, 0, 0x68);
            m_RecvType = 5;
            m_nElements = nelem;
            m_ElementStride = stride;
            m_nSize = size;
            m_pVarName = name;
            m_pArrayProp = nullptr;
            return;
        }
        InitZero();
        if (type == 10)
        {
            m_Offset = offset;
            m_nFlags = flags;
            m_pVarName = name;
            m_RecvType = 10;
            m_nBits = bits;
            m_pDataTable = table;
            m_DataTableProxyFn = dtProxy;
            return;
        }
        if (type == 4)
        {
            m_pVarName = name;
            m_Offset = offset;
            m_nFlags = flags;
            m_RecvType = 4;
            m_nBits = bits;
            m_nStringBufSize = strbuf;
            m_ProxyFn = proxy;
            return;
        }
        if (type == 1 || type == 2 || type == 3 || type == 5 || type == 6 || type == 9)
        {
            m_pVarName = name;
            m_nFlags = flags;
            m_nSize = size;
            m_Offset = offset;
            m_RecvType = type;
            m_nBits = bits;
            if (strbuf) m_nStringBufSize = strbuf;
            if (nelem != 1) m_nElements = nelem;
            if (arrStride) m_nArrayStride = arrStride;
            m_ProxyFn = proxy;
            return;
        }
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        if (strbuf) m_nStringBufSize = strbuf;
        if (nelem != 1) m_nElements = nelem;
        if (arrStride) m_nArrayStride = arrStride;
        m_ProxyFn = proxy;
    }
};

static_assert(sizeof(RecvProp) == 0x68, "RecvProp must be 0x68 bytes");

extern "C" void InitRecvTable_1405A7AA0(RecvTable* pTable, RecvProp* pProps, s32 nProps, const char* pName);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A7E20();
extern "C" void Proxy_1405A7E90();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_14060A180();
extern "C" void Proxy_14060A370();
extern "C" void Proxy_140744890();
extern "C" void Proxy_14089A5F0();
extern "C" RecvTable g_RecvTable_141F18500;
extern "C" RecvTable g_RecvTable_141F303B0;
extern "C" RecvTable g_RecvTable_1422B56A0;
extern "C" RecvTable g_RecvTable_1422CEA50;
extern "C" RecvTable g_RecvTable_14231E510;
extern "C" RecvTable g_RecvTable_14231EE70;
extern "C" RecvTable g_RecvTable_1423205D0;
extern "C" RecvTable g_RecvTable_142320AB0;
extern "C" RecvTable g_RecvTable_142320F90;
extern "C" RecvTable g_RecvTable_142321950;
extern "C" RecvTable g_RecvTable_142321E30;
extern "C" RecvTable g_RecvTable_142322310;
extern "C" RecvTable g_RecvTable_1423227F0;
extern "C" RecvTable g_RecvTable_142322E00;
extern "C" RecvTable g_RecvTable_142323470;
extern "C" RecvTable g_RecvTable_1423245C0;
extern "C" RecvTable g_RecvTable_142325480;
extern "C" RecvTable g_RecvTable_142327E10;
extern "C" RecvTable g_RecvTable_142328640;
extern "C" RecvTable g_RecvTable_142328D50;
extern "C" RecvTable g_RecvTable_1423292D0;
extern "C" RecvTable g_RecvTable_14232CA80;
extern "C" s32 g_ClassSize_14231E9CC;
extern "C" s32 g_ClassSize_142320A8C;
extern "C" s32 g_ClassSize_142320F6C;
extern "C" s32 g_ClassSize_14232144C;
extern "C" s32 g_ClassSize_142321E0C;
extern "C" s32 g_ClassSize_1423222EC;
extern "C" s32 g_ClassSize_1423227CC;
extern "C" s32 g_ClassSize_142322CAC;
extern "C" s32 g_ClassSize_1423232BC;
extern "C" s32 g_ClassSize_142324A7C;
extern "C" s32 g_ClassSize_14232593C;
extern "C" s32 g_ClassSize_1423282CC;
extern "C" s32 g_ClassSize_142328AFC;
extern "C" s32 g_ClassSize_14232920C;
extern "C" s32 g_ClassSize_14232978C;
extern "C" s32 g_ClassSize_14232CF3C;
} // namespace ClientScriptedRecvTables

using namespace ClientScriptedRecvTables;

// @decomp va=0x140897360 symbol=ClientClassInit_140897360 status=cleaned name=ClientClassInit<DT_ScriptMoverTrainNode> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140897360()
{
    g_ClassSize_1423222EC = 0x1040;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_firstChildEntityLink", 0, 0x9e0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_firstParentEntityLink", 0, 0x9e4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_scriptNameIndex", 0, 0x628, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_14060A180, nullptr),
        RecvProp("m_numSmoothPoints", 0, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_trainNodeMakeSmoothPointsParity", 0, 0xa04, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_tangentType", 0, 0xa08, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_perfectCircularRotation", 0, 0xa0c, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142321E30, props + 1, 11, "DT_ScriptMoverTrainNode");
    return 1;
}

// @decomp va=0x140886c20 symbol=ClientClassInit_140886C20 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_GLOBAL> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140886C20()
{
    g_ClassSize_142328AFC = 0xd80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_GLOBAL", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 16, 0, 0, 0, 16, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc50, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 64, 0, 0, 0, 32, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xcb0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 96, 0, 0, 0, 24, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xd10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 64, 0, 0, 0, 16, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142328640, props + 1, 11, "DT_ScriptNetData_SNDC_GLOBAL");
    return 1;
}

// @decomp va=0x1408872b0 symbol=ClientClassInit_1408872B0 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_PLAYER_GLOBAL> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1408872B0()
{
    g_ClassSize_14232593C = 0xd00;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_PLAYER_GLOBAL", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 8, 0, 0, 0, 8, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc48, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 64, 0, 0, 0, 32, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc88, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 48, 0, 0, 0, 12, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xcb8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xcd8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 16, 0, 0, 0, 4, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142325480, props + 1, 11, "DT_ScriptNetData_SNDC_PLAYER_GLOBAL");
    return 1;
}

// @decomp va=0x1408878c0 symbol=ClientClassInit_1408878C0 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1408878C0()
{
    g_ClassSize_142324A7C = 0xd00;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 16, 0, 0, 0, 16, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc50, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 64, 0, 0, 0, 32, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xcb0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xcd0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1423245C0, props + 1, 11, "DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE");
    return 1;
}

// @decomp va=0x140887f40 symbol=ClientClassInit_140887F40 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_TITAN_SOUL> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140887F40()
{
    g_ClassSize_14232920C = 0xcc0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_TITAN_SOUL", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 8, 0, 0, 0, 8, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc48, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 32, 0, 0, 0, 16, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 8, 0, 0, 0, 2, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xc70, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xc90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 16, 0, 0, 0, 4, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142328D50, props + 1, 11, "DT_ScriptNetData_SNDC_TITAN_SOUL");
    return 1;
}

// @decomp va=0x1408885d0 symbol=ClientClassInit_1408885D0 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_DEATH_BOX> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1408885D0()
{
    g_ClassSize_142320F6C = 0xc80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_DEATH_BOX", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 2, 0, 0, 0, 2, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc42, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 32, 0, 0, 0, 16, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc64, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 4, 0, 0, 0, 1, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xc68, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 4, 0, 0, 0, 1, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xc6c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 4, 0, 0, 0, 1, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142320AB0, props + 1, 11, "DT_ScriptNetData_SNDC_DEATH_BOX");
    return 1;
}

// @decomp va=0x1408a4850 symbol=ClientClassInit_1408A4850 status=cleaned name=ClientClassInit<DT_TriggerPointGravity> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1408A4850()
{
    g_ClassSize_1423232BC = 0xac0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TriggerPointGravity", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422CEA50, nullptr, Proxy_1405A8010),
        RecvProp("m_pullOuterRadius", 1, 0xa80, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_pullInnerRadius", 1, 0xa84, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_reduceSpeedOuterRadius", 1, 0xa88, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_reduceSpeedInnerRadius", 1, 0xa8c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_pullAccel", 1, 0xa90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_pullSpeed", 1, 0xa94, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142322E00, props + 1, 7, "DT_TriggerPointGravity");
    return 1;
}

// @decomp va=0x140897da0 symbol=ClientClassInit_140897DA0 status=cleaned name=ClientClassInit<DT_SequenceTransitionerLayer> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140897DA0()
{
    g_ClassSize_1423227CC = 0x38;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_sequenceTransitionerLayerActive", 0, 0x18, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_sequenceTransitionerLayerStartCycle", 8, 0x1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_sequenceTransitionerLayerSequence", 0, 0x20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_sequenceTransitionerLayerPlaybackRate", 1, 0x28, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_sequenceTransitionerLayerStartTime", 9, 0x2c, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_sequenceTransitionerLayerFadeOutDuration", 8, 0x30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142322310, props + 1, 6, "DT_SequenceTransitionerLayer");
    return 1;
}

// @decomp va=0x14088e340 symbol=ClientClassInit_14088E340 status=cleaned name=ClientClassInit<DT_ScriptMover> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14088E340()
{
    g_ClassSize_14232144C = 0x1540;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptMover", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F18500, nullptr, Proxy_1405A8010),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 2, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecVelocity", 2, 0x41c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecAngVelocity", 2, 0x128, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentHitbox", 0, 0x7f4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142320F90, props + 1, 6, "DT_ScriptMover");
    return 1;
}

// @decomp va=0x140895bc0 symbol=ClientClassInit_140895BC0 status=cleaned name=ClientClassInit<DT_DoorMover> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140895BC0()
{
    g_ClassSize_142321E0C = 0x1580;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecVelocity", 2, 0x41c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecAngVelocity", 2, 0x128, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentHitbox", 0, 0x7f4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fadeDist", 1, 0x804, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fEffects", 0, 0x40, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableType", 0, 0x44, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usablePriority", 0, 0x8c8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableDistanceOverride", 1, 0x8cc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableFOV", 1, 0x8d0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usePromptSize", 1, 0x8d4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_holdUsePrompt", 4, 0x6b0, 0x0, 0, 0, 0, 8, 1, 4294967295, 0, nullptr, Proxy_1405A7E90, nullptr),
        RecvProp("m_pressUsePrompt", 4, 0x6b8, 0x0, 0, 0, 0, 8, 1, 4294967295, 0, nullptr, Proxy_1405A7E90, nullptr),
        RecvProp("m_scriptNameIndex", 0, 0x628, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_14060A180, nullptr),
        RecvProp("m_iSignifierName", 4, 0x518, 0x0, 0, 0, 0, 8, 1, 4294967295, 0, nullptr, Proxy_1405A7E90, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
        RecvProp("m_doorFlags", 0, 0x1540, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142321950, props + 1, 28, "DT_DoorMover");
    return 1;
}

