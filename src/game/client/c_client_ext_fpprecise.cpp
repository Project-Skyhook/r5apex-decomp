// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/datatable_types.h"
#include <cmath>
#include <intrin.h>

// --- Merged from ce5_datatable_search_large.cpp ---
namespace src_u0 {
// Squirrel bindings for DataTable cell access and column queries.


struct SQObjDT
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        s64 m_iVal;
        f32 m_fVal;
        const char* m_pszVal;
        struct
        {
            u8 _pad[0x40];
            char m_szData[1];
        }* m_pString;
    };
};

struct SQSharedStateDT
{
    u8 _pad00[0x4428];
    void* m_pErrorContext;
    s32 m_nAllocBucket;
    u32 _pad4434;
    s32 m_nErrorFlag;
};

struct HSQUIRRELVM_DT
{
    u8 _pad00[0x58];
    SQObjDT* m_pStackBase;
    SQSharedStateDT* m_pSharedState;
};

struct DataTableColDT
{
    u8 _pad00[0x08];
    s32 m_nType;   // +0x08
    s32 m_nOffset; // +0x0c
};

struct DataTableDT
{
    u32 m_nColumnCount;       // +0x00
    s32 m_nRowCount;          // +0x04
    DataTableColDT* m_pCols;  // +0x08
    u8* m_pRowData;           // +0x10
    u8 _pad18[0x08];
    s32 m_nRowStride;         // +0x20
};

extern "C" {

void* DataTable_GetCellPtr_140b75810(HSQUIRRELVM_DT* v, s32 expectedType, s32 altType);
DataTableDT* DataTable_GetFromSQ_1407f1b40(HSQUIRRELVM_DT* v);
s32 DataTable_FindStringRow_140841f60(DataTableDT* pTable, s32 colIdx, const char* pszVal);
void ScriptError_1408ddb70(const char* pszFmt, ...);
void SQ_ThrowVMError_141055b50(void* pErrCtx, HSQUIRRELVM_DT* v);
void sq_pushbool_141061cd0(HSQUIRRELVM_DT* v, u32 bVal);
void sq_pushinteger_141061c70(HSQUIRRELVM_DT* v, s32 nVal);
void sq_pushfloat_141061da0(HSQUIRRELVM_DT* v, f32 flVal);
void sq_pushvector_141061d30(HSQUIRRELVM_DT* v, const void* pVec);
void sq_pushstring_141061a50(HSQUIRRELVM_DT* v, const char* pszStr, s32 nLen);
void sq_pushasset_141061b50(HSQUIRRELVM_DT* v, const char* pszStr, s32 nLen);
}

static FORCEINLINE s32 FinishDT(HSQUIRRELVM_DT* v, s32 nRet)
{
    SQSharedStateDT* pSS = v->m_pSharedState;
    if (pSS->m_nErrorFlag == 0)
        return nRet;
    SQ_ThrowVMError_141055b50(pSS->m_pErrorContext, v);
    return -1;
}

static FORCEINLINE s32 ReadIntArg(const SQObjDT* pArg)
{
    return (pArg->m_nType == 0x5000002) ? static_cast<s32>(pArg->m_iVal) : static_cast<s32>(pArg->m_fVal);
}

static FORCEINLINE f32 ReadFloatArg(const SQObjDT* pArg)
{
    return (pArg->m_nType == 0x5000004) ? pArg->m_fVal : static_cast<f32>(static_cast<s32>(pArg->m_iVal));
}

static FORCEINLINE DataTableDT* GetCheckedTableAndCol(HSQUIRRELVM_DT* v, u32* pOutCol, SQObjDT** pOutArgs)
{
    DataTableDT* pTable = DataTable_GetFromSQ_1407f1b40(v);
    if (!pTable)
        return nullptr;
    SQObjDT* args = v->m_pStackBase;
    u32 col = static_cast<u32>(ReadIntArg(&args[2]));
    if (col >= pTable->m_nColumnCount)
    {
        ScriptError_1408ddb70("Column index %d is past the end of the data table (%d columns)", col, pTable->m_nColumnCount);
        return nullptr;
    }
    *pOutCol = col;
    *pOutArgs = args;
    return pTable;
}

static FORCEINLINE s32 SearchBoolCol(DataTableDT* pTable, DataTableColDT* pCols, s32 col, bool needle)
{
    const u8* pCur = pTable->m_pRowData + pCols[col].m_nOffset;
    s32 rowCount = pTable->m_nRowCount;
    for (s32 i = 0; i < rowCount; ++i)
    {
        if (*reinterpret_cast<const bool*>(pCur) == needle)
            return i;
        pCur += pTable->m_nRowStride;
    }
    return -1;
}

