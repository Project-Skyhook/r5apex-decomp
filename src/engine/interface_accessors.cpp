#include "tier0/platform.h"
extern "C" byte g_EngineFlags_14172E0F8;

// @decomp va=0x1401e3cd0 size=8 symbol=EnableEngineFlag status=cleaned
extern "C" DECOMP_NOINLINE void EnableEngineFlag()
{
    g_EngineFlags_14172E0F8 |= 1;
}

// @decomp va=0x1401e3ce0 size=8 symbol=DisableEngineFlag status=cleaned
extern "C" DECOMP_NOINLINE void DisableEngineFlag()
{
    g_EngineFlags_14172E0F8 &= ~1;
}

extern "C" void* g_DebugOverlay_141730050;

// @decomp va=0x140209840 size=8 symbol=GetDebugOverlayInstance status=cleaned
extern "C" DECOMP_NOINLINE void* GetDebugOverlayInstance()
{
    return &g_DebugOverlay_141730050;
}

extern "C" void* g_OverlayInterface_141730058;

// @decomp va=0x140209850 size=8 symbol=GetOverlayInterfaceInstance status=cleaned
extern "C" DECOMP_NOINLINE void* GetOverlayInterfaceInstance()
{
    return &g_OverlayInterface_141730058;
}

extern "C" void* g_UniformRandomStream_141731C48;

// @decomp va=0x14027aae0 size=8 symbol=GetUniformRandomStreamInstance status=cleaned
extern "C" DECOMP_NOINLINE void* GetUniformRandomStreamInstance()
{
    return &g_UniformRandomStream_141731C48;
}

extern "C" void* g_RenderView_141731928;

// @decomp va=0x140286a50 size=8 symbol=GetRenderViewInstance status=cleaned
extern "C" DECOMP_NOINLINE void* GetRenderViewInstance()
{
    return &g_RenderView_141731928;
}

// @decomp va=0x1402179c0 size=8 symbol=GetStringPropTypeName status=cleaned
extern "C" DECOMP_NOINLINE const char* GetStringPropTypeName()
{
    return "DPT_String";
}

// @decomp va=0x140281dd0 size=8 symbol=GetTreeViewClassName status=cleaned
extern "C" DECOMP_NOINLINE const char* GetTreeViewClassName()
{
    return "TreeView";
}

extern "C" byte g_EngineRequest_14B37CA39;

// @decomp va=0x140230170 size=8 symbol=SetEngineRequest status=cleaned
extern "C" DECOMP_NOINLINE void SetEngineRequest()
{
    g_EngineRequest_14B37CA39 = 1;
}

extern "C" byte g_ViewRequest_141716E13;

// @decomp va=0x140286a60 size=8 symbol=SetViewRequest status=cleaned
extern "C" DECOMP_NOINLINE void SetViewRequest()
{
    g_ViewRequest_141716E13 = 1;
}

namespace
{
struct DictionaryEntryKey { byte pad[0x28]; u32 key; };
struct RenderViewFlags { byte pad[0x114]; unsigned flags; };
}

// @decomp va=0x14025c050 size=10 symbol=DictionaryKeyLess status=cleaned
extern "C" DECOMP_NOINLINE bool DictionaryKeyLess(const DictionaryEntryKey* a, const DictionaryEntryKey* b)
{
    return a->key < b->key;
}

// @decomp va=0x140286a40 size=12 symbol=CVRenderView_vfunc_26 status=cleaned
extern "C" DECOMP_NOINLINE bool CVRenderView_vfunc_26(void*, const RenderViewFlags* view)
{
    return (view->flags & 16) != 0;
}

extern "C" void* g_LeafInterface_14173DAA8;

// @decomp va=0x1405b4a50 size=8 symbol=GetLeafInterfaceInstance status=cleaned
extern "C" DECOMP_NOINLINE void* GetLeafInterfaceInstance()
{
    return &g_LeafInterface_14173DAA8;
}

namespace
{
struct LeafRecord { byte data[16]; };
struct ClientLeafSystem { byte pad[0x12adcc]; int count; };
}

extern "C" u16* g_LeafIndices_16434FF28;
extern "C" LeafRecord g_LeafRecords_164352B60[];

// @decomp va=0x1405a8930 size=11 symbol=CClientLeafSystem_ResetCount status=cleaned
extern "C" DECOMP_NOINLINE void CClientLeafSystem_ResetCount(ClientLeafSystem* self)
{
    self->count = 0;
}

// @decomp va=0x1405a8940 size=15 symbol=GetLeafIndexAddress status=cleaned
extern "C" DECOMP_NOINLINE u16* GetLeafIndexAddress(int index)
{
    return g_LeafIndices_16434FF28 + index;
}

// @decomp va=0x1405a8950 size=18 symbol=GetLeafRecord status=cleaned
extern "C" DECOMP_NOINLINE LeafRecord* GetLeafRecord(u16 index)
{
    return &g_LeafRecords_164352B60[index];
}
