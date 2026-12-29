// @decomp-flags /d2SSAOptimizer- /fp:precise
// Client entity animation, model, and bone-remapping helpers (studiorender).
#include "tier0/platform.h"
#include <string.h>

struct EntHandleEntry_s3f { void* ent; u32 serial; u8 pad0c[0x14]; };
static_assert(sizeof(EntHandleEntry_s3f) == 0x20, "EntHandleEntry_s3f");
extern "C" EntHandleEntry_s3f g_entList_141F33F58[];

struct CBaseHandle_s3f
{
    u32 m_Index;
    FORCEINLINE void* Get() const
    {
        if (m_Index == 0xffffffffu)
            return nullptr;
        EntHandleEntry_s3f& e = g_entList_141F33F58[m_Index & 0xffffu];
        if (e.serial != (m_Index >> 16))
            return nullptr;
        return e.ent;
    }
};

struct RenderableVtbl_s3f
{
    void* pad0[11];
    void* (*GetModel)(void*); // +0x58
};

struct GlobalVars_s3f
{
    u8 pad00[0x3c];
    s32 mode;      // +0x3c
    u32 pad40;
    f32 frameTime; // +0x44
};
extern "C" GlobalVars_s3f* g_pGlobals_14171F448;

extern "C" void Warning_1408DDB70(const char* fmt, ...);

// =============================================================================
// 0x1407d7290 (247 B) - Set per-attachment or default fade/timer tick
// =============================================================================
struct TimerEntry_7d7290
{
    u8 pad00[0x24];
    s32 tick;    // +0x24
    u8 pad28[0x08];
};
static_assert(sizeof(TimerEntry_7d7290) == 0x30, "TimerEntry_7d7290");

struct FadeEnt_7d7290
{
    u8 pad00[0x58];
    u32 flags58;           // +0x58
    u8 pad5c[0x4b0];
    s32 mainTick;          // +0x50c
    u8 pad510[0x278];
    TimerEntry_7d7290* slots; // +0x788
    u8 pad790[0x10];
    s32 slotCount;         // +0x7a0
};

extern "C" s32 FadeEnt_FindSlot_1407D6F10(FadeEnt_7d7290* self, const void* key);
extern "C" s32 FadeEnt_AddSlot_1407D6FA0(FadeEnt_7d7290* self, const void* key);

// @decomp va=0x1407d7290 symbol=FadeEnt_SetTick_1407D7290 status=cleaned name=sub_1407d7290 subsys=animation
extern "C" DECOMP_NOINLINE void FadeEnt_SetTick_1407D7290(FadeEnt_7d7290* self, f32 timeVal, const void* key)
{
    s32 tick;
    if (timeVal == -1.0f)
        tick = -1;
    else
        tick = static_cast<s32>(timeVal / g_pGlobals_14171F448->frameTime + 0.5f);
    if (!key)
    {
        if (self->mainTick != tick)
            self->mainTick = tick;
    }
    else
    {
        s32 idx = FadeEnt_FindSlot_1407D6F10(self, key);
        if (idx == -1)
            idx = FadeEnt_AddSlot_1407D6FA0(self, key);
        if (self->slots[idx].tick != tick)
            self->slots[idx].tick = tick;
    }
    u32 flags = self->flags58;
    bool bitSet = (flags & (1u << 22)) != 0;
    if (bitSet)
    {
        if (tick != -1)
            self->flags58 = flags & ~(1u << 22);
    }
    else if (tick == -1 && self->mainTick < 0)
    {
        for (s32 i = 0; i < self->slotCount; ++i)
        {
            if (self->slots[i].tick >= 0)
                return;
        }
        self->flags58 = flags | (1u << 22);
    }
}

// =============================================================================
// 0x1407dbfe0 (282 B) - Set entity model from script by name
// =============================================================================
struct ScriptModelEnt_7dbfe0
{
    struct Vtbl
    {
        void* pad0[120];
        bool (*IsClientProp)(ScriptModelEnt_7dbfe0*);      // +0x3c0
        void* pad1[17];
        const char* (*GetClassName)(ScriptModelEnt_7dbfe0*); // +0x450
        void* pad2[40];
        bool (*IsNPC)(ScriptModelEnt_7dbfe0*);             // +0x598
    }* vtbl;
    u8 pad08[0x08];
    RenderableVtbl_s3f* m_pRenderable; // +0x10
    u8 pad18[0x20];
    s32 entIdx;                        // +0x38
    u8 pad3c[0x4e4];
    u8 bClientOnly;                    // +0x520
};

