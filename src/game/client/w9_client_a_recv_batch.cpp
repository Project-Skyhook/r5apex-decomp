// @decomp-flags /GA
#include "tier0/platform.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace RecvBatch_W9ClientA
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
            m_pVarName = name;
            m_RecvType = 5;
            m_nElements = nelem;
            m_ElementStride = stride;
            m_nSize = size;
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
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_1405A7E90();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_1405DA880();
extern "C" void Proxy_140632750();
extern "C" void Proxy_14063D4A0();
extern "C" void Proxy_14063D500();
extern "C" void Proxy_140693D20();
extern "C" void Proxy_140744880();
extern "C" void Proxy_140744890();
extern "C" void Proxy_1407448C0();
extern "C" void Proxy_1407448E0();
extern "C" void Proxy_140744900();
extern "C" RecvTable g_RecvTable_141F12380;
extern "C" RecvTable g_RecvTable_141F12860;
extern "C" RecvTable g_RecvTable_141F12D40;
extern "C" RecvTable g_RecvTable_141F13700;
extern "C" RecvTable g_RecvTable_141F15E00;
extern "C" RecvTable g_RecvTable_141F167C0;
extern "C" RecvTable g_RecvTable_141F18500;
extern "C" RecvTable g_RecvTable_141F18EC0;
extern "C" RecvTable g_RecvTable_141F193A0;
extern "C" RecvTable g_RecvTable_141F19880;
extern "C" RecvTable g_RecvTable_141F1AB40;
extern "C" RecvTable g_RecvTable_141F1D5F0;
extern "C" RecvTable g_RecvTable_141F1DB70;
extern "C" RecvTable g_RecvTable_141F1E050;
extern "C" RecvTable g_RecvTable_141F1EAB0;
extern "C" RecvTable g_RecvTable_141F1F8B0;
extern "C" RecvTable g_RecvTable_141F21F60;
extern "C" RecvTable g_RecvTable_141F22440;
extern "C" RecvTable g_RecvTable_141F252D0;
extern "C" RecvTable g_RecvTable_141F269B0;
extern "C" RecvTable g_RecvTable_141F27050;
extern "C" RecvTable g_RecvTable_141F278B0;
extern "C" RecvTable g_RecvTable_141F28D30;
extern "C" RecvTable g_RecvTable_141F29AA0;
extern "C" RecvTable g_RecvTable_141F2AB20;
extern "C" RecvTable g_RecvTable_141F2B290;
extern "C" RecvTable g_RecvTable_141F2BE10;
extern "C" RecvTable g_RecvTable_141F303B0;
extern "C" RecvTable g_RecvTable_141F33950;
extern "C" RecvTable g_RecvTable_1422B56A0;
extern "C" RecvTable g_RecvTable_1422B72E0;
extern "C" RecvTable g_RecvTable_1422B77C0;
extern "C" RecvTable g_RecvTable_1422C3370;
extern "C" RecvTable g_RecvTable_1422C46F0;
extern "C" RecvTable g_RecvTable_1422C4BD0;
extern "C" RecvTable g_RecvTable_1422C5590;
extern "C" RecvTable g_RecvTable_1422C7040;
extern "C" RecvTable g_RecvTable_1422C7CF0;
extern "C" RecvTable g_RecvTable_1422CBFA0;
extern "C" RecvTable g_RecvTable_1422CD130;
extern "C" RecvTable g_RecvTable_1422CF170;
extern "C" RecvTable g_RecvTable_1422CF6D0;
extern "C" RecvTable g_RecvTable_1422D28B0;
extern "C" RecvTable g_RecvTable_1422D3650;
extern "C" RecvTable g_RecvTable_1422D7620;
extern "C" RecvTable g_RecvTable_14231EE70;
extern "C" RecvTable g_RecvTable_14231F350;
extern "C" s32 g_ClassSize_141F131FC;
extern "C" s32 g_ClassSize_141F13BBC;
extern "C" s32 g_ClassSize_141F162BC;
extern "C" s32 g_ClassSize_141F16C7C;
extern "C" s32 g_ClassSize_141F189BC;
extern "C" s32 g_ClassSize_141F1937C;
extern "C" s32 g_ClassSize_141F1985C;
extern "C" s32 g_ClassSize_141F19D3C;
extern "C" s32 g_ClassSize_141F1AFFC;
extern "C" s32 g_ClassSize_141F1DAAC;
extern "C" s32 g_ClassSize_141F1E02C;
extern "C" s32 g_ClassSize_141F1FD6C;
extern "C" s32 g_ClassSize_141F2241C;
extern "C" s32 g_ClassSize_141F228FC;
extern "C" s32 g_ClassSize_141F2578C;
extern "C" s32 g_ClassSize_141F2750C;
extern "C" s32 g_ClassSize_141F291EC;
extern "C" s32 g_ClassSize_141F29F5C;
extern "C" s32 g_ClassSize_141F2AFDC;
extern "C" s32 g_ClassSize_141F2B74C;
extern "C" s32 g_ClassSize_141F2C2CC;
extern "C" s32 g_ClassSize_141F33E0C;
extern "C" s32 g_ClassSize_1422B779C;
extern "C" s32 g_ClassSize_1422B7C7C;
extern "C" s32 g_ClassSize_1422C382C;
extern "C" s32 g_ClassSize_1422C508C;
extern "C" s32 g_ClassSize_1422C5A4C;
extern "C" s32 g_ClassSize_1422C74FC;
extern "C" s32 g_ClassSize_1422C81AC;
extern "C" s32 g_ClassSize_1422CD5EC;
extern "C" s32 g_ClassSize_1422CFB8C;
extern "C" s32 g_ClassSize_1422D2D6C;
extern "C" s32 g_ClassSize_1422D3B0C;
extern "C" s32 g_ClassSize_1422D7ADC;
} // namespace RecvBatch_W9ClientA

