// Source Engine client entities: panel child lookups, Squirrel player/prop/key
// queries, material proxies, ASCII case-insensitive lookups, cursor activation,
// viewmodel access, and angle normalization (204-391 B).
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

namespace AgW5aClient
{
struct EntInfo
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};

struct GlobalVarsLike
{
    double m_dblCurTime; // +0x00
    u8     m_pad08[0x2C];
    s32    m_maxClients; // +0x34
};

struct ConVarInt
{
    u8  m_pad00[0x6C];
    s32 m_nValue;
};

struct Obj16
{
    u64 a;
    u32 pad;
    u32 type;
};

struct SqRefVtbl
{
    void* m_pad00;
    void  (*Release)(void* self);
};

struct SqRefObj
{
    SqRefVtbl* vtbl;
    u32        m_nRefCount;
};

struct SqObj
{
    u32 type;
    u32 flags;
    union
    {
        s32       nVal;
        float     fVal;
        void*     pVal;
        SqRefObj* pRef;
    };
};

struct SqSharedState
{
    u8    m_pad00[0x4428];
    void* m_pErrorCb;
    u8    m_pad4430[0x08];
    s32   m_nError;
};

struct SQVM
{
    u8             m_pad00[0x58];
    SqObj*         m_pStackBase; // +0x58
    SqSharedState* m_pShared;    // +0x60
    u8             m_pad68[0x10];
    u32            m_nTop;       // +0x78
    u8             m_pad7C[0x0C];
    SqObj*         m_pStack;     // +0x88
};

struct EntRefVtbl
{
    u8    m_pad00[0x30];
    void* (*GetBase)(void* self);
};

struct EntRef
{
    EntRefVtbl* vtbl;
};

struct PlayerVtbl
{
    u8    m_pad00[0x550];
    void* (*GetPlayer)(void* self);
};

struct EntWrap
{
    PlayerVtbl* vtbl;
};

struct PlayerObj
{
    u8  m_pad00[0x3F0];
    s32 m_iTeamNum; // +0x3F0
    u8  m_pad3F4[0x33C];
    u8  m_bFlag730; // +0x730
};

struct SteamPlayer
{
    u8  m_pad00[0x2220];
    u64 m_uSteamID; // +0x2220
};

struct PropSurvival
{
    u8  m_pad00[0x1310];
    u16 m_wWeaponName; // +0x1310
    u16 m_pad1312;
    u32 m_nModBits;    // +0x1314
    u16 m_wWeaponIdx;  // +0x1318
};

struct WeaponModEntry
{
    s16 m_nNameIdx;
    u8  m_pad02[0x06];
};

struct WeaponInfo
{
    u8             m_pad00[0x2438];
    WeaponModEntry m_mods[1];
    u8             m_pad2440[0x4538 - 0x2440];
    u32            m_nModCount; // +0x4538
};

struct WeaponTableEntry
{
    u8          m_pad00[0x10];
    WeaponInfo* m_pInfo;
};

struct PanelVtbl0
{
    void* (*GetPanel)(void* self);
};

struct PanelObj
{
    PanelVtbl0* vtbl;
};

struct PanelChildVtbl
{
    void* m_pad00[0x9E8 / 8];
    void* (*GetSettings)(void* self);
};

struct PanelChild
{
    PanelChildVtbl* vtbl;
};

struct VGuiPanelMgrVtbl
{
    void* m_pad00[0x108 / 8];
    s32   (*GetChildCount)(void* self, void* panel);
    void* (*GetChild)(void* self, void* panel, s32 idx);
    void* m_pad118[(0x270 - 0x118) / 8];
    void* (*GetClient)(void* self, void* panel, const char* iface);
};

struct VGuiPanelMgr
{
    VGuiPanelMgrVtbl* vtbl;
};

struct IMaterialVarVtbl
{
    void* m_pad00[0x358 / 8];
    s32   (*GetInt)(void* self, u16 idx);
    float (*GetFloat)(void* self, u16 idx);
    void* m_pad368;
    void  (*GetVec2)(void* self, u16 idx, float* out);
    void  (*GetVec3)(void* self, u16 idx, float* out);
    void  (*GetVec4)(void* self, u16 idx, float* out);
};

