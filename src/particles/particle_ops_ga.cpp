// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from particle_ops_ga.cpp ---
namespace ag_u0 {
// ConVarRef check for sv_single_core_dedi.

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    f32 number;
    s32 value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;
extern "C" ConVar* g_pOtherCVar_142373E98;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};
}

// @decomp va=0x140b3d3e0 symbol=IsSingleCoreDedi_140B3D3E0 status=cleaned name=IsSingleCoreDedi subsys=particles
extern "C" DECOMP_NOINLINE bool IsSingleCoreDedi_140B3D3E0()
{
    static ConVarRef sv_single_core_dedi("sv_single_core_dedi");
    return sv_single_core_dedi.variable->value == 0 && g_pOtherCVar_142373E98->value != 0;
}
} // namespace ag_u0

// --- Merged from particle_ops_ga_2.cpp ---
namespace ag_u1 {
// Thread-safe spatial query wrapper acquiring TLS depth lock and entity mutex.

struct SpatialSlot
{
    u8 pad_00[0x18648];
    u8 m_bDepth;            // +0x18648
};

extern "C" u8 g_SpatialBase_14234C4A0[];
extern "C" u8 g_SpatialLock_142364AE0;
extern "C" void** g_pEntMutexes_14D4EB6E8;

extern "C" void (*g_pfnAcquireSpatial_141296840)(void* lock);
extern "C" void (*g_pfnReleaseSpatial_141296848)(void* lock);
extern "C" void (*g_pfnAcquireEntLock_1412969C0)(void* mutex);
extern "C" void (*g_pfnReleaseEntLock_1412969B0)(void* mutex);

extern "C" __declspec(thread) u32 g_tlsDepthOffset;

struct EntWithDirtyIdx
{
    u8 pad_00[0x58];
    s16 m_nDirtyIdx;        // +0x58
};

struct QueryOwner
{
    u8 pad_00[0x08];
    EntWithDirtyIdx* m_pEnt; // +0x08
};

extern "C" void QueryOwner_ComputeBounds_140B74C30(QueryOwner* self, void* outMin, void* outMax);

struct ScopedSpatialLock
{
    FORCEINLINE ScopedSpatialLock()
    {
        SpatialSlot* slot = reinterpret_cast<SpatialSlot*>(g_SpatialBase_14234C4A0 + g_tlsDepthOffset);
        if (slot->m_bDepth == 0)
            g_pfnAcquireSpatial_141296840(&g_SpatialLock_142364AE0);
        slot->m_bDepth += 2;
    }

    FORCEINLINE ~ScopedSpatialLock()
    {
        SpatialSlot* slot = reinterpret_cast<SpatialSlot*>(g_SpatialBase_14234C4A0 + g_tlsDepthOffset);
        slot->m_bDepth -= 2;
        if (slot->m_bDepth == 0)
            g_pfnReleaseSpatial_141296848(&g_SpatialLock_142364AE0);
    }
};

static FORCEINLINE void* GetEntMutex(EntWithDirtyIdx* ent)
{
    s16 idx = ent->m_nDirtyIdx;
    return g_pEntMutexes_14D4EB6E8[(idx != -1) ? idx : 0];
}

// @decomp va=0x140b74a20 symbol=QueryOwner_GetBoundsLocked_140B74A20 status=cleaned name=QueryOwner_GetBoundsLocked subsys=particles
extern "C" DECOMP_NOINLINE void QueryOwner_GetBoundsLocked_140B74A20(QueryOwner* self, void* outMin, void* outMax)
{
    ScopedSpatialLock lock;
    g_pfnAcquireEntLock_1412969C0(GetEntMutex(self->m_pEnt));
    QueryOwner_ComputeBounds_140B74C30(self, outMin, outMax);
    g_pfnReleaseEntLock_1412969B0(GetEntMutex(self->m_pEnt));
}
} // namespace ag_u1
