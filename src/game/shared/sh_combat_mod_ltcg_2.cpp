// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from fw5_client_weapon_hit_feedback.cpp ---
namespace src_m0 {
// Applies client damage hit feedback to the active weapon and its owning player UI panels.

namespace
{
struct EventRecord
{
    u8 pad_00[0x7C];
    int m_nDamage7C; // +0x7C
    int m_nDamage80; // +0x80
};

struct CClientEntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    u8 pad[0x14];
};

struct CStringInfo
{
    u8 pad_00[0x1E8];
    const char* m_pszName;
    u8 pad_1F0[0x10];
    u64 m_nLen;
};

struct C_SubObj
{
    struct VTable
    {
        void* pad0[0x550 / 8];
        void (*NotifyHit)(C_SubObj*);
    }* vtable;
};

struct C_OwnerEnt
{
    struct VTable
    {
        void* pad0[0x4B8 / 8];
        bool (*IsSpecial)(C_OwnerEnt*);
        void* pad1[(0x550 - 0x4C0) / 8];
        u8* (*GetPlayerData)(C_OwnerEnt*);
    }* vtable;
};

struct C_Target
{
    u8 pad_00[0x1300];
    u32 m_hOwner;        // +0x1300
    u8 pad_1304[0x16BC];
    u32 m_nSlot;         // +0x29C0
    u8 pad_29C4[0xBC];
    u8* m_pAttachUI;     // +0x2A80
};

struct C_TargetHolder
{
    struct VTable
    {
        void* pad0[0x608 / 8];
        C_Target* (*GetTarget)(C_TargetHolder*);
    }* vtable;
};
} // namespace

extern "C" CClientEntInfo g_Global_141F33F58[];
extern "C" const char g_Global_141324120[];

extern "C" int sub_14066D190(u8* playerData);
extern "C" C_SubObj* sub_14066CF20(u8* playerData);
extern "C" CStringInfo* sub_140B1AFC0_Real(int idx);

static DECOMP_NOINLINE CStringInfo* sub_140B1AFC0(void*, int idx)
{
    return sub_140B1AFC0_Real(idx);
}
extern "C" void sub_1409049E0_Real(void* ui, const char* text, bool flag, bool a6);

static DECOMP_NOINLINE void sub_1409049E0(void* ui, const char* text, bool flag, u64, u64, bool a6)
{
    sub_1409049E0_Real(ui, text, flag, a6);
}
extern "C" __declspec(dllexport) void Keep_9049E0(void* u, const char* t, bool f, u64 a4, u64 a5, bool a6)
{
    sub_1409049E0(u, t, f, a4, a5, a6);
}