struct ModelInfo_7dbfe0
{
    struct Vtbl
    {
        void* pad0[2];
        s32 (*GetModelIndex)(ModelInfo_7dbfe0*, const char* name); // +0x10
    }* vtbl;
};

extern "C" ModelInfo_7dbfe0* g_pModelInfo_14D413E20;
extern "C" const char* Ent_GetModelName_1407DBD40(ScriptModelEnt_7dbfe0* self);
extern "C" void Ent_SetModelByIndex_1407DBE00(ScriptModelEnt_7dbfe0* self, s32 idx);

// @decomp va=0x1407dbfe0 symbol=CBaseEntity_ScriptSetModel_1407DBFE0 status=cleaned name=sub_1407dbfe0 subsys=animation
extern "C" DECOMP_NOINLINE bool CBaseEntity_ScriptSetModel_1407DBFE0(ScriptModelEnt_7dbfe0* self, const char* name)
{
    if (!self)
        Warning_1408DDB70("IsClientOnly called on a null entity.\n");
    else if (self->bClientOnly)
        goto ok;
    if (!self->vtbl->IsClientProp(self))
    {
        s32 idx = self->entIdx;
        const char* model = Ent_GetModelName_1407DBD40(self);
        const char* cls = self->vtbl->GetClassName(self);
        Warning_1408DDB70(
            "Client trying to change server entity - C_BaseEntity::ScriptSetModel( '%s' ) - %s (%d) model '%s'.\n",
            name, cls, idx, model);
        return false;
    }
ok:
    if (g_pGlobals_14171F448->mode != 2 && self->vtbl->IsNPC(self))
    {
        Warning_1408DDB70("Cannot change the model of an NPC.");
        return false;
    }
    s32 modelIdx = 0;
    if (name && name[0])
    {
        modelIdx = g_pModelInfo_14D413E20->vtbl->GetModelIndex(g_pModelInfo_14D413E20, name);
        if (modelIdx < 0)
            modelIdx = 0;
    }
    Ent_SetModelByIndex_1407DBE00(self, modelIdx);
    return self->m_pRenderable->GetModel(&self->m_pRenderable) != nullptr;
}

// =============================================================================
// 0x1407e2d90 (375 B) - Remap attachment/bone indices for model overlay
// =============================================================================
struct EntRemap_7e2d90
{
    struct Vtbl
    {
        void* pad0[193];
        void* (*GetModelRef)(EntRemap_7e2d90*); // +0x608
    }* vtbl;
    u8 pad08[0x08];
    RenderableVtbl_s3f* m_pRenderable; // +0x10
    u8 pad18[0x10c8];
    void* m_pStudioHdr;                // +0x10e0
};

struct MapSrc_7e2d90
{
    u8 pad00[0x692];
    u16 offsets[32];    // +0x692
    u8 pad6d2[0x12];
    char names[1];      // +0x6e4
};

struct MapDst_7e2d90
{
    u8 pad00[0x984];
    s32 indices[32];    // +0x984
    u8 pada04[0x4d4];
    const char* tag;    // +0xed8
};

struct OldMap_7e2d90
{
    u32 count;          // +0x00
    u32 pad04;
    s32 ids[36];        // +0x08
    char names[1][128]; // +0x98
};

extern "C" OldMap_7e2d90* ModelRef_GetOldMap_140A3CEA0(void* ref);
extern "C" void Ent_ApplyOldEntry_1407E2D10(EntRemap_7e2d90* dst, EntRemap_7e2d90* src, const char* name, s32 id);
extern "C" void Ent_LockStudioHdr_1407CA870(EntRemap_7e2d90* self);
extern "C" s32 Ent_LookupBone_1407CABC0(EntRemap_7e2d90* self, const char* name);
extern "C" void Ent_SetBoneMap_1407CAC60(EntRemap_7e2d90* self, s32 boneIdx, s32 dstIdx);

