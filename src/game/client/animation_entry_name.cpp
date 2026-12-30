#include "tier0/platform.h"
#include <intrin.h>

struct StudioNameHandleSlot { void* ent; u32 serial; u8 pad0c[0x14]; };
extern "C" StudioNameHandleSlot g_entList_141F33F58[];

struct StudioNameHandle
{
    u32 m_Index;
    FORCEINLINE void* Get() const
    {
        if (m_Index == 0xffffffffu)
            return nullptr;
        StudioNameHandleSlot& e = g_entList_141F33F58[m_Index & 0xffffu];
        if (e.serial != (m_Index >> 16))
            return nullptr;
        return e.ent;
    }
};

struct StudioNameTable { u8 pad00[0xf4]; s32 count; s32 offset; };
struct StudioNameHeader { void* pad00; StudioNameTable* inner; };
struct StudioNameModel { u8 pad00[0x10]; struct IModelVtbl { void* pad0[11]; void* (*GetModel)(void*); }* m_pRenderable; u8 pad18[0x10e0 - 0x18]; StudioNameHeader* m_pStudioHdr; };
struct StudioNameOwner { u8 pad00[0x118]; StudioNameHandle hTarget; u8 pad11c[0x6d0]; s32 disabled; s32 index; };
struct StudioNameTarget { struct Vtbl { void* pad0[34]; StudioNameModel* (*GetModelEnt)(StudioNameTarget*); }* vtbl; };
extern "C" void Anim_LockStudioHdr_1407CA870(StudioNameModel* ent);
extern "C" const char g_emptyStr_141324120[];

// @decomp va=0x1407d8710 symbol=Ent_GetStudioEntryName_1407D8710 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE const char* Ent_GetStudioEntryName_1407D8710(StudioNameOwner* self)
{
    if (self->disabled || self->index <= 0)
        return g_emptyStr_141324120;
    StudioNameTarget* target = reinterpret_cast<StudioNameTarget*>(self->hTarget.Get());
    if (!target)
        return g_emptyStr_141324120;
    StudioNameModel* model = target->vtbl->GetModelEnt(target);
    if (!model)
    {
        _ReadBarrier();
        return g_emptyStr_141324120;
    }
    s32 idx = self->index;
    if (!model->m_pStudioHdr && model->m_pRenderable->GetModel(&model->m_pRenderable))
        Anim_LockStudioHdr_1407CA870(model);
    StudioNameHeader* hdr = model->m_pStudioHdr;
    if (!hdr)
        return g_emptyStr_141324120;
    StudioNameTable* inner = hdr->inner;
    if (idx < 1 || idx > inner->count)
        return g_emptyStr_141324120;
    const s64 offset = inner->offset;
    const s64 entryOffset = (static_cast<s64>(idx) - 1) * 0x3c;
    auto base = reinterpret_cast<u64>(inner) + entryOffset;
    u8* entry = reinterpret_cast<u8*>(base + offset);
    return reinterpret_cast<const char*>(entry + *reinterpret_cast<s32*>(entry));
}
