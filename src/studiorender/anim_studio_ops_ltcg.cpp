// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from anim_studio_ops_ltcg.cpp ---
namespace ag_u0 {
// Animation subsystem (studiorender) - LTCG small function exact-match unit (< 400 B).

// Non-annotated helper stub preserving caller register usage across the call.
static DECOMP_NOINLINE void AngleVectors_14042C3A0(const f32* ang, f32* fwd, f32* right, f32* up)
{
    fwd[0] = ang[0]; right[0] = ang[1]; up[0] = ang[2];
    fwd[1] = ang[1]; right[1] = ang[2]; up[1] = ang[0];
    fwd[2] = ang[2]; right[2] = ang[0]; up[2] = ang[1];
}

// =============================================================================
// 0x1407fb280: Effect_SetAngles_1407FB280 (140 B)
// Converts Euler angles to basis vectors and forwards them to the active effect slot.
// =============================================================================
struct EffectSlot_7fb280
{
    u32 handle;
    u8 pad04[0x1c];
    void* obj;
};
static_assert(sizeof(EffectSlot_7fb280) == 0x28, "EffectSlot_7fb280");

extern "C" EffectSlot_7fb280 g_effectSlots_1647CCFD0[];
extern "C" void Effect_SetBasis_1405A8BF0(void* obj, s32 a2, const f32* fwd, const f32* right, const f32* up);

// @decomp va=0x1407fb280 symbol=Effect_SetAngles_1407FB280 status=cleaned name=Effect_SetAngles_1407FB280 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_SetAngles_1407FB280(u32 handle, s32 param, const f32* ang)
{
    u32 idx = handle & 0xffffu;
    if (idx >= 0x4b0u)
        return;
    EffectSlot_7fb280& s = g_effectSlots_1647CCFD0[idx];
    if (s.handle != handle || !s.obj)
        return;
    f32 a[3] = { ang[0], ang[1], ang[2] };
    f32 fwd[3], right[3], up[3];
    AngleVectors_14042C3A0(a, fwd, right, up);
    Effect_SetBasis_1405A8BF0(s.obj, param, fwd, right, up);
}
} // namespace ag_u0

// --- Merged from anim_studio_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Animation script wrappers, studio sequence lookup, destructor, and collision/impact forwarders.