template <typename Pred>
static FORCEINLINE s32 SearchIntCol(DataTableDT* pTable, DataTableColDT* pCols, s32 col, Pred pred)
{
    const u8* pCur = pTable->m_pRowData + pCols[col].m_nOffset;
    s32 rowCount = pTable->m_nRowCount;
    for (s32 i = 0; i < rowCount; ++i)
    {
        if (pred(*reinterpret_cast<const s32*>(pCur)))
            return i;
        pCur += pTable->m_nRowStride;
    }
    return -1;
}

template <typename Pred>
static FORCEINLINE s32 SearchFloatCol(DataTableDT* pTable, DataTableColDT* pCols, s32 col, Pred pred)
{
    const u8* pCur = pTable->m_pRowData + pCols[col].m_nOffset;
    s32 rowCount = pTable->m_nRowCount;
    for (s32 i = 0; i < rowCount; ++i)
    {
        if (pred(*reinterpret_cast<const f32*>(pCur)))
            return i;
        pCur += pTable->m_nRowStride;
    }
    return -1;
}

// @decomp va=0x140842320 symbol=SQ_ClientDataTable_FindRowBool status=cleaned name=SQ_ClientDataTable_FindRowBool subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowBool(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 0 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[0]);
            nRet = -1;
        }
        else
        {
            bool needle = (static_cast<s32>(v->m_pStackBase[3].m_iVal) != 0);
            sq_pushinteger_141061c70(v, SearchBoolCol(pTable, pCols, col, needle));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842420 symbol=SQ_ClientDataTable_FindRowIntEq status=cleaned name=SQ_ClientDataTable_FindRowIntEq subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowIntEq(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 1 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[1]);
            nRet = -1;
        }
        else
        {
            s32 needle = ReadIntArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchIntCol(pTable, pCols, col, [needle](s32 x) { return x == needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842530 symbol=SQ_ClientDataTable_FindRowIntLE status=cleaned name=SQ_ClientDataTable_FindRowIntLE subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowIntLE(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 1 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[1]);
            nRet = -1;
        }
        else
        {
            s32 needle = ReadIntArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchIntCol(pTable, pCols, col, [needle](s32 x) { return x <= needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842640 symbol=SQ_ClientDataTable_FindRowIntGE status=cleaned name=SQ_ClientDataTable_FindRowIntGE subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowIntGE(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 1 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[1]);
            nRet = -1;
        }
        else
        {
            s32 needle = ReadIntArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchIntCol(pTable, pCols, col, [needle](s32 x) { return x >= needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842750 symbol=SQ_ClientDataTable_FindRowFloatEq status=cleaned name=SQ_ClientDataTable_FindRowFloatEq subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowFloatEq(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 2 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[2]);
            nRet = -1;
        }
        else
        {
            f32 needle = ReadFloatArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchFloatCol(pTable, pCols, col, [needle](f32 x) { return x == needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842870 symbol=SQ_ClientDataTable_FindRowFloatLE status=cleaned name=SQ_ClientDataTable_FindRowFloatLE subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowFloatLE(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 2 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[2]);
            nRet = -1;
        }
        else
        {
            f32 needle = ReadFloatArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchFloatCol(pTable, pCols, col, [needle](f32 x) { return x <= needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842980 symbol=SQ_ClientDataTable_FindRowFloatGE status=cleaned name=SQ_ClientDataTable_FindRowFloatGE subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowFloatGE(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 2 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[2]);
            nRet = -1;
        }
        else
        {
            f32 needle = ReadFloatArg(&args[3]);
            sq_pushinteger_141061c70(v, SearchFloatCol(pTable, pCols, col, [needle](f32 x) { return x >= needle; }));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

static FORCEINLINE s32 SearchVecCol(DataTableDT* pTable, DataTableColDT* pCols, s32 col, const f32* pTarget)
{
    const u8* pCur = pTable->m_pRowData + pCols[col].m_nOffset;
    s32 rowCount = pTable->m_nRowCount;
    for (s32 i = 0; i < rowCount; ++i)
    {
        const f32* pVec = *reinterpret_cast<const f32* const*>(pCur);
        if (pVec[0] == pTarget[0] && pVec[1] == pTarget[1] && pVec[2] == pTarget[2])
            return i;
        pCur += pTable->m_nRowStride;
    }
    return -1;
}

// @decomp va=0x140842a90 symbol=SQ_ClientDataTable_FindRowVectorEq status=cleaned name=SQ_ClientDataTable_FindRowVectorEq subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowVectorEq(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        DataTableColDT* pCols = pTable->m_pCols;
        s32 colType = pCols[col].m_nType;
        if (colType != 3 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[3]);
            nRet = -1;
        }
        else
        {
            sq_pushinteger_141061c70(v, SearchVecCol(pTable, pCols, col, reinterpret_cast<const f32*>(&args[3].m_nPad)));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842bb0 symbol=SQ_ClientDataTable_FindRowString status=cleaned name=SQ_ClientDataTable_FindRowString subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowString(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        s32 colType = pTable->m_pCols[col].m_nType;
        if (colType != 4 && colType != -1)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[4]);
            nRet = -1;
        }
        else
        {
            sq_pushinteger_141061c70(v, DataTable_FindStringRow_140841f60(pTable, col, args[3].m_pString->m_szData));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}

// @decomp va=0x140842c80 symbol=SQ_ClientDataTable_FindRowAsset status=cleaned name=SQ_ClientDataTable_FindRowAsset subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientDataTable_FindRowAsset(HSQUIRRELVM_DT* v)
{
    u32 col;
    SQObjDT* args;
    DataTableDT* pTable = GetCheckedTableAndCol(v, &col, &args);
    s32 nRet;
    if (!pTable)
    {
        nRet = -1;
    }
    else
    {
        s32 colType = pTable->m_pCols[col].m_nType;
        if (colType != 5 && colType != 6)
        {
            ScriptError_1408ddb70(
                "Column index %d is type \"%s\"; can't search for requested type \"%s\"",
                col, g_DataTableTypeNames_14131B080[colType], g_DataTableTypeNames_14131B080[5]);
            nRet = -1;
        }
        else
        {
            sq_pushinteger_141061c70(v, DataTable_FindStringRow_140841f60(pTable, col, args[3].m_pString->m_szData));
            nRet = 1;
        }
    }
    return FinishDT(v, nRet);
}
} // namespace src_u0

// --- Merged from ce5_grapple_extract_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GrappleExtractDecal.
// ---------------------------------------------------------------------------

namespace GrappleDecal
{
struct Player;
struct Entity;
struct Vector { float x, y, z; };
struct Methods
{
    void* reserved[134];
    void (*AddDecal)(Entity*, Entity*, Vector*, Vector*, Vector*, u16, int, int, int, Player*, u64);
};
struct Entity { Methods* methods; };
struct Trace
{
    Vector start;
    float pad0;
    Vector end;
    float pad1;
    Vector normal;
    float pad2;
    float fraction;
    byte reserved[0x14];
    byte surface;
    byte pad3;
    u16 flags;
    byte pad4[0x14];
    Entity* hit;
    int group;
    int hitbox;
    byte tail[0x110];
};
struct Grapple
{
    byte header[0x48];
    bool active;
    byte reserved[2];
    bool detached;
    byte data[0x44];
    bool attached;
};
struct Player
{
    byte header[0x197];
    bool local;
    byte reserved[0x2770 - 0x198];
    Grapple grapple;
};
extern "C" bool g_Enable_1423312F8;
extern "C" void GetTrace_1409D10F0(Grapple*, Player*, Trace*);
extern "C" void TraceHeight_1408AF220(Vector*, float, float, Trace*);
extern "C" int DecalIndex_1405B9410(const char*);

static FORCEINLINE void Add(Player* player, Trace& tr)
{
    int decal = DecalIndex_1405B9410("grapple_extract");
    Entity* hit = tr.hit;
    if (hit && !(tr.flags & 0x84) && tr.fraction != 1.f)
        hit->methods->AddDecal(hit, hit, &tr.start, &tr.end, &tr.normal, tr.surface, tr.hitbox, 2, decal, player, 0x400);
}

// @decomp va=0x14086c060 symbol=GrappleExtractDecal_14086C060 status=cleaned name=GrappleExtractDecal subsys=client_entities
extern "C" DECOMP_NOINLINE void GrappleExtractDecal_14086C060(Player* player)
{
    if (player->grapple.detached || !g_Enable_1423312F8 || !player->grapple.attached || !player->grapple.active)
        return;

    Trace tr;
    GetTrace_1409D10F0(&player->grapple, player, &tr);
    if (player->local)
    {
        Trace local;
        TraceHeight_1408AF220(&tr.end, tr.end.z, tr.end.z + 100.f, &local);
        if (local.fraction != 1.f)
            Add(player, local);
    }
    else
        Add(player, tr);
}
}
} // namespace src_u1

// --- Merged from ce5_ground_trace_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: TraceGround.
// ---------------------------------------------------------------------------

namespace GroundTest
{
struct Vector { float x,y,z; };
struct Trace
{
    byte start[16];
    Vector end;
    float w;
    Vector normal;
    float distance;
    float fraction;
    byte pad[5];
    bool startSolid;
    byte reserved[0x146];
};
struct Query
{
    void* player;
    Vector up;
    byte data[0x44];
};
extern "C" void TracePlayerHull_14082A7C0(Query*, Vector*, Vector*, Trace*);

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

// @decomp va=0x140828b50 symbol=TraceGround_140828B50 status=cleaned name=TraceGround subsys=client_entities
extern "C" DECOMP_NOINLINE bool TraceGround_140828B50(Query* query, Trace* tr, const Vector& origin, float length)
{
    Vector start = origin;
    Vector end = {
        origin.x - length * query->up.x,
        origin.y - length * query->up.y,
        origin.z - length * query->up.z
    };
    TracePlayerHull_14082A7C0(query, &start, &end, tr);
    if (tr->startSolid)
    {
        start.x += query->up.x;
        start.y += query->up.y;
        start.z += query->up.z;
        TracePlayerHull_14082A7C0(query, &start, &end, tr);
        if (tr->startSolid)
            return false;
    }
    if (!(tr->fraction <= 0.f))
    {
        if (tr->fraction >= 1.f || Dot(query->up, tr->normal) < .7f)
            return false;

        _ReadBarrier();
        float x = origin.x, y = origin.y, z = origin.z;
        Vector delta = {tr->end.x - x, tr->end.y - y, tr->end.z - z};
        if (float(fabs(double(Dot(delta, query->up)))) <= .015625f)
        {
            tr->end.x = x;
            tr->end.y = y;
            tr->end.z = z;
            tr->w = 0.f;
        }
    }
    return true;
}
}
} // namespace src_u2

// --- Merged from ce5_particle_view_large.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystemQuery::vfunc_50 (UpdateParticleView).
// ---------------------------------------------------------------------------

namespace ParticleQueryView
{
struct Vector
{
    float x, y, z;
};
extern "C" Vector g_Origin_167215060;
static FORCEINLINE void CopyVector(Vector& v, const Vector& src = g_Origin_167215060)
{
    v.x = src.x;
    v.y = src.y;
    v.z = src.z;
}
struct Query
{
    byte data[0x98];
    Vector position, forward, right, up, velocity, view;
};
struct Entity;
struct Methods { void* reserved[151]; bool (*IsPlayer)(Entity*); };
struct Entity
{
    Methods* methods;
    byte data[0x1ebc-8];
    Vector angles;
    byte pad[0x3a92-0x1ec8];
    bool alternate, active;
};
struct Slot { Entity* entity; u32 serial; byte pad[20]; };
extern "C" Slot g_Entities_141F33F58[];

struct Handle
{
    union { u32 value; struct { u16 index, serial; }; };
    FORCEINLINE Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Slot& slot = g_Entities_141F33F58[index];
        return slot.serial == serial ? slot.entity : nullptr;
    }
};
extern "C" Handle g_LocalPlayer_14172E9CC;
extern "C" Vector g_View_164323548;
extern "C" Vector* GetPosition_14086BEA0(Entity*, Vector*);
extern "C" Vector* GetVelocity_140858710(Entity*, Vector*, bool);
extern "C" Vector* GetAngles_140856C10(Entity*, Vector*);
extern "C" void AngleVectors_14042C3A0(Vector*, Vector*, Vector*, Vector*);

// @decomp va=0x14083fa90 symbol=UpdateParticleView_14083FA90 status=cleaned name=C_ParticleSystemQuery::vfunc_50 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateParticleView_14083FA90(Query* q)
{
    Entity* player = g_LocalPlayer_14172E9CC.Get();
    if (player)
    {
        CopyVector(q->view, g_View_164323548);
        Vector temp;
        const int* src = reinterpret_cast<const int*>(GetPosition_14086BEA0(player, &temp));
        int* dst = reinterpret_cast<int*>(&q->position);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        GetVelocity_140858710(player, &temp, true);
        CopyVector(q->velocity, temp);
        if (player->methods->IsPlayer(player) && player->alternate &&
            player->methods->IsPlayer(player) && player->active)
            GetAngles_140856C10(player, &temp);
        else
            temp = player->angles;
        AngleVectors_14042C3A0(&temp, &q->forward, &q->right, &q->up);
    }
    else
    {
        CopyVector(q->position);
        CopyVector(q->forward);
        CopyVector(q->right);
        CopyVector(q->up);
        CopyVector(q->velocity);
        CopyVector(q->view);
    }
}
}
} // namespace src_u3