struct IMaterialVar
{
    IMaterialVarVtbl* vtbl;
};

struct CMatProxyBase
{
    void*         vtbl;
    IMaterialVar* m_pResult;    // +0x08
    u16           m_nResultIdx; // +0x10
    u8            m_pad12[0x06];
    s32           m_nComponent; // +0x18
    u32           m_pad1C;
    u16           m_nSrc1Idx;   // +0x20
    u16           m_nSrc2Idx;   // +0x22
    s32           m_nSrc1Type;  // +0x24
    s32           m_nSrc2Type;  // +0x28
};

struct ProxyInputParam
{
    u8 m_data[0x18];
};

struct CEntitySpeedProxy
{
    u8              m_pad00[0x20];
    ProxyInputParam m_minResult;    // +0x20
    ProxyInputParam m_maxResult;    // +0x38
    ProxyInputParam m_maxSpeed;     // +0x50
    ProxyInputParam m_invertResult; // +0x68
};

struct IInputSysVtbl
{
    u8    m_pad00[0x40];
    void* (*GetCtx40)(void* self);
    void* m_pad48;
    void* m_pad50;
    void  (*Enable58)(void* self, void* ctx, bool);
};

struct IInputSys
{
    IInputSysVtbl* vtbl;
};

struct ISurfaceVtbl
{
    u8   m_pad00[0x228];
    void (*SetCursor228)(void* self, bool b);
};

struct ISurface
{
    ISurfaceVtbl* vtbl;
};

struct Item6F1Vtbl
{
    byte        pad00[0x38];
    const char* (*GetName)(void* self);
};

struct Item6F1
{
    Item6F1Vtbl* vtbl;
};

struct Mgr6F1
{
    byte      pad00[0x10];
    Item6F1** items;
    byte      pad18[0x10];
    int       count;
};

struct KeyNode
{
    char     szName[0x20];
    void*    pBind;
    KeyNode* pNext;
};

struct CInputObj
{
    byte     pad00[0x10];
    KeyNode* pKeys;
};

struct EffectNode
{
    const char* pszName;
    void*       pEffect;
    EffectNode* pNext;
};

struct ModNameEntry
{
    char szName[0x30];
};

struct CWeaponX
{
    u8  pad000[0x1434];
    s32 slot;
    u8  pad1438[0x280];
    u8* weaponData;
    u8  pad16c0[0x1146];
    u16 flags;
};

struct CPlayerView
{
    u8  pad0000[0x2848];
    u32 viewModelHandle;
    u8  pad284c[0x1246];
    u8  localView;
};

struct IVObj
{
    void** vtable;
};

struct CEntMat
{
    u8 pad000[0xb90];
    u8 frictionVal[16];
};
} // namespace AgW5aClient

using namespace AgW5aClient;