using namespace RecvBatch_W9ClientA;


// @decomp va=0x140691b90 symbol=ClientClassInit_140691B90 status=matched name=ClientClassInit<DT_PropSurvival> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140691B90()
{
    g_ClassSize_141F19D3C = 0x1340;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nSkin", 0, 0xe48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_skinMod", 0, 0xe4c, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_camoIndex", 0, 0xe54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nBody", 0, 0xe50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_visibilityFlags", 0, 0x3e8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fEffects", 0, 0x40, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fadeDist", 1, 0x804, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
        RecvProp("m_ammoInClip", 0, 0x1304, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_customScriptInt", 0, 0x1308, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_survivalProperty", 0, 0x130c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_weaponNameIndex", 0, 0x1310, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_modBitField", 0, 0x1314, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iSignifierName", 4, 0x518, 0x0, 0, 0, 0, 8, 1, 4294967295, 0, nullptr, Proxy_1405A7E90, nullptr),
        RecvProp("m_usableType", 0, 0x44, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usablePriority", 0, 0x8c8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableDistanceOverride", 1, 0x8cc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableFOV", 1, 0x8d0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usePromptSize", 1, 0x8d4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_realmsBitMask", 7, 0x9e8, 0x0, 8, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F19880, props + 1, 32, "DT_PropSurvival");
    return 1;
}




// @decomp va=0x140691260 symbol=ClientClassInit_140691260 status=matched name=ClientClassInit<DT_DynamicPropLightweight> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140691260()
{
    g_ClassSize_141F29F5C = 0x1340;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nSkin", 0, 0xe48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_skinMod", 0, 0xe4c, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_visibilityFlags", 0, 0x3e8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fEffects", 0, 0x40, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fadeDist", 1, 0x804, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F29AA0, props + 1, 18, "DT_DynamicPropLightweight");
    return 1;
}

// @decomp va=0x1405db100 symbol=ClientClassInit_1405DB100 status=matched name=ClientClassInit<DT_AI_BaseNPC> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1405DB100()
{
    g_ClassSize_1422B7C7C = 0x1a40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_AI_BaseNPC", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F1E050, nullptr, Proxy_1405A8010),
        RecvProp("m_iHealth", 0, 0x3e0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iMaxHealth", 0, 0x510, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_lifeState", 0, 0x730, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_inventory", 10, 0x16b0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F12380, nullptr, Proxy_1405A8010),
        RecvProp("m_fireteamSlotIndex", 0, 0x1880, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("statuseffectsdata_npc", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F269B0, nullptr, Proxy_1405A8010),
        RecvProp("m_title", 4, 0x1a11, 0x0, 0, 0, 0, 32, 1, 4294967295, 0, nullptr, Proxy_1405DA880, nullptr),
        RecvProp("m_aiSettingsIndex", 0, 0x1a34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_subclass", 0, 0x1a38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_aiSprinting", 0, 0x19ea, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_aiNetworkFlags", 0, 0x1a0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_isHologram", 0, 0x1a10, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_localOrigin", 2, 0x4, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 2, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_hGroundEntity", 0, 0x3dc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422B77C0, props + 1, 16, "DT_AI_BaseNPC");
    return 1;
}


// @decomp va=0x14063d650 symbol=ClientClassInit_14063D650 status=matched name=ClientClassInit<DT_MovieDisplay> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14063D650()
{
    g_ClassSize_141F2AFDC = 0xb80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_MovieDisplay", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_bEnabled", 0, 0xa00, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bLooping", 0, 0xa01, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_szMovieFilename", 4, 0xa03, 0x0, 0, 0, 0, 128, 1, 4294967295, 0, nullptr, Proxy_14063D4A0, nullptr),
        RecvProp("m_szGroupName", 4, 0xa83, 0x0, 0, 0, 0, 128, 1, 4294967295, 0, nullptr, Proxy_1405A7E30, nullptr),
        RecvProp("m_szExternalAudioFilename", 4, 0xb03, 0x0, 0, 0, 0, 64, 1, 4294967295, 0, nullptr, Proxy_14063D500, nullptr),
        RecvProp("m_bStretchToFill", 0, 0xb43, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bLetterbox", 0, 0xb44, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bPausesWithClient", 0, 0xb45, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bForcedSlave", 0, 0xb46, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bUseCustomUVs", 0, 0xb47, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_flUMin", 1, 0xb4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flUMax", 1, 0xb50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flVMin", 1, 0xb54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flVMax", 1, 0xb58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F2AB20, props + 1, 15, "DT_MovieDisplay");
    return 1;
}

// @decomp va=0x14063b110 symbol=ClientClassInit_14063B110 status=matched name=ClientClassInit<DT_FuncBrushLightweight> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14063B110()
{
    g_ClassSize_141F1E02C = 0xa80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentHitbox", 0, 0x7f4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_visibilityFlags", 0, 0x3e8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1DB70, props + 1, 15, "DT_FuncBrushLightweight");
    return 1;
}

// @decomp va=0x14062ba50 symbol=ClientClassInit_14062BA50 status=matched name=ClientClassInit<DT_ColorCorrection> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14062BA50()
{
    g_ClassSize_141F1985C = 0xb80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ColorCorrection", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_localOrigin", 2, 0xa00, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_hOwnerEntity", 0, 0x43c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_MinFalloff", 1, 0xa0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_MaxFalloff", 1, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flCurWeight", 1, 0xa20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flMaxWeight", 1, 0xa1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flFadeInDuration", 1, 0xa14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flFadeOutDuration", 1, 0xa18, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_netLookupFilename", 4, 0xa24, 0x0, 0, 0, 0, 260, 1, 4294967295, 0, nullptr, Proxy_1405A7E30, nullptr),
        RecvProp("m_bEnabled", 0, 0xb28, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bMaster", 0, 0xb29, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bClientSide", 0, 0xb2a, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bExclusive", 0, 0xb2b, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F193A0, props + 1, 14, "DT_ColorCorrection");
    return 1;
}

// @decomp va=0x1406cf310 symbol=ClientClassInit_1406CF310 status=matched name=ClientClassInit<DT_HardPointEntity> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406CF310()
{
    g_ClassSize_1422CFB8C = 0xa40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_localOrigin", 2, 0x4, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iTeamNum", 0, 0x3f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_state", 0, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_estimatedCaptureTime", 1, 0xa08, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_140744900, nullptr),
        RecvProp("m_progressRefPoint", 1, 0xa0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448E0, nullptr),
        RecvProp("m_teamMilitiaAICount", 0, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamIMCAICount", 0, 0xa14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamMilitiaPlayerCount", 0, 0xa18, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamIMCPlayerCount", 0, 0xa1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamMilitiaPlayerTitanCount", 0, 0xa20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamIMCPlayerTitanCount", 0, 0xa24, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_hardpointID", 0, 0xa28, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_terminal", 0, 0xa30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_minimapData", 10, 0x908, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231F350, nullptr, Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422CF6D0, props + 1, 14, "DT_HardPointEntity");
    return 1;
}



// @decomp va=0x1406d2a10 symbol=ClientClassInit_1406D2A10 status=matched name=ClientClassInit<DT_TEExplosion> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D2A10()
{
    g_ClassSize_1422C5A4C = 0x88;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEExplosion", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422C46F0, nullptr, Proxy_1405A8010),
        RecvProp("m_fScale", 1, 0x38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nFrameRate", 0, 0x3c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nFlags", 0, 0x40, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecNormal", 2, 0x44, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_chMaterialType", 0, 0x50, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_nRadius", 0, 0x54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nInnerRadius", 0, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nMagnitude", 0, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_impactEffectTableIndex", 0, 0x60, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_surfaceProp", 0, 0x64, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_owner", 0, 0x68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_victim", 0, 0x6c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C5590, props + 1, 13, "DT_TEExplosion");
    return 1;
}


// @decomp va=0x1406d1290 symbol=ClientClassInit_1406D1290 status=matched name=ClientClassInit<DT_TEBreakModel> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D1290()
{
    g_ClassSize_1422D2D6C = 0x70;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEBreakModel", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F1EAB0, nullptr, Proxy_1405A8010),
        RecvProp("m_vecOrigin", 2, 0x28, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.x", 1, 0x34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.y", 1, 0x38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.z", 1, 0x3c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecSize", 2, 0x40, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecVelocity", 2, 0x4c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nRandomization", 0, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nCount", 0, 0x60, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fTime", 1, 0x64, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nFlags", 0, 0x68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422D28B0, props + 1, 12, "DT_TEBreakModel");
    return 1;
}

// @decomp va=0x1405faec0 symbol=ClientClassInit_1405FAEC0 status=matched name=ClientClassInit<DT_BoneFollower> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1405FAEC0()
{
    g_ClassSize_141F13BBC = 0xa40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
        RecvProp("m_modelIndex", 0, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_boneIndex", 0, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_hOwnerEntity", 0, 0x43c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F13700, props + 1, 12, "DT_BoneFollower");
    return 1;
}

// @decomp va=0x140630b20 symbol=ClientClassInit_140630B20 status=matched name=ClientClassInit<DT_EnvWindShared> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140630B20()
{
    g_ClassSize_141F1FD6C = 0x178;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_iMinWind", 0, 0x10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iMaxWind", 0, 0x14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iMinGust", 0, 0x1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iMaxGust", 0, 0x20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flMinGustDelay", 1, 0x24, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flMaxGustDelay", 1, 0x28, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iGustDirChange", 0, 0x30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iWindSeed", 0, 0xc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iInitialWindDir", 0, 0x70, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flInitialWindSpeed", 1, 0x74, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flStartTime", 9, 0x8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_flGustDuration", 1, 0x2c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1F8B0, props + 1, 12, "DT_EnvWindShared");
    return 1;
}

// @decomp va=0x140647ee0 symbol=ClientClassInit_140647EE0 status=matched name=ClientClassInit<DT_PhysicsProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140647EE0()
{
    g_ClassSize_141F2750C = 0x1380;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_PhysicsProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F278B0, nullptr, Proxy_1405A8010),
        RecvProp("m_bAwake", 0, 0x1308, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_ignoresCollisionWithPlayers", 0, 0x1309, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_isRolling", 0, 0x130a, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_networkTableRollSoundId", 0, 0x130c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_spawnflags", 0, 0x94, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iPhysicsMode", 0, 0x1338, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fMass", 1, 0x133c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_collisionMins", 2, 0x1340, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_collisionMaxs", 2, 0x134c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F27050, props + 1, 10, "DT_PhysicsProp");
    return 1;
}

// @decomp va=0x1406d6830 symbol=ClientClassInit_1406D6830 status=matched name=ClientClassInit<DT_TEPhysicsProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D6830()
{
    g_ClassSize_1422C508C = 0x60;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEPhysicsProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F1EAB0, nullptr, Proxy_1405A8010),
        RecvProp("m_vecOrigin", 2, 0x28, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.x", 1, 0x34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.y", 1, 0x38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.z", 1, 0x3c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecVelocity", 2, 0x40, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nFlags", 0, 0x54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nSkin", 0, 0x50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nEffects", 0, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C4BD0, props + 1, 10, "DT_TEPhysicsProp");
    return 1;
}


// @decomp va=0x1406d3210 symbol=ClientClassInit_1406D3210 status=matched name=ClientClassInit<DT_TEShatterSurface> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D3210()
{
    g_ClassSize_1422D7ADC = 0x78;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEShatterSurface", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F1EAB0, nullptr, Proxy_1405A8010),
        RecvProp("m_vecOrigin", 2, 0x28, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecAngles", 2, 0x34, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecForce", 2, 0x40, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecForcePos", 2, 0x4c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flWidth", 1, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flHeight", 1, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flShardSize", 1, 0x60, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nSurfaceType", 0, 0x70, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422D7620, props + 1, 9, "DT_TEShatterSurface");
    return 1;
}

// @decomp va=0x14062f400 symbol=ClientClassInit_14062F400 status=matched name=ClientClassInit<DT_DynamicLight> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14062F400()
{
    g_ClassSize_141F1AFFC = 0xa40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_DynamicLight", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_Flags", 0, 0xa00, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_LightStyle", 0, 0xa01, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_Radius", 1, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Exponent", 0, 0xa08, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_InnerAngle", 1, 0xa0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_OuterAngle", 1, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_SpotRadius", 1, 0xa14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1AB40, props + 1, 8, "DT_DynamicLight");
    return 1;
}

// @decomp va=0x1406e1780 symbol=ClientClassInit_1406E1780 status=matched name=ClientClassInit<DT_VGuiScreen> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406E1780()
{
    g_ClassSize_1422D3B0C = 0xb00;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_VGuiScreen", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_flWidth", 1, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flHeight", 1, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fScreenFlags", 0, 0xa34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nPanelName", 0, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nAttachmentIndex", 0, 0xa2c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744880, nullptr),
        RecvProp("m_nOverlayMaterial", 0, 0xa30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_hPlayerOwner", 0, 0xab8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422D3650, props + 1, 8, "DT_VGuiScreen");
    return 1;
}

// @decomp va=0x140652320 symbol=ClientClassInit_140652320 status=matched name=ClientClassInit<DT_PortalNonLocalPlayerExclusive> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140652320()
{
    g_ClassSize_141F2578C = 0x41c0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_localOrigin", 3, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin.z", 1, 0x5c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_pusher", 0, 0x24, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_originRelativeToPusher", 2, 0x28, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F252D0, props + 1, 7, "DT_PortalNonLocalPlayerExclusive");
    return 1;
}