static FORCEINLINE u8* LookupEnt(const u32& handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CClientEntInfo* info = &g_Global_141F33F58[handle & 0xFFFF];
    if (info->m_SerialNumber != static_cast<int>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x1409ffd00 symbol=Func_1409FFD00 status=cleaned name=sub_1409ffd00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_1409FFD00(EventRecord* rec, C_TargetHolder* holder)
{
    C_Target* target = holder->vtable->GetTarget(holder);
    C_OwnerEnt* owner = reinterpret_cast<C_OwnerEnt*>(LookupEnt(target->m_hOwner));
    if (!owner || !owner->vtable->IsSpecial(owner))
        return;

    u8* playerData = owner->vtable->GetPlayerData(owner);
    if (sub_14066D190(playerData) == 5)
    {
        C_SubObj* sub = sub_14066CF20(playerData);
        if (sub)
            sub->vtable->NotifyHit(sub);
    }

    u32 slot = target->m_nSlot;
    u8* slotEnt = nullptr;
    if (slot < 3)
    {
        slotEnt = LookupEnt(reinterpret_cast<u32*>(playerData + 0x2848)[slot]);
    }

    if (target->m_pAttachUI && rec->m_nDamage7C > 0)
    {
        CStringInfo* info = sub_140B1AFC0(nullptr, rec->m_nDamage7C);
        const char* text = g_Global_141324120;
        if (info->m_nLen)
            text = info->m_pszName;
        sub_1409049E0(target->m_pAttachUI + 0x820, text, true, 0, 0, true);
    }

    if (slotEnt && rec->m_nDamage80 > 0)
    {
        CStringInfo* info = sub_140B1AFC0(nullptr, rec->m_nDamage80);
        const char* text = g_Global_141324120;
        if (info->m_nLen)
            text = info->m_pszName;
        sub_1409049E0(slotEnt + 0x820, text, true, 0, 0, true);
    }
}
} // namespace src_m0

// --- Merged from fw5_create_client_combat_entity.cpp ---
namespace src_m1 {
// Allocates and initializes a client combat entity instance and attaches it to the creator context.

namespace
{
struct IMemAlloc
{
    struct VTable
    {
        void* pad0;
        void* (*Alloc)(IMemAlloc*, u64 size);
    }* vtable;
};

struct CEntityVTable
{
    void* pad0[0x2E0 / 8];
    void (*PostInit)(void*);
    bool (*Spawn)(void*, int arg1, int arg2);
    void* pad1[(0x328 - 0x2F0) / 8];
    void (*Activate)(void*);
};

struct CClientEntity
{
    CEntityVTable* vtable;       // +0x00
    u8 pad_08[0x08];
    void* m_vtbl10;              // +0x10
    void* m_vtbl18;              // +0x18
    void* m_vtbl20;              // +0x20
    void* m_vtbl28;              // +0x28
    u8 pad_30[0x28];
    u32 m_nFlags58;              // +0x58
    u8 pad_5C[0x3C];
    u32 m_nFlags98;              // +0x98
    u8 pad_9C[0x3BC];
    u8 m_sub458[0x2EA];          // +0x458
    u16 m_nHandle742;            // +0x742
    u8 pad_744[0x2BC];
    u32 m_nZeroA00;              // +0xA00
    u8 pad_A04[0x7C];            // total size 0xA80
};

struct CNetworkableVTable
{
    void* pad0[0x10 / 8];
    void (*Release)(void*);
};

struct CCreatorCtx
{
    u8 pad_00[0x10];
    void* m_pResult;             // +0x10
};
} // namespace

extern "C" int g_Global_14D4138EC;
extern "C" IMemAlloc* g_Global_14D40B538;
extern "C" void* g_Global_1414AF690;
extern "C" void* g_Global_1414B0218;
extern "C" void* g_Global_1414ACFC0;
extern "C" void* g_Global_1414B1E58;
extern "C" void* g_Global_1414B0200;

extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void sub_14119FFD0(void* dst, int val, u64 size);
extern "C" void sub_1406161B0(CClientEntity* ent);
extern "C" void sub_1405C8870_Real(u16 prev);

static DECOMP_NOINLINE void sub_1405C8870(CClientEntity*, u16 prev)
{
    sub_1405C8870_Real(prev);
}
extern "C" void sub_1407D57A0(CClientEntity* ent, CCreatorCtx* ctx);
extern "C" void sub_1407F17D0(void* sub);
extern "C" void sub_1409CBDA0(CClientEntity* ent);

// @decomp va=0x1409cbfe0 symbol=Func_1409CBFE0 status=cleaned name=sub_1409cbfe0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Func_1409CBFE0(CCreatorCtx* ctx)
{
    ++g_Global_14D4138EC;

    IMemAlloc* alloc = g_Global_14D40B538;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_Global_14D40B538 = alloc;
    }

    CClientEntity* ent = reinterpret_cast<CClientEntity*>(alloc->vtable->Alloc(alloc, 0xA80));
    sub_14119FFD0(ent, 0, 0xA80);

    if (ent)
    {
        sub_1406161B0(ent);
        u16 prev = ent->m_nHandle742;
        ent->vtable = reinterpret_cast<CEntityVTable*>(&g_Global_1414AF690);
        ent->m_nZeroA00 = 0;
        ent->m_vtbl10 = &g_Global_1414B0218;
        ent->m_vtbl18 = &g_Global_1414ACFC0;
        ent->m_vtbl20 = &g_Global_1414B1E58;
        ent->m_vtbl28 = &g_Global_1414B0200;

        if (prev != 0xFFFFu && prev != 0xFFFDu)
            sub_1405C8870(ent, prev);
        ent->m_nHandle742 = 0xFFFDu;
    }

    --g_Global_14D4138EC;

    if (!ent)
        return ctx->m_pResult;

    sub_1407D57A0(ent, ctx);
    if (ent->vtable->Spawn(ent, 0, 0))
    {
        ent->m_nFlags98 |= 0x20000u;
        ent->m_nFlags58 |= 0x40000u;
        ent->vtable->Activate(ent);
        ent->vtable->PostInit(ent);
        sub_1407F17D0(ent->m_sub458);
        sub_1409CBDA0(ent);
    }
    else
    {
        CNetworkableVTable* netVtbl = *reinterpret_cast<CNetworkableVTable**>(&ent->m_vtbl18);
        netVtbl->Release(&ent->m_vtbl18);
    }
    return ctx->m_pResult;
}
} // namespace src_m1

// --- Merged from fw5_fp_proxy_cache_attachments.cpp ---
namespace src_m2 {
// C_PredictedFirstPersonProxy post-model-change hook: caches key attachments and traversal pose parameters.

namespace
{
struct IClientRenderable
{
    struct VTable
    {
        void* pad0[0x58 / 8];
        void* (*GetModel)(IClientRenderable*);
        void* pad1[(0xD0 - 0x60) / 8];
        int (*LookupAttachment)(IClientRenderable*, const char* pAttachmentName);
    }* vtable;
};

struct C_PredictedFirstPersonProxy
{
    u8 pad_00[0x10];
    IClientRenderable m_renderable; // +0x10
    u8 pad_18[0x10C8];
    void* m_pStudioHdr;             // +0x10E0
    u8 pad_10E8[0x258];
    int m_iAttachRef;               // +0x1340
    int m_iAttachCamera;            // +0x1344
    int m_iAttachCameraBase;        // +0x1348
    int m_iAttachGrappleRope;       // +0x134C
    int m_iPoseTraversalPitch;      // +0x1350
    int m_iPoseTraversalYaw;        // +0x1354
};
} // namespace

extern "C" void sub_1405FC7D0(C_PredictedFirstPersonProxy* self);
extern "C" void sub_1407CA870(C_PredictedFirstPersonProxy* self);
extern "C" int sub_1405FA2B0_Real(void* pStudioHdr, const char* name);

static DECOMP_NOINLINE int sub_1405FA2B0(C_PredictedFirstPersonProxy*, void* pStudioHdr, const char* name)
{
    return sub_1405FA2B0_Real(pStudioHdr, name);
}

static FORCEINLINE void* EnsureStudioHdr(C_PredictedFirstPersonProxy* self)
{
    if (!self->m_pStudioHdr && self->m_renderable.vtable->GetModel(&self->m_renderable))
        sub_1407CA870(self);
    return self->m_pStudioHdr;
}

// @decomp va=0x1409c9560 symbol=Func_1409C9560 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_75 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_1409C9560(C_PredictedFirstPersonProxy* self)
{
    sub_1405FC7D0(self);

    if (EnsureStudioHdr(self))
    {
        self->m_iAttachRef = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "ref");
        self->m_iAttachCamera = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "camera");
        self->m_iAttachCameraBase = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "camera_base");
        int rope = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "grapple_rope");
        self->m_iAttachGrappleRope = rope;
        if (rope <= 0)
        {
            self->m_iAttachGrappleRope = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "l_hand");
        }

        void* hdr1 = EnsureStudioHdr(self);
        self->m_iPoseTraversalPitch = sub_1405FA2B0(self, hdr1, "traversalPitch");
        void* hdr2 = EnsureStudioHdr(self);
        self->m_iPoseTraversalYaw = sub_1405FA2B0(self, hdr2, "traversalYaw");
    }
    else
    {
        self->m_iPoseTraversalPitch = -1;
        self->m_iPoseTraversalYaw = -1;
        self->m_iAttachRef = 0;
        self->m_iAttachCamera = 0;
        self->m_iAttachCameraBase = 0;
        self->m_iAttachGrappleRope = 0;
    }
}
} // namespace src_m2