extern "C"
{
    extern EntInfo           g_EntityList_141f33f58[];
    extern GlobalVarsLike*   g_Globals_14171f448;
    extern VGuiPanelMgr*     g_VGuiPanelMgr_14d40b358;
    extern const char        g_PanelClientIface_167f4faf0[];
    extern u8                g_TypeDescPanel_1428825b0[];
    extern u8                g_TypeDescTarget_142883450[];
    extern WeaponTableEntry* g_WeaponTable_142327de8;
    extern const char**      g_ModNames_164c7c978;
    extern u8                g_CursorActive_1422c75d9;
    extern ConVarInt*        g_CursorCvar_1422cce88;
    extern u8                g_CursorState_14d4108bc;
    extern u8                g_CursorBlocked_14d4108fd;
    extern float             g_CursorTime_1422c7634;
    extern void*             g_CursorCtx_1422c7620;
    extern u8                g_CursorFlagA_1422c7638;
    extern u8                g_CursorFlagB_1422c7639;
    extern u8                g_CursorFlagC_1422c763a;
    extern IInputSys*        g_InputSystem_14d40b350;
    extern ISurface*         g_Surface_14d40b3b0;
    extern EffectNode*       g_EffectList_14d44bba8;
    extern int               g_ModCount_14d4eb6b8;
    extern ModNameEntry      g_ModEntries_14d4e6fc0[];
    extern void*             g_KeyMgr_16859e480;
    extern IVObj*            g_MaterialSystem_14d413e20;
    extern IVObj*            g_EngineMat_14171f270;

    extern void*      __RTDynamicCast_14119fa5c(void* inptr, s32 vfDelta, void* srcType, void* dstType, s32 isRef);
    extern const char* KV_GetString_140474ae0(void* kv, const char* key, const char* def);
    extern s32        V_stricmp_140466d30(const char* a, const char* b);
    extern void*      Panel_WrapA_1404d3930(void* p);
    extern void*      Panel_WrapB_1404d3a90(void* p);
    extern void       Sq_NewArray_141062040(SQVM* vm, s32 size);
    extern void       Sq_PushObject_141065150(SQVM* vm, Obj16 obj);
    extern void       Sq_PushString_141061a50(SQVM* vm, const char* s, s32 len);
    extern void       Sq_ArrayAppend_1410621f0(SQVM* vm, s32 idx);
    extern void       Sq_RaiseError_141055b50(void* cb, SQVM* vm);
    extern void       Sq_ThrowError_1408ddb70(const char* fmt, ...);
    extern Obj16*     GetScriptInstance_1407d9330(void* ent);
    extern bool       CheckTeam_14082d8a0(s32 filter, s32 team);
    extern void       Proxy_SetFloat_1406e7a50(void* self, float val);
    extern void       Proxy_SetVec4_1406e7c30(void* self, float x, float y, float z, float w);
    extern bool       Proxy_BaseInit_1406e7910(void* self, void* mat, void* kv);
    extern bool       Proxy_InitFloatParam_1406e74c0(ProxyInputParam* p, void* mat, void* kv, const char* name, bool req, float def);
    extern float      Proxy_GetFloatParam_1406e76a0(ProxyInputParam* p);
    extern bool       CheckKey_14088adf0(const char* name, u32* outId);
    extern void       QueryKey_140889920(void* mgr, const char* name, u32 id, s32* outVal);
    extern s32        GetViewMode_14066d190(CPlayerView* self);
    extern bool       IsInSpecialView_14066ce30(CPlayerView* self);
    extern void*      GetViewTarget_14066cf20(CPlayerView* self);
    extern CWeaponX*  GetActiveWeapon_1407d0870(CPlayerView* self);
    extern void*      Weapon_GetViewModel_140a358c0(CWeaponX* wpn);
}

static FORCEINLINE int CompareAsciiNoCase(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

static FORCEINLINE void* GetEntRefByIndex(s64 idx)
{
    if (idx <= -2)
        return g_EntityList_141f33f58[0x3FFE - idx].m_pEntity;
    if (idx >= 0)
        return g_EntityList_141f33f58[idx].m_pEntity;
    return nullptr;
}

static FORCEINLINE void* ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo* info = &g_EntityList_141f33f58[static_cast<u16>(h)];
    if (info->m_SerialNumber != static_cast<s32>(h >> 16))
        return nullptr;
    return info->m_pEntity;
}

static FORCEINLINE PlayerObj* GetPlayerByIndex(s32 idx)
{
    if (idx < 1 || idx > g_Globals_14171f448->m_maxClients)
        return nullptr;
    EntRef* r = reinterpret_cast<EntRef*>(GetEntRefByIndex(idx));
    if (!r)
        return nullptr;
    EntWrap* w = reinterpret_cast<EntWrap*>(r->vtbl->GetBase(r));
    return w ? reinterpret_cast<PlayerObj*>(w->vtbl->GetPlayer(w)) : nullptr;
}

static FORCEINLINE void GetSqInt(SQVM* vm, s32 idx, s32* out)
{
    SqObj* o = &vm->m_pStackBase[idx];
    if (o->type & 0x04000000u)
        *out = (o->type == 0x05000004u) ? static_cast<s32>(o->fVal) : o->nVal;
}