// @decomp va=0x1405e0ec0 symbol=ClientClassInit_1405E0EC0 status=matched name=ClientClassInit<DT_AmbientGeneric> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1405E0EC0()
{
    g_ClassSize_141F131FC = 0xa80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_AmbientGeneric", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_networkTableSoundID", 0, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedSegmentEndpointWorldSpace", 2, 0xa18, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_isEnabled", 0, 0xa04, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_hasPolylineSegments", 0, 0xa24, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_radius", 1, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F12D40, props + 1, 6, "DT_AmbientGeneric");
    return 1;
}

// @decomp va=0x1406487f0 symbol=ClientClassInit_1406487F0 status=matched name=ClientClassInit<DT_StatueProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406487F0()
{
    g_ClassSize_141F162BC = 0x13c0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_StatueProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F27050, nullptr, Proxy_1405A8010),
        RecvProp("m_hInitBaseAnimating", 0, 0x1380, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_bShatter", 0, 0x1384, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_nShatterFlags", 0, 0x1388, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vShatterPosition", 2, 0x138c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vShatterForce", 2, 0x1398, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F15E00, props + 1, 6, "DT_StatueProp");
    return 1;
}

// @decomp va=0x140690e30 symbol=ClientClassInit_140690E30 status=matched name=ClientClassInit<DT_DynamicProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140690E30()
{
    g_ClassSize_141F33E0C = 0x1340;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_DynamicProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F278B0, nullptr, Proxy_1405A8010),
        RecvProp("m_bUseHitboxesForRenderBox", 0, 0x1301, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bAnimateInStaticShadow", 0, 0x1302, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_wantsScopeHighlight", 0, 0x1303, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_lifeState", 0, 0x730, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_iTeamNum", 0, 0x3f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F33950, props + 1, 6, "DT_DynamicProp");
    return 1;
}