// @decomp va=0x1407e2d90 symbol=Ent_RemapBoneIndices_1407E2D90 status=cleaned name=sub_1407e2d90 subsys=animation
extern "C" DECOMP_NOINLINE void Ent_RemapBoneIndices_1407E2D90(
    EntRemap_7e2d90* other, EntRemap_7e2d90* self, const MapSrc_7e2d90* src, const MapDst_7e2d90* dst)
{
    const char* tag = dst->tag;
    if (tag && tag[0] && strcmp(tag, "__use_old__") != 0)
    {
        OldMap_7e2d90* map = ModelRef_GetOldMap_140A3CEA0(self->vtbl->GetModelRef(self));
        if (!map)
            return;
        for (u32 i = 0; i < map->count; ++i)
            Ent_ApplyOldEntry_1407E2D10(other, self, map->names[i], map->ids[i]);
        return;
    }
    for (s32 i = 0; i < 32; ++i)
    {
        s32 dstIdx = dst->indices[i];
        const char* name = src->names + src->offsets[i];
        if (*name && dstIdx >= 0)
        {
            if (!self->m_pStudioHdr)
            {
                if (self->m_pRenderable->GetModel(&self->m_pRenderable))
                    Ent_LockStudioHdr_1407CA870(self);
                if (!self->m_pStudioHdr)
                    continue;
            }
            s32 bone = Ent_LookupBone_1407CABC0(self, name);
            if (bone >= 0)
            {
                if (other)
                    Ent_SetBoneMap_1407CAC60(other, bone, dstIdx);
                Ent_SetBoneMap_1407CAC60(self, bone, dstIdx);
            }
        }
    }
}

// =============================================================================
// 0x1407eb710: C_Beam::vfunc_12 (250 B) - Submit beam renderable if visible
// =============================================================================
struct BeamDrawCtx_7eb710 { u8 pad00[0x1d0]; u8 mode; };
struct CVar_7eb710 { u8 pad00[0x6c]; s32 nValue; };
struct BeamRenderMgr_7eb710 { struct Vtbl { void* pad0[5]; void (*Draw)(BeamRenderMgr_7eb710*, BeamDrawCtx_7eb710*, void*, void*, u64); }* vtbl; };
struct BeamSub_7eb710 { struct Vtbl { void* pad0[40]; bool (*ShouldSkip)(BeamSub_7eb710*); }* vtbl; };
struct BeamChild_7eb710 { struct Vtbl { void* pad0[34]; BeamSub_7eb710* (*GetSub)(BeamChild_7eb710*); }* vtbl; };
struct C_Beam_7eb710 { u8 pad00[0x48]; u8 flags; u8 pad49[0x9cf]; CBaseHandle_s3f children[10]; };

extern "C" CVar_7eb710* g_pCVarBeamA_1422E8448;
extern "C" CVar_7eb710* g_pCVarBeamB_1422DE238;
extern "C" BeamRenderMgr_7eb710 g_beamRenderMgr_1422DE290;

// @decomp va=0x1407eb710 symbol=C_Beam_vfunc_12 status=cleaned name=C_Beam::vfunc_12 subsys=animation
extern "C" DECOMP_NOINLINE s32 C_Beam_vfunc_12(C_Beam_7eb710* self, BeamDrawCtx_7eb710* ctx, void* a3, void* a4)
{
    if (self->flags & 1)
        return 0;
    u32 mode = ctx->mode;
    if ((mode - 2u) <= 1u)
        return 0;
    if (!g_pCVarBeamA_1422E8448->nValue)
        return 0;
    if (!g_pCVarBeamB_1422DE238->nValue)
    {
        for (s32 i = 0; i < 10; ++i)
        {
            BeamChild_7eb710* child = reinterpret_cast<BeamChild_7eb710*>(self->children[i].Get());
            if (!child)
                continue;
            BeamSub_7eb710* sub = child->vtbl->GetSub(child);
            if (sub && sub->vtbl->ShouldSkip(sub))
                return 0;
        }
    }
    g_beamRenderMgr_1422DE290.vtbl->Draw(&g_beamRenderMgr_1422DE290, ctx, reinterpret_cast<u8*>(self) - 0x10, a4, 0);
    return 0;
}