// --- Merged from zq2s_offset_transform.cpp ---
namespace src_m3 {
extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct Vector
{
    float x, y, z;
};

struct Matrix
{
    float rows[3][4];
};

struct TransformOffsets
{
    Vector position;
    Vector angles;
    byte reserved[0x7c - 2 * sizeof(Vector)];
    Vector positionOffset;
    Vector angleOffset;
};

static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

extern "C" __declspec(align(16)) const float g_TranslationMask_14130D920[4];

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

extern "C" const __m128i g_QuadrantParity_1415BCD60;
extern "C" const __m128i g_QuadrantSign_1415BCDB0;
extern "C" const __m128 g_AngleScale_1415BD260;
extern "C" const __m128 g_QuarterTurnScale_1415BDA30;
extern "C" const __m128 g_Sine0_1415BDD80;
extern "C" const __m128 g_Sine1_1415BD320;
extern "C" const __m128 g_Sine2_1415BDE10;
extern "C" const __m128 g_Sine3_1415BD560;
extern "C" const __m128 g_Cosine0_1415BD220;
extern "C" const __m128 g_Cosine1_1415BDD90;
extern "C" const __m128 g_Cosine2_1415BD3C0;
extern "C" const __m128 g_Cosine3_1415BDDE0;
extern "C" const __m128 g_One_141312BB0;
extern "C" const __m128 g_MatrixSigns0_141312BE0;
extern "C" const __m128 g_MatrixSigns1_141312C30;

static DECOMP_NOINLINE void AngleMatrix_14042CFC0(const Vector* angles, Matrix* matrix)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(angles)));
    __m128 degrees = _mm_movelh_ps(xy, _mm_load_ss(&angles->z));
    __m128 turns = _mm_mul_ps(_mm_mul_ps(degrees, g_AngleScale_1415BD260), g_QuarterTurnScale_1415BDA30);
    __m128i nearest = _mm_cvtps_epi32(turns);
    __m128i sinSign = _mm_slli_epi32(_mm_and_si128(nearest, g_QuadrantSign_1415BCDB0), 30);
    __m128i cosSign = _mm_slli_epi32(_mm_and_si128(_mm_add_epi32(nearest, g_QuadrantParity_1415BCD60),
                                                  g_QuadrantSign_1415BCDB0), 30);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(nearest, g_QuadrantParity_1415BCD60),
                                                  _mm_setzero_si128()));
    __m128 offset = _mm_sub_ps(turns, _mm_cvtepi32_ps(nearest));
    __m128 square = _mm_mul_ps(offset, offset);
    __m128 sin = _mm_add_ps(_mm_mul_ps(g_Sine0_1415BDD80, square), g_Sine1_1415BD320);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine2_1415BDE10);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine3_1415BD560);
    sin = _mm_add_ps(_mm_mul_ps(sin, offset), offset);
    __m128 cos = _mm_add_ps(_mm_mul_ps(g_Cosine0_1415BD220, square), g_Cosine1_1415BDD90);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine2_1415BD3C0);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine3_1415BDDE0);
    cos = _mm_sub_ps(g_One_141312BB0, _mm_sub_ps(square, _mm_mul_ps(cos, square)));
    __m128 sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(mask, sin), _mm_andnot_ps(mask, cos)), _mm_castsi128_ps(sinSign));
    __m128 cosine = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, sin), _mm_and_ps(mask, cos)), _mm_castsi128_ps(cosSign));

    __m128 pitchRoll = _mm_shuffle_ps(sine, cosine, 0x88);
    __m128 axes = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitchRoll), 0x82));
    __m128 high = _mm_movehl_ps(cosine, sine);
    __m128 factors = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x63));
    __m128 diagonals = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x49)),
                                  g_MatrixSigns0_141312BE0);
    __m128 sineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sine), 0x55));
    __m128 cosineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(cosine), 0x55));
    __m128 products = _mm_mul_ps(axes, factors);
    _mm_storeu_ps(matrix->rows[0], _mm_sub_ps(_mm_mul_ps(cosineYaw, products), _mm_mul_ps(sineYaw, diagonals)));
    _mm_storeu_ps(matrix->rows[1], _mm_add_ps(_mm_mul_ps(cosineYaw, diagonals), _mm_mul_ps(sineYaw, products)));
    __m128 last = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(axes), 0x4e));
    _mm_storeu_ps(matrix->rows[2], _mm_xor_ps(_mm_mul_ps(last, factors), g_MatrixSigns1_141312C30));
}