static FORCEINLINE float SqArgFloat(const SqObj& o)
{
    return (o.type == 0x05000004u) ? o.fVal : static_cast<float>(o.nVal);
}

static FORCEINLINE bool MatchTeamFilter(u32 filterTeam, u32 entTeam)
{
    if (filterTeam == static_cast<u32>(-1))
        return true;
    if (filterTeam == static_cast<u32>(-2))
        return entTeam != 1;
    return filterTeam == entTeam;
}

static FORCEINLINE void SqPushObj(SQVM* vm, const SqObj& obj)
{
    u32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    SqObj* dst = &vm->m_pStack[top];
    if (dst->type & 0x08000000u)
    {
        SqRefObj* ref = dst->pRef;
        *dst = obj;
        if (--ref->m_nRefCount == 0)
            ref->vtbl->Release(ref);
    }
    else
    {
        *dst = obj;
    }
}

static FORCEINLINE s32 SqEpilogue(SQVM* vm, s32 ret)
{
    SqSharedState* ss = vm->m_pShared;
    if (ss->m_nError == 0)
        return ret;
    Sq_RaiseError_141055b50(ss->m_pErrorCb, vm);
    return -1;
}

static FORCEINLINE void ReadMatVarVec4(IMaterialVar* mat, u16 idx, s32 type, float out[4])
{
    switch (type)
    {
    case 0:
    {
        float v = static_cast<float>(mat->vtbl->GetInt(mat, idx));
        out[0] = v; out[1] = v; out[2] = v; out[3] = v;
        break;
    }
    case 1:
    {
        float v = mat->vtbl->GetFloat(mat, idx);
        out[0] = v; out[1] = v; out[2] = v; out[3] = v;
        break;
    }
    case 2:
        mat->vtbl->GetVec2(mat, idx, out);
        out[2] = 0.0f; out[3] = 0.0f;
        break;
    case 3:
        mat->vtbl->GetVec3(mat, idx, out);
        out[3] = 0.0f;
        break;
    case 4:
        mat->vtbl->GetVec4(mat, idx, out);
        break;
    default:
        break;
    }
}

// =========================================================================
// Panel child command lookup helpers (277-311 B)
// =========================================================================

// @decomp va=0x14093d650 symbol=Panel_FindChildByCmdA_14093D650 status=cleaned name=sub_14093d650 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Panel_FindChildByCmdA_14093D650(PanelObj* self, const char* cmd)
{
    for (s32 i = 0; ; ++i)
    {
        VGuiPanelMgr* mgr = g_VGuiPanelMgr_14d40b358;
        s32 count = mgr ? mgr->vtbl->GetChildCount(mgr, self->vtbl->GetPanel(self)) : 0;
        if (i >= count)
            break;
        mgr = g_VGuiPanelMgr_14d40b358;
        VGuiPanelMgrVtbl* vtbl = mgr->vtbl;
        void* child = vtbl->GetChild(mgr, self->vtbl->GetPanel(self), i);
        void* client = vtbl->GetClient(mgr, child, g_PanelClientIface_167f4faf0);
        PanelChild* pc = reinterpret_cast<PanelChild*>(
            __RTDynamicCast_14119fa5c(client, 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0));
        if (!pc)
            continue;
        void* settings = pc->vtbl->GetSettings(pc);
        if (!settings)
            continue;
        const char* val = KV_GetString_140474ae0(settings, "command", nullptr);
        if (val && val[0] && cmd && V_stricmp_140466d30(cmd, val) == 0)
            return __RTDynamicCast_14119fa5c(Panel_WrapA_1404d3930(pc), 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0);
    }
    return nullptr;
}