// @decomp va=0x14063fdf0 symbol=ClientClassInit_14063FDF0 status=matched name=ClientClassInit<DT_NPC_SentryTurret> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14063FDF0()
{
    g_ClassSize_141F1DAAC = 0x1a80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_NPC_SentryTurret", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422B77C0, nullptr, Proxy_1405A8010),
        RecvProp("m_turretState", 0, 0x1a40, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_killCount", 0, 0x1a44, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_titanKillCount", 0, 0x1a48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_eyeAttach", 0, 0x1a4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_controlPanel", 0, 0x1a50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1D5F0, props + 1, 6, "DT_NPC_SentryTurret");
    return 1;
}


// @decomp va=0x1406def30 symbol=ClientClassInit_1406DEF30 status=matched name=ClientClassInit<DT_VehicleNonDriverExclusive> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406DEF30()
{
    g_ClassSize_1422CD5EC = 0x13c0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_localOrigin", 3, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin.z", 1, 0x5c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422CD130, props + 1, 5, "DT_VehicleNonDriverExclusive");
    return 1;
}

// @decomp va=0x1406d07d0 symbol=ClientClassInit_1406D07D0 status=matched name=ClientClassInit<DT_TEBeamEntPoint> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D07D0()
{
    g_ClassSize_1422C382C = 0x88;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEBeamEntPoint", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422CF170, nullptr, Proxy_1405A8010),
        RecvProp("m_nStartEntity", 0, 0x68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nEndEntity", 0, 0x6c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecStartPoint", 2, 0x70, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecEndPoint", 2, 0x7c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C3370, props + 1, 5, "DT_TEBeamEntPoint");
    return 1;
}