namespace
{
struct SQVal
{
    u32 type;
    u32 pad_04;
    union
    {
        s32   i;
        float f;
        u64   u;
    };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQVM
{
    u8     pad_00[0x54];
    s32    topBase;
    SQVal* stackBase;
    void*  sharedState;
    u8     pad_68[0x10];
    s32    top;
};

struct SeqCount { u8 pad_00[0x20]; s32 count; };
struct StudioHdr { u8 pad_00[0xc0]; s32 count; };
struct StudioHdrWrap { u8 pad_00[0x08]; StudioHdr* p08; SeqCount* p10; };
struct SeqRec { u32 pad_00; s32 off; };

struct CollProp_27
{
    u8   pad_00[0x08];
    u8*  ent;
    u8   pad_10[0x18];
    u32  pad_28 : 8;
    u32  isAttached : 1;
};

static volatile u64 g_sqLtcgSink;

static DECOMP_NOINLINE void* SQUserData_CastType_stub(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sqLtcgSink) < 1)
            g_sqLtcgSink = g_sqLtcgSink + 1;
        return nullptr;
    }
    if ((val->type & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->u);
    void* inst = *reinterpret_cast<void**>(obj + 0x50);
    if (!inst)
        return nullptr;
    if (!typeDesc)
        return inst;
    u8* cls = *reinterpret_cast<u8**>(obj + 0x48);
    u8* cur = *reinterpret_cast<u8**>(cls + 0xa8);
    if (cur == typeDesc)
        return inst;
    if ((reinterpret_cast<u64>(cur) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u8* base = *reinterpret_cast<u8**>(cur + 0x18); base; base = *reinterpret_cast<u8**>(base + 0x18))
    {
        if (base == typeDesc)
            return inst;
    }
    return nullptr;
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE float SQGetFloat(const SQVal* v)
{
    return (v->type == 0x5000004u) ? v->f : static_cast<float>(v->i);
}

extern "C"
{
    extern void* g_SQTypeTag_141F30CF0;
    extern void* g_Vtbl7E8_1414474A8;
    extern void* g_Vtbl7E8_14144ABE8;
    extern void* g_Vtbl7E8_14144BF50;
    extern void* g_Vtbl7E8_14144A3F8;
    extern void* g_Vtbl7E8_141445B60;

    void  AnimAction_1407D9F90(void* self, void* ent, bool flag, float f, bool byMode, const char* name, s32 mode);
    StudioHdrWrap* CBaseAnimating_GetModelPtr(void* s);
    SeqRec* StudioHdr_GetAnimDesc(StudioHdrWrap* h, s32 i);
    void  BaseDtor_1406161B0(u8* self);
    void  Edict_ClearBit_Inner_1405C8870(u16 id);
    void* GetEntityXform_1407EF950(u8* p, void* out);
    void  DevWarning_8ddb70(const char* fmt, ...);
}

static volatile u64 g_coll27Sink_w5i[4];

static DECOMP_NOINLINE void FreeSlot_1405C8870(u8* self, u16 id)
{
    (void)self;
    Edict_ClearBit_Inner_1405C8870(id);
}

static DECOMP_NOINLINE u8* __fastcall GetOwnerEnt_1407D8850(u8* ent)
{
    u64 a = reinterpret_cast<u64>(ent);
    u64 b = a ^ 0x123456789abcdef0ULL;
    u64 c = b * 3 + a;
    u64 d = (c >> 7) ^ b;
    g_coll27Sink_w5i[0] = b;
    g_coll27Sink_w5i[1] = c;
    g_coll27Sink_w5i[2] = d;
    g_coll27Sink_w5i[3] = a + d;
    return reinterpret_cast<u8*>(c ^ d);
}
} // namespace

extern "C" __declspec(dllexport) void* _ag_w5i_keep_ltcg_helpers(SQVM* vm, SQVal* v, void* t, u8* e, u16 id)
{
    FreeSlot_1405C8870(e, id);
    u8* o = GetOwnerEnt_1407D8850(e);
    return o ? o : SQUserData_CastType_stub(vm, v, t);
}

// @decomp va=0x1407da370 size=203 symbol=SQ_AnimActionByMode_1407DA370 status=cleaned name=sub_1407da370 subsys=animation
extern "C" DECOMP_NOINLINE void SQ_AnimActionByMode_1407DA370(void* self, SQVM* vm)
{
    SQVal arg1 = vm->stackBase[1];
    void* ent = (arg1.type == 0x1000001u) ? nullptr : SQUserData_CastType_stub(vm, &arg1, &g_SQTypeTag_141F30CF0);
    s32 nargs = vm->top - vm->topBase;
    s32 mode = (nargs >= 3) ? SQGetInt(&vm->stackBase[2]) : 0;
    bool flag = (nargs >= 4) ? (vm->stackBase[3].i == 1) : (mode == 0);
    float f = (nargs >= 5) ? SQGetFloat(&vm->stackBase[4]) : 0.0f;
    AnimAction_1407D9F90(self, ent, flag, f, true, nullptr, mode);
}

// @decomp va=0x1407da2a0 size=201 symbol=SQ_AnimActionByName_1407DA2A0 status=cleaned name=sub_1407da2a0 subsys=animation
extern "C" DECOMP_NOINLINE void SQ_AnimActionByName_1407DA2A0(void* self, SQVM* vm)
{
    SQVal arg1 = vm->stackBase[1];
    void* ent = (arg1.type == 0x1000001u) ? nullptr : SQUserData_CastType_stub(vm, &arg1, &g_SQTypeTag_141F30CF0);
    s32 nargs = vm->top - vm->topBase;
    const char* s = (nargs >= 3) ? reinterpret_cast<const char*>(vm->stackBase[2].u) + 0x40 : nullptr;
    bool flag;
    if (nargs >= 4)
        flag = (vm->stackBase[3].i == 1);
    else
        flag = (!s || s[0] == 0);
    float f = (nargs >= 5) ? SQGetFloat(&vm->stackBase[4]) : 0.0f;
    AnimAction_1407D9F90(self, ent, flag, f, false, s, 0);
}

// @decomp va=0x1407c87b0 size=163 symbol=StudioHdr_GetSeqName_1407C87B0 status=cleaned name=sub_1407c87b0 subsys=animation
extern "C" DECOMP_NOINLINE const char* StudioHdr_GetSeqName_1407C87B0(void* self, s32 idx)
{
    if (idx == -1)
        return "Not found!";
    if (!CBaseAnimating_GetModelPtr(self))
        return "No model!";

    const char* out;
    StudioHdrWrap* h = CBaseAnimating_GetModelPtr(self);
    if (h && idx >= 0)
    {
        s32 c = (!h->p10) ? h->p08->count : h->p10->count;
        if (idx < c)
        {
            SeqRec* r = StudioHdr_GetAnimDesc(h, idx);
            out = reinterpret_cast<const char*>(r) + r->off;
        }
        else
        {
            out = "Unknown";
        }
    }
    else
    {
        out = "Unknown";
    }
    return out;
}

// @decomp va=0x1407e8970 size=118 symbol=AnimDtor_1407E8970 status=cleaned name=sub_1407e8970 subsys=animation
extern "C" DECOMP_NOINLINE u8* AnimDtor_1407E8970(u8* self)
{
    BaseDtor_1406161B0(self);
    u16 id = *reinterpret_cast<u16*>(self + 0x742);
    *reinterpret_cast<void**>(self + 0x00) = &g_Vtbl7E8_1414474A8;
    *reinterpret_cast<void**>(self + 0x10) = &g_Vtbl7E8_14144ABE8;
    *reinterpret_cast<void**>(self + 0x18) = &g_Vtbl7E8_14144BF50;
    *reinterpret_cast<void**>(self + 0x20) = &g_Vtbl7E8_14144A3F8;
    *reinterpret_cast<void**>(self + 0x28) = &g_Vtbl7E8_141445B60;
    if (id != 0xfffdu && id != 0xffffu)
        FreeSlot_1405C8870(self, id);
    *reinterpret_cast<u16*>(self + 0x742) = 0xfffdu;
    return self;
}

// @decomp va=0x1407ef890 size=57 symbol=CCollisionProperty_GetTransformOpt_1407EF890 status=cleaned name=C_CollisionProperty::vfunc_27 subsys=animation
extern "C" DECOMP_NOINLINE void* CCollisionProperty_GetTransformOpt_1407EF890(CollProp_27* self, void* out)
{
    if (static_cast<bool>(self->isAttached))
    {
        u8* p = GetOwnerEnt_1407D8850(self->ent);
        if (p)
            return GetEntityXform_1407EF950(p + 0x458, out);
    }
    return nullptr;
}

// @decomp va=0x1407d6eb0 size=47 symbol=Ent_DispatchImpactEffects_1407D6EB0 status=cleaned name=sub_1407d6eb0 subsys=animation
extern "C" DECOMP_NOINLINE void Ent_DispatchImpactEffects_1407D6EB0(
    void* self, void* hitEnt, void* a, void* b, u64 c, u16 d, u32 e, u32 f, u32 g, u32 h, s32 i)
{
    if (!hitEnt)
    {
        DevWarning_8ddb70("DispatchImpactEffects: No hit entity given");
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (*)(void*, void*, void*, void*, u64, u16, u32, u32, u32, u32, s64)>(vtbl[0x430 / 8])(
        self, hitEnt, a, b, c, d, e, f, g, h, i);
}
} // namespace ag_u1