// @decomp va=0x14093d790 symbol=Panel_FindChildByCmdB_14093D790 status=cleaned name=sub_14093d790 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Panel_FindChildByCmdB_14093D790(PanelObj* self, const char* cmd)
{
    for (s32 i = 0; ; ++i)
    {
        VGuiPanelMgr* mgr = g_VGuiPanelMgr_14d40b358;
        s32 count = mgr ? mgr->vtbl->GetChildCount(mgr, self->vtbl->GetPanel(self)) : 0;
        if (i >= count)
            break;
        mgr = g_VGuiPanelMgr_14d40b358;
        VGuiPanelMgrVtbl* vtbl = mgr->vtbl;
        void* child = vtbl->GetChild(mgr, self->vtbl->GetPanel(self), i);
        void* client = vtbl->GetClient(mgr, child, g_PanelClientIface_167f4faf0);
        PanelChild* pc = reinterpret_cast<PanelChild*>(
            __RTDynamicCast_14119fa5c(client, 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0));
        if (!pc)
            continue;
        void* settings = pc->vtbl->GetSettings(pc);
        if (!settings)
            continue;
        const char* val = KV_GetString_140474ae0(settings, "command", nullptr);
        if (val && val[0] && cmd && V_stricmp_140466d30(cmd, val) == 0)
            return __RTDynamicCast_14119fa5c(Panel_WrapB_1404d3a90(pc), 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0);
    }
    return nullptr;
}

// @decomp va=0x14093d530 symbol=Panel_FindChildByCmdRaw_14093D530 status=cleaned name=sub_14093d530 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Panel_FindChildByCmdRaw_14093D530(PanelObj* self, const char* cmd)
{
    for (s32 i = 0; ; ++i)
    {
        VGuiPanelMgr* mgr = g_VGuiPanelMgr_14d40b358;
        s32 count = mgr ? mgr->vtbl->GetChildCount(mgr, self->vtbl->GetPanel(self)) : 0;
        if (i >= count)
            break;
        mgr = g_VGuiPanelMgr_14d40b358;
        VGuiPanelMgrVtbl* vtbl = mgr->vtbl;
        void* child = vtbl->GetChild(mgr, self->vtbl->GetPanel(self), i);
        void* client = vtbl->GetClient(mgr, child, g_PanelClientIface_167f4faf0);
        PanelChild* pc = reinterpret_cast<PanelChild*>(
            __RTDynamicCast_14119fa5c(client, 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0));
        if (!pc)
            continue;
        void* settings = pc->vtbl->GetSettings(pc);
        if (!settings)
            continue;
        const char* val = KV_GetString_140474ae0(settings, "command", nullptr);
        if (val && val[0] && cmd && V_stricmp_140466d30(cmd, val) == 0)
            return pc;
    }
    return nullptr;
}

// =========================================================================
// Squirrel native bindings (222-391 B)
// =========================================================================