static DECOMP_NOINLINE void MatrixInverse_14042B470(const Matrix* in, Matrix* out)
{
    out->rows[0][0] = in->rows[0][0];
    out->rows[0][1] = in->rows[1][0];
    out->rows[0][2] = in->rows[2][0];
    out->rows[1][0] = in->rows[0][1];
    out->rows[1][1] = in->rows[1][1];
    out->rows[1][2] = in->rows[2][1];
    out->rows[2][0] = in->rows[0][2];
    out->rows[2][1] = in->rows[1][2];
    out->rows[2][2] = in->rows[2][2];
    out->rows[0][3] = -(out->rows[0][0] * in->rows[0][3] + out->rows[0][1] * in->rows[1][3] + out->rows[0][2] * in->rows[2][3]);
    out->rows[1][3] = -(out->rows[1][0] * in->rows[0][3] + out->rows[1][1] * in->rows[1][3] + out->rows[1][2] * in->rows[2][3]);
    out->rows[2][3] = -(out->rows[2][0] * in->rows[0][3] + out->rows[2][1] * in->rows[1][3] + out->rows[2][2] * in->rows[2][3]);
}

static DECOMP_NOINLINE void ConcatTransforms_14042C060(const Matrix* left, const Matrix* right, Matrix* result)
{
    __m128 mask = _mm_load_ps(g_TranslationMask_14130D920);
    __m128 j = LoadRow(left->rows[1]);
    __m128 i = LoadRow(left->rows[0]);
    __m128 k = LoadRow(left->rows[2]);
    __m128 b = LoadRow(right->rows[1]);
    __m128 c = LoadRow(right->rows[2]);
    __m128 a = LoadRow(right->rows[0]);
    _mm_storeu_ps(result->rows[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(result->rows[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(result->rows[2], MultiplyRow(k, a, b, c, mask));
}
}

extern "C" __declspec(dllexport) void KeepOffsetHelpers(Vector* a, Matrix* m, Matrix* out)
{
    AngleMatrix_14042CFC0(a, m);
    MatrixInverse_14042B470(m, out);
    ConcatTransforms_14042C060(m, out, out);
}

// @decomp va=0x140a08e20 symbol=ComposeOffsetTransform_140A08E20 status=cleaned name=ComposeOffsetTransform subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ComposeOffsetTransform_140A08E20(
    const TransformOffsets* offsets, const Vector* origin, const Vector* angles, Matrix* result)
{
    struct Matrices { Matrix input, rotation, inverse; } matrices;
    AngleMatrix_14042CFC0(angles, &matrices.input);
    matrices.input.rows[0][3] = origin->x;
    matrices.input.rows[1][3] = origin->y;
    matrices.input.rows[2][3] = origin->z;
    MatrixInverse_14042B470(&matrices.input, &matrices.inverse);

    const Vector combinedAngles = {
        offsets->angleOffset.x + offsets->angles.x,
        offsets->angleOffset.y + offsets->angles.y,
        offsets->angleOffset.z + offsets->angles.z
    };
    AngleMatrix_14042CFC0(&combinedAngles, &matrices.rotation);
    __m128 mask = _mm_load_ps(g_TranslationMask_14130D920);
    __m128 j = LoadRow(matrices.rotation.rows[1]);
    __m128 i = LoadRow(matrices.rotation.rows[0]);
    __m128 k = LoadRow(matrices.rotation.rows[2]);
    __m128 b = LoadRow(matrices.inverse.rows[1]);
    __m128 c = LoadRow(matrices.inverse.rows[2]);
    __m128 a = LoadRow(matrices.inverse.rows[0]);
    _mm_storeu_ps(result->rows[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(result->rows[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(result->rows[2], MultiplyRow(k, a, b, c, mask));
    ConcatTransforms_14042C060(&matrices.input, result, result);
    float x = (offsets->positionOffset.x + offsets->position.x) + result->rows[0][3];
    float z = (offsets->positionOffset.z + offsets->position.z) + result->rows[2][3];
    float y = (offsets->positionOffset.y + offsets->position.y) + result->rows[1][3];
    result->rows[2][3] = z;
    result->rows[0][3] = x;
    result->rows[1][3] = y;
}
} // namespace src_m3

// --- Merged from zq2s_weapon_settings_fields.cpp ---
namespace src_m4 {
namespace WeaponSettings
{
struct Entry
{
    u16 type, name;
    u32 data;
};

struct Table
{
    const char* name;
    byte pad[0x24];
    int count;
    int stride;
    byte reserved[12];
    Table* layouts;
};

struct Field
{
    u32 offset;
    int expected;
    const char* name;
    Field* next;
};

struct Finder
{
    void* methods;
    const char* name;
    Table* table;
    int index;
    u32 offset;
    int count;
    int stride;
    Finder* child;
    Finder* next;
    Field* fields;
};

struct Settings
{
    void* reserved;
    Table* layout;
};
extern "C" Entry* WeaponTable_Find_140FB3E00(const Table*, const char*);
extern "C" const char* g_types_14131FDF0[];
extern "C" void Error_140464C60(const char*, ...);
}
using namespace WeaponSettings;

// @decomp va=0x140fb2d00 symbol=InitSettingsFields_140FB2D00 status=cleaned name=SettingsFieldLookup<10>::SettingsFieldLookupInit subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitSettingsFields_140FB2D00(Finder* self, Finder* parent, Settings* settings)
{
    if (parent)
    {
        const char* name = self->name;
        Entry* entry = WeaponTable_Find_140FB3E00(parent->table, name);
        if (!entry)
            Error_140464C60("Couldn't find array named \"%s\" nested inside \"%s\"\n", name, settings->layout->name);
        if (entry->type != 8 && entry->type != 9)
            Error_140464C60("Field \"%s\" is of type %s, but settings header finder requested type array (settings layout \"%s\")\n",
                            self->name, g_types_14131FDF0[entry->type], settings->layout->name);
        u32 offset = entry->data & 0xffffff;
        self->table = &parent->table->layouts[entry->data >> 24];
        if (self->index >= 0)
        {
            if (entry->type != 8)
                Error_140464C60("Field \"%s\" is a dynamic array, but settings header finder requested a specific array index (dynamic array lookup can only be done at runtime) (settings layout \"%s\")\n",
                                self->name, settings->layout->name);
            u32 stride = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->table->stride));
            self->offset = self->index * stride + offset;
            self->count = 1;
            self->stride = self->table->stride;
        }
        else
        {
            self->offset = offset;
            self->count = self->table->count;
            self->stride = self->table->stride;
            if (entry->type == 9)
                self->offset |= 0x80000000;
        }
    }
    else
    {
        self->table = settings->layout;
        self->offset = 0;
        self->count = self->table->count;
        self->stride = self->table->stride;
    }
    for (Field* field = self->fields; field; field = field->next)
    {
        const char* name = field->name;
        Entry* entry = WeaponTable_Find_140FB3E00(self->table, name);
        u16 type;
        if (!entry)
        {
            field->offset = ~0u;
            Error_140464C60("Couldn't find field \"%s\" in settings layout \"%s\"", name, settings->layout->name);
        }
        else
        {
            type = entry->type;
            field->offset = entry->data & 0xffffff;
        }
        if (field->expected != type && !(type == 6 && field->expected == 7))
            Error_140464C60("Field \"%s\" is of type %s, but settings field finder expects type %s (settings layout \"%s\")",
                            field->name, g_types_14131FDF0[type], g_types_14131FDF0[field->expected], settings->layout->name);
    }
    for (Finder* child = self->child; child; child = child->next)
        InitSettingsFields_140FB2D00(child, self, settings);
}
} // namespace src_m4

// --- Merged from zqwc_ai_settings.cpp ---
namespace src_m5 {
// Weapons and combat: loads AI KeyValues settings from disk.

namespace CombatAISettings
{
struct Record
{
    byte data[0x1ac0];
    void* values;

    template<typename T>
    FORCEINLINE T& Field(int offset) { return *reinterpret_cast<T*>(data + offset); }
};
struct RecordArray
{
    Record* data;
    s64 capacity, grow;
    s32 count;
};
struct Allocator
{
    void (**methods)(Allocator*, void*);
};
struct KeyValues
{
    u32 id : 24;
    u32 low : 8;
    u32 pad;
    void* values[3];
    u64 extra;
    union { u32 type; struct { u16 flags; u16 high; }; };
    KeyValues* next;
    KeyValues* children;
    KeyValues* chain;
    void* reserved;
};

struct System
{
    struct Methods
    {
        void* reserved0;
        void* (*Alloc)(System*, size_t);
        void (*Free)(System*, KeyValues*);
        void* reserved3;
        const char* (*Name)(System*, int);
        void* reserved5[5];
        int (*Intern)(System*, int*, const char*, bool);
    }* methods;
};

static_assert(sizeof(KeyValues) == 0x50, "KeyValues layout");

using Callback = void (*)(KeyValues*, const char*);
using Filter = bool (*)(const char*);
extern "C" System g_System_141F105C0;
extern "C" byte* g_FileSystem_14D4ECC48;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void DestroyKeyValues_140473210(KeyValues*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" bool LoadFile_140473670(KeyValues*, void*, const char*, const char*, Filter);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" bool Filter_1409EEC00(const char*);

static FORCEINLINE KeyValues* Create(const char* name, int& index)
{
    auto* kv = static_cast<KeyValues*>(g_System_141F105C0.methods->Alloc(&g_System_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->id = 0;
        kv->low = 0;
        kv->type = 0;
        kv->children = nullptr;
        kv->next = nullptr;
        kv->chain = nullptr;
        kv->values[0] = nullptr;
        kv->values[1] = nullptr;
        kv->values[2] = nullptr;
        index = -1;
        int symbol = g_System_141F105C0.methods->Intern(&g_System_141F105C0, &index, name, true);
        kv->id = index;
        kv->low = symbol;
        kv->high = symbol >> 8;
    }
    return kv;
}

static FORCEINLINE void Release(KeyValues* kv)
{
    if (kv)
    {
        DestroyKeyValues_140473210(kv);
        g_System_141F105C0.methods->Free(&g_System_141F105C0, kv);
    }
}

static FORCEINLINE void* FileSystem()
{
    return g_FileSystem_14D4ECC48 ? g_FileSystem_14D4ECC48 + 8 : nullptr;
}

static DECOMP_NOINLINE void LoadSettings_1409EE8B0(const char* type, const char* path, int, Callback callback, bool release)
{
    int index;
    char classes[260];
    Format_14047CBE0(classes, sizeof(classes), "%s/%s", path, "classes.txt");
    KeyValues* list = Create(classes, index);
    if (!LoadFile_140473670(list, FileSystem(), classes, "GAME", nullptr))
        Error_140464C60("Unable to load %s settings file %s", type, classes);
    else if (list)
    {
        for (KeyValues* item = list->children; item; item = item ? item->next : nullptr)
        {
            if (Compare_140466D30(g_System_141F105C0.methods->Name(&g_System_141F105C0, (item->high << 8) | item->low), "import"))
                continue;
            char file[260];
            Format_14047CBE0(file, sizeof(file), "%s/%s", path, GetString_140474AE0(item, nullptr, ""));
            KeyValues* data = Create(file, index);
            if (!LoadFile_140473670(data, FileSystem(), file, "GAME", Filter_1409EEC00))
                Error_140464C60("Failed to load %s settings file '%s'\n", type, file);
            callback(data, file);
            if (release)
                Release(data);
        }
    }
    Release(list);
}

extern "C" RecordArray g_Settings_16570C5C0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ClearRecordArray_140A1D9C0(RecordArray*);
extern "C" void GrowRecords_140A1DA70(RecordArray*, int);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void InitDefaults_1409C6E00(Record*);
extern "C" void ReadSettings_1409C7580(KeyValues*, const char*);

// @decomp va=0x1409c79e0 symbol=InitAISettings_1409C79E0 status=cleaned name=InitAISettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitAISettings_1409C79E0()
{
    RecordArray& records = g_Settings_16570C5C0;
    ClearRecordArray_140A1D9C0(&records);
    if (records.grow >= 0)
    {
        if (records.data)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            Record* data = records.data;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                data = records.data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods[5](allocator, data);
            records.data = nullptr;
        }
        records.capacity = 0;
    }
    int index = records.count;
    GrowRecords_140A1DA70(&records, 1);
    Clear_14119FFD0(records.data + index, 0, sizeof(Record));
    Record& defaults = records.data[records.count - 1];
    defaults.Field<int>(0x960) = 100;
    defaults.Field<float>(0x97c) = 150.f;
    defaults.Field<float>(0x980) = 1000.f;
    defaults.Field<float>(0x984) = 150.f;
    defaults.Field<float>(0x988) = 180.f;
    defaults.Field<float>(0x98c) = 120.f;
    defaults.Field<float>(0x990) = 90.f;
    defaults.Field<float>(0x994) = 150.f;
    defaults.Field<float>(0x998) = 180.f;
    defaults.Field<float>(0x99c) = 120.f;
    defaults.Field<float>(0x9a0) = 90.f;
    defaults.Field<float>(0x9a4) = 150.f;
    defaults.Field<float>(0x9a8) = 180.f;
    defaults.Field<float>(0x9ac) = 120.f;
    defaults.Field<float>(0x9b0) = 90.f;
    defaults.Field<float>(0x968) = -10.f;
    defaults.Field<float>(0xa28) = 15.f;
    defaults.Field<float>(0xa2c) = 15.f;
    defaults.Field<float>(0xa30) = 10.f;
    defaults.Field<float>(0xa34) = 20.f;
    defaults.Field<float>(0xa38) = 10.f;
    defaults.Field<float>(0xa3c) = 20.f;
    defaults.Field<float>(0xa40) = 64.f;
    defaults.Field<bool>(0xc5c) = false;
    defaults.Field<int>(0xd9c) = 0;
    defaults.Field<int>(0xf8c) = 19;
    defaults.Field<int>(0xf90) = 19;
    defaults.Field<u64>(0x14a8) = 0;
    defaults.Field<float>(0x16b0) = 60.f;
    defaults.Field<float>(0x16e8) = 1.f;
    defaults.Field<u16>(0x16fc) = 0;
    defaults.Field<float>(0x17dc) = 60.f;
    defaults.Field<float>(0x17e4) = 120.f;
    defaults.Field<float>(0x17ec) = 1000.f;
    defaults.Field<int>(0x17f0) = 10;
    defaults.Field<float>(0x1ab8) = 180.f;
    InitDefaults_1409C6E00(&defaults);
    LoadSettings_1409EE8B0("AI", "scripts/aisettings", 0, ReadSettings_1409C7580, false);
}
}

namespace ClientWeaponSetup {

struct ConVar {
    u8 pad0[0x6C];
    int m_nValue; // +0x6C
};

struct ClientState {
    u8 pad0[0x18];
    u8 m_bFlag18; // +0x18
    u8 m_bFlag19; // +0x19
};

struct GameMode {
    u8 pad0[0x3C];
    int m_nMode; // +0x3C
};

struct IClientMgr {
    struct Methods {
        void* reserved[0x6A0/8];
        bool (*IsReady)(IClientMgr*);
        void* rest[(0xB90-0x6A8)/8];
        void (*SetMode)(IClientMgr*, bool);
    }* methods;
    void SetMode(bool b) { methods->SetMode(this,b); }
    bool IsReady() { return methods->IsReady(this); }
};

struct TrackedObj {
    u8 pad0[0x04];
    u16 m_wFlag4;       // +0x04
    u8 pad06[0xB2];
    u8 m_buf[0x168];    // +0xB8
    u8 pad220[0x10];
    u64 slots[5];
};

struct TableElem {
    u8 pad0[0x10];
    TrackedObj* m_pObj; // +0x10
};

struct IParticleSys {
    struct Methods {
        void* reserved[8];
        void (*Precache)(IParticleSys*,void*,int,const char*);
    }* methods;
    void Precache(void* p, int a, const char* name) { methods->Precache(this,p,a,name); }
};

struct ITracerSys {
    struct Methods {
        void* reserved[8];
        void (*Precache)(ITracerSys*,int,const char*,int,void*);
    }* methods;
    void Precache(int a, const char* name, int b, void* c) { methods->Precache(this,a,name,b,c); }
};

extern "C" void sub_1407ECA50();
extern "C" void sub_1408A2540();
extern "C" void ReloadA_1408DFFC0();
extern "C" void ReloadE_1408E1150();
extern "C" void ReloadDefinitions_1408E9C40(bool full, bool rumble);


extern "C" void ReadTurretSettings_1409FA6A0(CombatAISettings::KeyValues*, const char*);
extern "C" GameMode*    g_Mode_14171F448;
extern "C" ClientState* g_Global_141720698;
extern "C" ConVar*      g_Global_141744268;
extern "C" u8           g_Global_141875628[];
extern "C" u64          g_Global_142302FE0;
extern "C" u64          g_Global_142302FE8;
extern "C" u64          g_Global_142302FF0;
extern "C" u64          g_Global_142302FF8;
extern "C" ConVar*      g_Global_142317358;
extern "C" TableElem*   g_Slots_142327DE8;
extern "C" u16          g_Count_142327E02;
extern "C" IParticleSys* g_Global_14D40B2F8;
extern "C" ITracerSys*  g_Global_14D414768;
extern "C" IClientMgr*  g_ClientManager_14D415040;
extern "C" int          g_TurretCount_14D4E6D18;
extern "C" u32          g_Global_14D4E6D1C;
extern "C" u32          g_Global_14D4E6D28;
extern "C" u8           g_LoadedA_14D4E6F5A;
extern "C" u8           g_LoadedE_14D4E6F5B;
extern "C" u32          g_Global_14D4EB6B8;
extern "C" u64          g_Global_166EEDFB0;
extern "C" bool         g_TurretMode3_168590DF3;

struct __declspec(align(16)) TurretGlobals {
    u8 m_s00[0x50];     // 1693EDC00
    u8 m_s50[0x50];     // 1693EDC50
    u8 m_sA0[0x50];     // 1693EDCA0
    u32 m_dF0;          // 1693EDCF0
    float m_fF4;        // 1693EDCF4
    float m_fF8;        // 1693EDCF8
    float m_fFC;        // 1693EDCFC
    float m_f100;       // 1693EDD00
    u32 m_d104;         // 1693EDD04
    float m_f108;       // 1693EDD08
    float m_f10C;       // 1693EDD0C
    float m_f110;       // 1693EDD10
    u32 m_d114;         // 1693EDD14
    u64 m_q118;         // 1693EDD18
    __m128i m_q120;      // 1693EDD20
    u32 m_d130;         // 1693EDD30
};
extern "C" TurretGlobals g_TurretDefaults_1693EDC00;
extern "C" u64   g_Global_1696E8D80;

} // namespace ClientWeaponSetup

using namespace ClientWeaponSetup;

// @decomp va=0x14082b290 symbol=InitClientWeapons_14082B290 status=cleaned name=InitClientWeapons subsys=client_entities
extern "C" DECOMP_NOINLINE void InitClientWeapons_14082B290()
{
    ClientState* cs = g_Global_141720698;
    bool bVal = (g_Global_142317358->m_nValue != 0);
    cs->m_bFlag19 = 0;
    cs->m_bFlag18 = bVal;
    g_Global_142302FE0 = 0;
    g_Global_142302FE8 = 0;
    g_Global_142302FF0 = 0;
    g_Global_142302FF8 = 0;

    auto* client = g_ClientManager_14D415040;
    auto* mode = g_Mode_14171F448;
    _ReadBarrier();
    client->SetMode(mode->m_nMode == 3);
    sub_1408A2540();

    u64 count = g_Count_142327E02;
    for (s64 i = 0; i < (s64)count; ++i) {
        TrackedObj* obj = g_Slots_142327DE8[(u16)i].m_pObj;
        obj->m_wFlag4 = 0;
        CombatAISettings::Clear_14119FFD0(obj->m_buf, 0, sizeof(obj->m_buf));
        std::memset(obj->slots, 0, sizeof(obj->slots));
    }

    if (g_Global_141744268->m_nValue != 0 && g_Global_166EEDFB0 != g_Global_1696E8D80) {
        g_Global_1696E8D80 = g_Global_166EEDFB0;
        ReloadDefinitions_1408E9C40(false, false);
    }

    g_Global_14D40B2F8->Precache(g_Global_141875628, 2, "ParticleTracer");
    g_Global_14D414768->Precache(0, "weapon_tracers", -1, 0);

    if (!g_LoadedA_14D4E6F5A)
        ReloadA_1408DFFC0();

    g_Global_14D4E6D28 = 0;
    g_Global_14D4E6D1C = 0;
    g_LoadedE_14D4E6F5B = 0;
    g_Global_14D4EB6B8 = 0;

    ReloadE_1408E1150();
    sub_1407ECA50();

    if (g_ClientManager_14D415040->IsReady())
        return;

    CombatAISettings::InitAISettings_1409C79E0();

    bool bMode3 = (g_Mode_14171F448->m_nMode == 3);
    if (g_TurretCount_14D4E6D18 > 0 && bMode3 == g_TurretMode3_168590DF3)
        return;

    g_TurretDefaults_1693EDC00.m_f108 = 0.5f;
    g_TurretDefaults_1693EDC00.m_f10C = 2.0f;
    g_TurretDefaults_1693EDC00.m_f110 = 0.1f;
    g_TurretDefaults_1693EDC00.m_dF0 = 0;
    g_TurretDefaults_1693EDC00.m_fF4 = 1.0f;
    g_TurretDefaults_1693EDC00.m_fF8 = 1.0f;
    g_TurretDefaults_1693EDC00.m_fFC = 1.0f;
    g_TurretDefaults_1693EDC00.m_f100 = 1.0f;
    g_TurretDefaults_1693EDC00.m_d104 = 0;
    g_TurretDefaults_1693EDC00.m_d114 = 0;
    g_TurretDefaults_1693EDC00.m_s00[0] = 0;
    g_TurretDefaults_1693EDC00.m_s50[0] = 0;
    g_TurretDefaults_1693EDC00.m_sA0[0] = 0;
    g_TurretDefaults_1693EDC00.m_q118 = 0;
    g_TurretDefaults_1693EDC00.m_d130 = 0;
    g_TurretDefaults_1693EDC00.m_q120 = _mm_setzero_si128();
    g_TurretCount_14D4E6D18 = 1;
    CombatAISettings::LoadSettings_1409EE8B0("turret", "scripts/turrets", 0, ReadTurretSettings_1409FA6A0, true);
    g_TurretMode3_168590DF3 = bMode3;
}
} // namespace src_m5

// --- Merged from zqwc_callback.cpp ---
namespace src_m6 {
// Prepares weapon event arguments and dispatches a single-event script callback.

namespace WeaponCallbacks
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Object
{
    u64 tag;
    Ref* ref;
};
struct VM
{
    byte pad[0x60];
    byte* shared;
    byte pad2[0x10];
    u32 top;
    byte pad3[0xc];
    Object* stack;

    FORCEINLINE void Pop()
    {
        unsigned index = top - 1;
        top = index;
        u64 address;
        _addcarry_u64(0, u64(index) * sizeof(Object), u64(stack), &address);
        Object& value = *reinterpret_cast<Object*>(address);
        u32 type = value.tag;
        value.tag = 0x1000001;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
        {
            Ref* ref = value.ref;
            value.ref = nullptr;
            _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
            if (!ref->refs)
                ref->Release();
        }
        else
            value.ref = nullptr;
    }
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    byte pad[0x1678];
    void* callbacks[1];
};
struct Event
{
    byte pad[8];
    int method;
    byte first[12], second[16];
    int value;
    int reserved;
    byte mode;
};

extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172C944[][6];
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void Prepare_14100B0C0(void*, void*, byte, int, int);

static FORCEINLINE int Callback(Weapon* self, int method)
{
    short kind = 0;
    ScriptArg result;
    result.type = 0;
    void* data = nullptr;
    result.object = nullptr;
    if (self->callbacks[method])
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[method][0], 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        VM* vm = g_ScriptVM_14D4EA680->vm;
        Object object = vm->stack[vm->top - 1];
        ScriptArg args[2];
        args[0].object = self ? ScriptHandle_140B5EB70(self) : nullptr;
        args[0].type = 0x230000;
        args[1].object = &object;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, self->callbacks[method], args, 2, &result, nullptr);
        kind = result.kind;
        data = result.object;
    }
    for (int remaining = 1; remaining > 0; --remaining)
        g_ScriptVM_14D4EA680->vm->Pop();
    int answer = 1;
    if (kind)
    {
        switch (kind)
        {
        case 0: answer = 0; break;
        case 1: answer = int(result.number); break;
        case 5: answer = result.integer; break;
        case 6: answer = result.value; break;
        }
    }
    if (kind == 0x23 && (*static_cast<int*>(data) & 0x8000000))
        Unlink_140B34440(g_ScriptVM_14D4EA680->vm->shared + 0x4050, data);
    if (result.flags & 1)
    {
        switch (kind)
        {
        case 0x22:
        case 0x29: Free_14117FCF0(data, 1); break;
        case 0x23: Free_14117FCF0(data, 8); break;
        }
    }
    return answer;
}

// @decomp va=0x14100b230 symbol=DispatchEvent_14100B230 status=cleaned name=DispatchEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int DispatchEvent_14100B230(Weapon* self, Event* event)
{
    Prepare_14100B0C0(event->first, event->second, event->mode, event->value, 0);
    return Callback(self, event->method);
}
}
} // namespace src_m6

// --- Merged from zqwc_callback_pair.cpp ---
namespace src_m7 {
// Prepares paired weapon event arguments, updates state, and dispatches the callback.

namespace WeaponCallbacks
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Object
{
    u64 tag;
    Ref* ref;
};
struct VM
{
    byte pad[0x60];
    byte* shared;
    byte pad2[0x10];
    u32 top;
    byte pad3[0xc];
    Object* stack;

    FORCEINLINE void Pop()
    {
        unsigned index = top - 1;
        top = index;
        u64 address;
        _addcarry_u64(0, u64(index) * sizeof(Object), u64(stack), &address);
        Object& value = *reinterpret_cast<Object*>(address);
        u32 type = value.tag;
        value.tag = 0x1000001;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
        {
            Ref* ref = value.ref;
            value.ref = nullptr;
            _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
            if (!ref->refs)
                ref->Release();
        }
        else
            value.ref = nullptr;
    }
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    byte pad[0x1678];
    void* callbacks[1];
};
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172C944[][6];
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void Prepare_14100B0C0(void*, void*, byte, int, int);

static FORCEINLINE int Callback(Weapon* self, int method)
{
    short kind = 0;
    ScriptArg result;
    result.type = 0;
    void* data = nullptr;
    result.object = nullptr;
    if (self->callbacks[method])
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[method][0], 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        VM* vm = g_ScriptVM_14D4EA680->vm;
        Object object = vm->stack[vm->top - 1];
        ScriptArg args[2];
        args[0].object = self ? ScriptHandle_140B5EB70(self) : nullptr;
        args[0].type = 0x230000;
        args[1].object = &object;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, self->callbacks[method], args, 2, &result, nullptr);
        kind = result.kind;
        data = result.object;
    }
    for (int remaining = 1; remaining > 0; --remaining)
        g_ScriptVM_14D4EA680->vm->Pop();
    int answer = 1;
    if (kind)
    {
        switch (kind)
        {
        case 0: answer = 0; break;
        case 1: answer = int(result.number); break;
        case 5: answer = result.integer; break;
        case 6: answer = result.value; break;
        }
    }
    if (kind == 0x23 && (*static_cast<int*>(data) & 0x8000000))
        Unlink_140B34440(g_ScriptVM_14D4EA680->vm->shared + 0x4050, data);
    if (result.flags & 1)
    {
        switch (kind)
        {
        case 0x22:
        case 0x29: Free_14117FCF0(data, 1); break;
        case 0x23: Free_14117FCF0(data, 8); break;
        }
    }
    return answer;
}

extern "C" void SetState_141007750(Weapon*, int);

// @decomp va=0x141020060 symbol=DispatchPair_141020060 status=cleaned name=DispatchPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int DispatchPair_141020060(Weapon* self, int method, void* first, void* second, const int* parameters)
{
    int a = 0, b = 0;
    if (parameters)
    {
        a = parameters[0];
        b = parameters[1];
    }
    Prepare_14100B0C0(first, second, 0, a, b);
    SetState_141007750(self, 9);
    return Callback(self, method);
}
}
} // namespace src_m7