// @decomp va=0x140883af0 symbol=C_PropSurvival_GetMods_140883AF0 status=cleaned name=sub_140883af0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 C_PropSurvival_GetMods_140883AF0(PropSurvival* self, SQVM* vm)
{
    Sq_NewArray_141062040(vm, 0);
    if (self->m_wWeaponName == 0xFFu)
    {
        Sq_ThrowError_1408ddb70("Attempted to perform GetMods on a survival prop with no weapon name. Make sure to call SetWeaponName on the prop");
        return 1;
    }
    WeaponInfo* info = g_WeaponTable_142327de8[self->m_wWeaponIdx].m_pInfo;
    for (size_t i = 0; i < info->m_nModCount; ++i)
    {
        if (self->m_nModBits & (1u << i))
        {
            Sq_PushString_141061a50(vm, g_ModNames_164c7c978[info->m_mods[i].m_nNameIdx], -1);
            Sq_ArrayAppend_1410621f0(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x1408ef120 symbol=Sq_GetPlayersByTeam_1408EF120 status=cleaned name=sub_1408ef120 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Sq_GetPlayersByTeam_1408EF120(SQVM* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    Sq_NewArray_141062040(vm, 0);
    for (s32 i = 1; i <= g_Globals_14171f448->m_maxClients; ++i)
    {
        PlayerObj* p = GetPlayerByIndex(i);
        if (!p || !MatchTeamFilter(team, p->m_iTeamNum) || p->m_bFlag730)
            continue;
        Obj16* obj = GetScriptInstance_1407d9330(p);
        if (!obj)
            continue;
        Sq_PushObject_141065150(vm, *obj);
        Sq_ArrayAppend_1410621f0(vm, -2);
    }
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408ef2b0 symbol=Sq_GetPlayersByTeamFunc_1408EF2B0 status=cleaned name=sub_1408ef2b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Sq_GetPlayersByTeamFunc_1408EF2B0(SQVM* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    Sq_NewArray_141062040(vm, 0);
    for (s32 i = 1; i <= g_Globals_14171f448->m_maxClients; ++i)
    {
        PlayerObj* p = GetPlayerByIndex(i);
        if (!p || !CheckTeam_14082d8a0(team, p->m_iTeamNum) || p->m_bFlag730)
            continue;
        Obj16* obj = GetScriptInstance_1407d9330(p);
        if (!obj)
            continue;
        Sq_PushObject_141065150(vm, *obj);
        Sq_ArrayAppend_1410621f0(vm, -2);
    }
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408fc2b0 symbol=SqQueryKeyInt_1408FC2B0 status=cleaned name=sub_1408fc2b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SqQueryKeyInt_1408FC2B0(SQVM* vm)
{
    const char* name = static_cast<const char*>(vm->m_pStackBase[1].pVal) + 0x40;
    u32 id;
    s32 val;
    if (!CheckKey_14088adf0(name, &id))
    {
        val = 0;
    }
    else
    {
        s32 out = 0;
        QueryKey_140889920(g_KeyMgr_16859e480, name, id, &out);
        val = out;
    }
    SqObj obj;
    obj.type = 0x5000002u;
    obj.flags = 0;
    obj.pVal = nullptr;
    obj.nVal = val;
    SqPushObj(vm, obj);
    return SqEpilogue(vm, 1);
}

#pragma float_control(push)
#pragma float_control(precise, on)
// @decomp va=0x1408f76d0 symbol=AngleNormalize_1408F76D0 status=cleaned name=sub_1408f76d0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 AngleNormalize_1408F76D0(SQVM* vm)
{
    float angle = SqArgFloat(vm->m_pStackBase[1]);
    angle = fmodf(angle, 360.0f);
    if (angle > 180.0f)
        angle -= 360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;
    SqObj obj;
    obj.type = 0x5000004u;
    obj.flags = 0;
    obj.pVal = nullptr;
    obj.fVal = angle;
    SqPushObj(vm, obj);
    return SqEpilogue(vm, 1);
}
#pragma float_control(pop)

// =========================================================================
// Material proxies (238-277 B)
// =========================================================================

// @decomp va=0x1407081b0 symbol=CFracProxy_OnBind_1407081B0 status=cleaned name=CFracProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CFracProxy_OnBind_1407081B0(CMatProxyBase* self)
{
    float v[4];
    ReadMatVarVec4(self->m_pResult, self->m_nSrc1Idx, self->m_nSrc1Type, v);
    for (s32 i = 0; i < 4; ++i)
        v[i] -= static_cast<float>(static_cast<s32>(v[i]));
    if (self->m_nComponent >= 0)
        Proxy_SetFloat_1406e7a50(self, v[0]);
    else
        Proxy_SetVec4_1406e7c30(self, v[0], v[1], v[2], v[3]);
}

// @decomp va=0x140708310 symbol=CIntProxy_OnBind_140708310 status=cleaned name=CIntProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CIntProxy_OnBind_140708310(CMatProxyBase* self)
{
    float v[4];
    ReadMatVarVec4(self->m_pResult, self->m_nSrc1Idx, self->m_nSrc1Type, v);
    for (s32 i = 0; i < 4; ++i)
        v[i] = static_cast<float>(static_cast<s32>(v[i]));
    if (self->m_nComponent >= 0)
        Proxy_SetFloat_1406e7a50(self, v[0]);
    else
        Proxy_SetVec4_1406e7c30(self, v[0], v[1], v[2], v[3]);
}

#pragma float_control(push)
#pragma float_control(precise, on)
// @decomp va=0x14073b830 symbol=CEntitySpeedProxy_Init_14073B830 status=cleaned name=CEntitySpeedProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CEntitySpeedProxy_Init_14073B830(CEntitySpeedProxy* self, void* mat, void* kv)
{
    if (!Proxy_BaseInit_1406e7910(self, mat, kv))
        return false;
    if (!Proxy_InitFloatParam_1406e74c0(&self->m_minResult, mat, kv, "minResult", true, 0.0f))
        return false;
    if (!Proxy_InitFloatParam_1406e74c0(&self->m_maxResult, mat, kv, "maxResult", true, 1.0f))
        return false;
    if (!Proxy_InitFloatParam_1406e74c0(&self->m_maxSpeed, mat, kv, "maxSpeed", true, 350.0f))
        return false;
    if (Proxy_GetFloatParam_1406e76a0(&self->m_maxSpeed) == 0.0f)
        return false;
    return Proxy_InitFloatParam_1406e74c0(&self->m_invertResult, mat, kv, "invertResult", true, 0.0f) ? true : false;
}
#pragma float_control(pop)

// =========================================================================
// Client lookup, cursor mode, and viewmodel accessors (204-211 B)
// =========================================================================

// @decomp va=0x1405c20b0 symbol=FindClientBySteamID_1405C20B0 status=cleaned name=sub_1405c20b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 FindClientBySteamID_1405C20B0(void* /*self*/, u64 steamID)
{
    for (s32 i = 1; i <= g_Globals_14171f448->m_maxClients; ++i)
    {
        if (i < 1 || i > g_Globals_14171f448->m_maxClients)
            continue;
        EntRef* r = reinterpret_cast<EntRef*>(GetEntRefByIndex(i));
        if (!r)
            continue;
        EntWrap* w = reinterpret_cast<EntWrap*>(r->vtbl->GetBase(r));
        if (!w)
            continue;
        SteamPlayer* p = reinterpret_cast<SteamPlayer*>(w->vtbl->GetPlayer(w));
        if (p && p->m_uSteamID == steamID)
            return i - 1;
    }
    return -1;
}

// @decomp va=0x1405c18c0 symbol=ActivateCursorMode_1405C18C0 status=cleaned name=sub_1405c18c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ActivateCursorMode_1405C18C0()
{
    if (g_CursorActive_1422c75d9 || !g_CursorCvar_1422cce88->m_nValue || g_CursorState_14d4108bc || g_CursorBlocked_14d4108fd)
        return;
    g_CursorActive_1422c75d9 = 1;
    g_CursorTime_1422c7634 = static_cast<float>(g_Globals_14171f448->m_dblCurTime);
    void* ctx = g_InputSystem_14d40b350->vtbl->GetCtx40(g_InputSystem_14d40b350);
    g_CursorCtx_1422c7620 = ctx;
    g_InputSystem_14d40b350->vtbl->Enable58(g_InputSystem_14d40b350, ctx, true);
    g_Surface_14d40b3b0->vtbl->SetCursor228(g_Surface_14d40b3b0, true);
    g_CursorState_14d4108bc = 1;
    g_CursorState_14d4108bc = 1;
    g_CursorFlagA_1422c7638 = g_CursorFlagB_1422c7639 ? g_CursorFlagA_1422c7638 : 1;
    if (g_CursorFlagC_1422c763a)
    {
        g_CursorFlagA_1422c7638 = 0;
        g_CursorFlagC_1422c763a = 0;
    }
}

// @decomp va=0x140860e70 symbol=C_Player_GetViewModel_140860E70 status=cleaned name=sub_140860e70 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Player_GetViewModel_140860E70(CPlayerView* self)
{
    if (self->localView)
    {
        s32 mode = GetViewMode_14066d190(self);
        if ((mode & 0xFFFFFFFA) == 0 && mode != 1 && !IsInSpecialView_14066ce30(self))
        {
            if (GetViewMode_14066d190(self) == 5)
            {
                void* target = GetViewTarget_14066cf20(self);
                if (target)
                    reinterpret_cast<void(*)(void*)>((*static_cast<void***>(target))[0x550 / 8])(target);
            }
            void* vm = ResolveHandle(self->viewModelHandle);
            if (vm)
                return vm;
        }
    }
    CWeaponX* wpn = GetActiveWeapon_1407d0870(self);
    if (wpn)
    {
        s32 slot = wpn->slot;
        if ((slot >= 0 && wpn->weaponData[static_cast<size_t>(slot) * 256 + 0x581d8]) || wpn->flags != 0)
            self = static_cast<CPlayerView*>(Weapon_GetViewModel_140a358c0(wpn));
    }
    return self;
}

// =========================================================================
// ASCII case-insensitive lookup family (234-309 B)
// =========================================================================

// @decomp va=0x1406f1780 symbol=Mgr6F1_FindByName_1406F1780 status=cleaned name=sub_1406f1780 subsys=client_entities
extern "C" DECOMP_NOINLINE Item6F1* Mgr6F1_FindByName_1406F1780(Mgr6F1* self, const char* name)
{
    for (int i = 0; i < self->count; ++i)
    {
        if (!CompareAsciiNoCase(self->items[i]->vtbl->GetName(self->items[i]), name))
            return self->items[i];
    }
    return nullptr;
}

// @decomp va=0x1406fe470 symbol=CInput_FindKey_1406FE470 status=cleaned name=CInput::FindKey subsys=client_entities
extern "C" DECOMP_NOINLINE void* CInput_FindKey_1406FE470(CInputObj* self, const char* name)
{
    for (KeyNode* k = self->pKeys; k; k = k->pNext)
    {
        if (!CompareAsciiNoCase(name, k->szName))
            return k->pBind;
    }
    return nullptr;
}

// @decomp va=0x140744ac0 symbol=CScreenSpaceEffectManager_GetEffect_140744AC0 status=cleaned name=CScreenSpaceEffectManager::GetScreenSpaceEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void* CScreenSpaceEffectManager_GetEffect_140744AC0(void* /*self*/, const char* name)
{
    for (EffectNode* e = g_EffectList_14d44bba8; e; e = e->pNext)
    {
        if (!CompareAsciiNoCase(e->pszName, name))
            return e->pEffect;
    }
    return nullptr;
}

// @decomp va=0x1408e1ce0 symbol=FindModByName_1408E1CE0 status=cleaned name=sub_1408e1ce0 subsys=client_entities
extern "C" DECOMP_NOINLINE int FindModByName_1408E1CE0(const char* name)
{
    if (!name[0])
        return -1;
    for (int i = 0; i < g_ModCount_14d4eb6b8; ++i)
    {
        if (!CompareAsciiNoCase(g_ModEntries_14d4e6fc0[i].szName, name))
            return i;
    }
    return -1;
}

// @decomp va=0x14090a270 symbol=Ent_UpdateAnimatedFriction_14090A270 status=cleaned name=sub_14090a270 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent_UpdateAnimatedFriction_14090A270(CEntMat* self)
{
    void* mat = reinterpret_cast<void*(*)(IVObj*)>(g_MaterialSystem_14d413e20->vtable[0x28 / 8])(g_MaterialSystem_14d413e20);
    if (!mat)
        return;
    IVObj* iter = reinterpret_cast<IVObj*(*)(IVObj*, void*)>(g_EngineMat_14171f270->vtable[0x78 / 8])(g_EngineMat_14171f270, mat);
    while (!reinterpret_cast<bool(*)(IVObj*)>(iter->vtable[0x10 / 8])(iter))
    {
        const char* name = reinterpret_cast<const char*(*)(IVObj*)>(iter->vtable[0x08 / 8])(iter);
        if (CompareAsciiNoCase(name, "animatedfriction") == 0)
            reinterpret_cast<void(*)(IVObj*, void*, s32)>(iter->vtable[0x58 / 8])(iter, self->frictionVal, 0);
        else
            reinterpret_cast<void(*)(IVObj*)>(iter->vtable[0x40 / 8])(iter);
    }
    reinterpret_cast<void(*)(IVObj*, IVObj*)>(g_EngineMat_14171f270->vtable[0x88 / 8])(g_EngineMat_14171f270, iter);
}
